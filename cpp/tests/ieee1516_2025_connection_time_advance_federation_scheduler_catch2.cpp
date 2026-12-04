#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <atomic>
#include <array>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <exception>
#include <filesystem>
#include <fstream>
#include <functional>
#include <future>
#include <iterator>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <set>
#include <string>
#include <thread>
#include <vector>
#include <RTI/RTI1516.h>
#include <RTI/NullFederateAmbassador.h>
#include <RTI/auth/HLAnoCredentials.h>
#include <RTI/time/HLAfloat64Time.h>
#include <RTI/time/HLAinteger64Time.h>
#include <RTI/time/HLAinteger64TimeFactory.h>
#include <RTI/time/HLAinteger64Interval.h>
#include <RTI/time/HLAlogicalTimeFactoryFactory.h>
#include <RTI/encoding/BasicDataElements.h>

#include <umbra/embedded_profile_configuration.hpp>

#if defined(UMBRA_ENABLE_EMBEDDED_FEDERATION_MANAGEMENT)
#include "internal/federation/federation_registry.hpp"
#include "internal/federation/process_federation_service.hpp"
#include "internal/federation/process_transport.hpp"
#include "internal/federation/process_transport_session.hpp"
#include "process_public_service_fixture.hpp"
#include "internal/fom/libxml2_fom_composer.hpp"
#include "internal/fom/fom_validation.hpp"
#include "internal/fom/libxml2_fom_validator.hpp"
#include "internal/fom/hla_names.hpp"
#include "internal/handles/attribute_handle.hpp"
#include "internal/handles/dimension_handle.hpp"
#include "internal/handles/federate_handle.hpp"
#include "internal/handles/interaction_class_handle.hpp"
#include "internal/handles/object_class_handle.hpp"
#include "internal/handles/object_instance_handle.hpp"
#include "internal/handles/parameter_handle.hpp"
#include "internal/handles/region_handle.hpp"
#include "internal/handles/transportation_type_handle.hpp"
namespace {

namespace standard_hla = umbra::detail::hla::wide;

using rti1516_2025::CallbackModel;
using rti1516_2025::ConfigurationResult;
using rti1516_2025::DELETE_OBJECTS;
using rti1516_2025::HLA_EVOKED;
using rti1516_2025::HLA_IMMEDIATE;
using rti1516_2025::HLAnoCredentials;
using rti1516_2025::HLAplainTextPassword;
using rti1516_2025::NullFederateAmbassador;
using rti1516_2025::NO_ACTION;
using rti1516_2025::AttributeHandleValueMap;
using rti1516_2025::ParameterHandleValueMap;
using rti1516_2025::RTIambassador;
using rti1516_2025::RTIambassadorFactory;
using rti1516_2025::RTIinternalError;
using rti1516_2025::RtiConfiguration;
using rti1516_2025::SETTINGS_APPLIED;
using rti1516_2025::SETTINGS_FAILED_TO_PARSE;
using rti1516_2025::SETTINGS_IGNORED;
using rti1516_2025::Unauthorized;
using rti1516_2025::VariableLengthData;

using TestFederateAmbassador = NullFederateAmbassador;

class ProcessTimeFederateAmbassador final : public NullFederateAmbassador {
 public:
  void timeRegulationEnabled(
      rti1516_2025::LogicalTime const& time) override {
    ++timeRegulationEnabledCount;
    timeRegulationEnabledImplementation = time.implementationName();
  }

  void timeConstrainedEnabled(
      rti1516_2025::LogicalTime const& time) override {
    ++timeConstrainedEnabledCount;
    timeConstrainedEnabledImplementation = time.implementationName();
  }

  void timeAdvanceGrant(rti1516_2025::LogicalTime const& time) override {
    auto implementation = time.implementationName();
    auto value = std::int64_t{-1};
    if (auto const* integerTime =
            dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
      value = integerTime->getTime();
    }
    {
      std::lock_guard lock(timeAdvanceGrantMutex_);
      timeAdvanceGrantImplementation = std::move(implementation);
      timeAdvanceGrantValue = value;
      ++timeAdvanceGrantCount_;
    }
    timeAdvanceGrantCondition_.notify_all();
  }

  [[nodiscard]] std::size_t timeAdvanceGrantCount() const {
    std::lock_guard lock(timeAdvanceGrantMutex_);
    return timeAdvanceGrantCount_;
  }

  [[nodiscard]] bool waitForTimeAdvanceGrantCount(
      std::size_t count,
      std::chrono::milliseconds timeout) const {
    std::unique_lock lock(timeAdvanceGrantMutex_);
    return timeAdvanceGrantCondition_.wait_for(
        lock, timeout, [this, count] { return timeAdvanceGrantCount_ >= count; });
  }

  void flushQueueGrant(
      rti1516_2025::LogicalTime const& time,
      rti1516_2025::LogicalTime const& optimisticTime) override {
    ++flushQueueGrantCount;
    flushQueueGrantImplementation = time.implementationName();
    flushQueueGrantOptimisticImplementation = optimisticTime.implementationName();
    if (auto const* integerTime =
            dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
      flushQueueGrantValue = integerTime->getTime();
    }
    if (auto const* integerOptimisticTime =
            dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&optimisticTime)) {
      flushQueueGrantOptimisticValue = integerOptimisticTime->getTime();
    }
  }

  std::size_t timeRegulationEnabledCount = 0U;
  std::wstring timeRegulationEnabledImplementation;
  std::size_t timeConstrainedEnabledCount = 0U;
  std::wstring timeConstrainedEnabledImplementation;
  std::wstring timeAdvanceGrantImplementation;
  std::int64_t timeAdvanceGrantValue = -1;
  std::size_t flushQueueGrantCount = 0U;
  std::wstring flushQueueGrantImplementation;
  std::wstring flushQueueGrantOptimisticImplementation;
  std::int64_t flushQueueGrantValue = -1;
  std::int64_t flushQueueGrantOptimisticValue = -1;

 private:
  mutable std::mutex timeAdvanceGrantMutex_;
  mutable std::condition_variable timeAdvanceGrantCondition_;
  std::size_t timeAdvanceGrantCount_ = 0U;
};

class ProcessSynchronizationFederateAmbassador final
    : public NullFederateAmbassador {
 public:
  void synchronizationPointRegistrationSucceeded(
      std::wstring const& label) override {
    ++registrationSucceededCount;
    registrationLabel = label;
  }

  void synchronizationPointRegistrationFailed(
      std::wstring const& label,
      rti1516_2025::SynchronizationPointFailureReason reason) override {
    ++registrationFailedCount;
    registrationLabel = label;
    registrationFailureReason = reason;
  }

  void announceSynchronizationPoint(
      std::wstring const& label,
      VariableLengthData const& tag) override {
    ++announcementCount;
    announcementLabel = label;
    announcementTag.clear();
    if (tag.size() != 0U) {
      auto const* data = static_cast<std::uint8_t const*>(tag.data());
      announcementTag.assign(data, data + tag.size());
    }
  }

  void federationSynchronized(
      std::wstring const& label,
      rti1516_2025::FederateHandleSet const& failedToSyncSet) override {
    ++synchronizedCount;
    synchronizedLabel = label;
    failedToSyncCount = failedToSyncSet.size();
  }

  std::size_t registrationSucceededCount = 0U;
  std::size_t registrationFailedCount = 0U;
  std::wstring registrationLabel;
  rti1516_2025::SynchronizationPointFailureReason registrationFailureReason =
      rti1516_2025::SYNCHRONIZATION_POINT_LABEL_NOT_UNIQUE;
  std::size_t announcementCount = 0U;
  std::wstring announcementLabel;
  std::vector<std::uint8_t> announcementTag;
  std::size_t synchronizedCount = 0U;
  std::wstring synchronizedLabel;
  std::size_t failedToSyncCount = 0U;
};

class ProcessSaveFederateAmbassador final : public NullFederateAmbassador {
 public:
  void timeRegulationEnabled(
      rti1516_2025::LogicalTime const&) override {
    ++timeRegulationEnabledCount;
  }

  void initiateFederateSave(std::wstring const& label) override {
    ++initiateCount;
    initiateLabel = label;
  }

  void initiateFederateSave(
      std::wstring const& label,
      rti1516_2025::LogicalTime const& time) override {
    ++timedInitiateCount;
    timedInitiateLabel = label;
    timedInitiateImplementation = time.implementationName();
    timedInitiateValue = time.toString();
  }

  void federationSaved() override { ++savedCount; }

  void federationNotSaved(rti1516_2025::SaveFailureReason reason) override {
    ++notSavedCount;
    notSavedReason = reason;
  }

  void federationSaveStatusResponse(
      rti1516_2025::FederateHandleSaveStatusPairVector const& response) override {
    federationSaveStatusReports.push_back(response);
  }

  std::size_t initiateCount = 0U;
  std::wstring initiateLabel;
  std::size_t timeRegulationEnabledCount = 0U;
  std::size_t timedInitiateCount = 0U;
  std::wstring timedInitiateLabel;
  std::wstring timedInitiateImplementation;
  std::wstring timedInitiateValue;
  std::size_t savedCount = 0U;
  std::size_t notSavedCount = 0U;
  rti1516_2025::SaveFailureReason notSavedReason = rti1516_2025::SAVE_ABORTED;
  std::vector<rti1516_2025::FederateHandleSaveStatusPairVector>
      federationSaveStatusReports;
};

class ProcessRestoreFederateAmbassador final : public NullFederateAmbassador {
 public:
  void requestFederationRestoreSucceeded(std::wstring const& label) override {
    ++restoreSucceededCount;
    restoreLabel = label;
    callbackOrder.push_back("restore-request-succeeded");
  }

  void requestFederationRestoreFailed(std::wstring const& label) override {
    ++restoreFailedCount;
    restoreLabel = label;
    callbackOrder.push_back("restore-request-failed");
  }

  void initiateFederateSave(std::wstring const& label) override {
    ++saveInitiateCount;
    saveLabel = label;
  }

  void federationSaved() override { ++saveCompleteCount; }

  void federationNotSaved(rti1516_2025::SaveFailureReason reason) override {
    ++saveNotCompleteCount;
    saveFailureReason = reason;
  }

  void federationRestoreBegun() override {
    ++restoreBegunCount;
    callbackOrder.push_back("restore-begun");
  }

  void initiateFederateRestore(
      std::wstring const& label,
      std::wstring const& federateName,
      rti1516_2025::FederateHandle const& postRestoreFederateHandle) override {
    ++restoreInitiateCount;
    restoreLabel = label;
    restoreFederateName = federateName;
    restorePostFederateHandle = postRestoreFederateHandle;
    callbackOrder.push_back("restore-initiate");
  }

  void federationRestored() override {
    ++restoreCompleteCount;
    callbackOrder.push_back("restore-complete");
  }

  void federationNotRestored(rti1516_2025::RestoreFailureReason reason) override {
    ++restoreNotCompleteCount;
    restoreFailureReason = reason;
    callbackOrder.push_back("restore-failed");
  }

  void federationRestoreStatusResponse(
      rti1516_2025::FederateRestoreStatusVector const& response) override {
    federationRestoreStatusReports.push_back(response);
    callbackOrder.push_back("restore-status");
  }

  std::size_t restoreSucceededCount = 0U;
  std::size_t restoreFailedCount = 0U;
  std::size_t restoreBegunCount = 0U;
  std::size_t restoreInitiateCount = 0U;
  std::size_t restoreCompleteCount = 0U;
  std::size_t restoreNotCompleteCount = 0U;
  std::size_t saveInitiateCount = 0U;
  std::size_t saveCompleteCount = 0U;
  std::size_t saveNotCompleteCount = 0U;
  std::wstring restoreLabel;
  std::wstring saveLabel;
  std::wstring restoreFederateName;
  rti1516_2025::FederateHandle restorePostFederateHandle;
  rti1516_2025::SaveFailureReason saveFailureReason =
      rti1516_2025::SAVE_ABORTED;
  rti1516_2025::RestoreFailureReason restoreFailureReason =
      rti1516_2025::RTI_UNABLE_TO_RESTORE;
  std::vector<rti1516_2025::FederateRestoreStatusVector>
      federationRestoreStatusReports;
  std::vector<std::string> callbackOrder;
};

#if defined(UMBRA_ENABLE_EMBEDDED_FEDERATION_MANAGEMENT)
using umbra::detail::EmbeddedFederationRegistry;
using umbra::detail::FederationDefinition;
using umbra::detail::FomCompositionStatus;
using umbra::detail::FomModuleKind;
using umbra::detail::FomValidationStatus;
using umbra::detail::InteractionClassDeclarationStatus;
using umbra::detail::ObjectClassAttributeDeclarationStatus;
using umbra::detail::LibXml2FomModuleComposer;
using umbra::detail::LibXml2FomValidator;
using umbra::detail::PrevalidatedFomModule;
using umbra::detail::ProcessFederationService;
using umbra::detail::ProcessFederationServiceOptions;
using umbra::detail::ProcessTransportConnection;
using umbra::detail::ProcessTransportListener;
using umbra::detail::ProcessTransportServiceDispatcher;
using umbra::detail::ProcessTransportSession;
using umbra::detail::TransportServiceMessage;
using umbra::detail::TransportServiceMessageKind;
using umbra::detail::TransportServiceOperation;
using umbra::detail::TransportServiceStatus;

std::filesystem::path processResourcePath(
    std::filesystem::path const& relative) {
  return std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "third_party" /
      "ieee1516.2-2025" / "resources" / relative;
}

PrevalidatedFomModule validatedProcessModule(
    std::filesystem::path const& source,
    FomModuleKind kind,
    std::wstring designator) {
  LibXml2FomValidator validator;
  auto result = validator.validate({
      source,
      processResourcePath("schemas/IEEE1516-DIF-2025.xsd"),
      kind,
      std::move(designator),
      L"IEEE1516-DIF-2025.xsd",
  });
  if (result.status != FomValidationStatus::valid || !result.module) {
    throw std::runtime_error("The public process FOM did not validate.");
  }
  return *result.module;
}

FederationDefinition composedProcessDefinition(
    bool const allowRelaxedDdm = false) {
  auto const tckFomPath = std::filesystem::path(UMBRA_SOURCE_DIRECTORY) /
      "packages" / "hla-rti-cpp-tck" / "fom" / "p0-tck.xml";
  std::vector<PrevalidatedFomModule> modules{
      validatedProcessModule(
          processResourcePath("mim/HLAstandardMIM-2025.xml"),
          FomModuleKind::mim,
          L"urn:umbra:test:public-process-mim"),
      validatedProcessModule(
          tckFomPath,
          FomModuleKind::fom,
          L"urn:umbra:test:public-process-time-scheduler"),
  };
  if (allowRelaxedDdm) {
    auto const relaxedDdmFom =
        std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "cpp" / "tests" /
        "data" / "allow-relaxed-ddm-enabled-fom.xml";
    modules.push_back(validatedProcessModule(
        relaxedDdmFom,
        FomModuleKind::fom,
        L"urn:umbra:test:public-process-relaxed-ddm"));
  }
  LibXml2FomModuleComposer composer(
      processResourcePath("schemas/IEEE1516-FDD-2025.xsd"));
  auto result = composer.compose(modules);
  if (result.status != FomCompositionStatus::valid || !result.catalog ||
      !result.fdd) {
    throw std::runtime_error("The public process FOM did not compose.");
  }
  return {
      std::move(result.modules),
      L"HLAinteger64Time",
      std::move(result.catalog),
      std::move(result.fdd),
  };
}

FederationDefinition composedDirectedProcessDefinition() {
  auto const objectConsumer =
      std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "cpp" / "tests" /
      "data" / "directed-interaction-object-consumer-fom.xml";
  auto const interactionProvider =
      std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "cpp" / "tests" /
      "data" / "directed-interaction-interaction-provider-fom.xml";
  std::vector<PrevalidatedFomModule> modules{
      validatedProcessModule(
          processResourcePath("mim/HLAstandardMIM-2025.xml"),
          FomModuleKind::mim,
          L"urn:umbra:test:directed-process-mim"),
      validatedProcessModule(
          objectConsumer,
          FomModuleKind::fom,
          L"urn:umbra:test:directed-process-object"),
      validatedProcessModule(
          interactionProvider,
          FomModuleKind::fom,
          L"urn:umbra:test:directed-process-interaction"),
  };
  LibXml2FomModuleComposer composer(
      processResourcePath("schemas/IEEE1516-FDD-2025.xsd"));
  auto result = composer.compose(modules);
  if (result.status != FomCompositionStatus::valid || !result.catalog ||
      !result.fdd) {
    throw std::runtime_error("The public directed process FOM did not compose.");
  }
  return {
      std::move(result.modules),
      L"HLAinteger64Time",
      std::move(result.catalog),
      std::move(result.fdd),
  };
}

#endif


std::unique_ptr<RTIambassador> makeRti() {
  RTIambassadorFactory factory;
  return factory.createRTIambassador();
}

std::filesystem::path temporaryServiceReportDirectory() {
  static std::atomic_uint64_t next{0};
  // CTest starts separate processes whose counters all begin at zero. Claim
  // each directory atomically so parallel cases never share or remove it.
  for (;;) {
    auto const candidate = std::filesystem::temp_directory_path() /
        ("umbra-service-report-configuration-" + std::to_string(++next));
    if (std::filesystem::create_directory(candidate)) {
      return candidate;
    }
  }
}

void requireIgnoredConfiguration(ConfigurationResult const& result) {
  REQUIRE_FALSE(result.configurationUsed);
  REQUIRE_FALSE(result.addressUsed);
  REQUIRE(result.additionalSettingsResult == SETTINGS_IGNORED);
  REQUIRE(result.message.empty());
}

}  // namespace
#if defined(UMBRA_ENABLE_EMBEDDED_FEDERATION_MANAGEMENT)
enum class ProcessTimeAdvanceRequestKind { tar, nmr, nmra, tara };

void verifyProcessTimeAdvanceFederationScheduler(
    ProcessTimeAdvanceRequestKind requestKind,
    CallbackModel const callbackModel = HLA_EVOKED,
    bool const verifyNmraGaltBoundary = false) {
  if (verifyNmraGaltBoundary &&
      requestKind != ProcessTimeAdvanceRequestKind::nmra) {
    throw std::invalid_argument(
        "The staged GALT boundary scenario requires NMRA.");
  }
  constexpr wchar_t const* federationName =
      L"process-time-advance-federation-scheduler-execution";
  constexpr wchar_t const* regulatingName =
      L"process-time-advance-regulating-federate";
  constexpr wchar_t const* constrainedName =
      L"process-time-advance-constrained-federate";
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      ProcessFederationServiceOptions serviceOptions;
      serviceOptions.pushReceiveOrderEvents = callbackModel == HLA_IMMEDIATE;
      serviceOptions.createFomPreparation =
          [](std::vector<std::wstring> const& fomModules,
             std::optional<std::wstring> const& mimModule,
             std::wstring const& logicalTimeImplementationName)
          -> std::optional<umbra::detail::FederationDefinition> {
        if (fomModules != std::vector<std::wstring>{
                               L"urn:umbra:test:time-advance-scheduler-fom"} ||
            mimModule || (!logicalTimeImplementationName.empty() &&
                          logicalTimeImplementationName != L"HLAinteger64Time")) {
          return std::nullopt;
        }
        return composedProcessDefinition();
      };
      ProcessFederationService service(
          registry, composedProcessDefinition(), std::move(serviceOptions));
      auto regulatingConnection = listener->accept(
          nullptr,
          {"process-time-advance-scheduler-server", 0x9210U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession regulatingSession(regulatingConnection);
      auto regulatingHandler = service.handlerFor(regulatingSession);
      auto serveExpected = [&](ProcessTransportSession& session,
                               auto const& handler,
                               TransportServiceOperation operation) {
        for (;;) {
          bool expectedRequestServed = false;
          if (!umbra::test::servePrimaryProcessRequest(
                  session, handler,
                  [&](TransportServiceMessage const& request) {
                    if (request.operation ==
                            TransportServiceOperation::receive_interaction &&
                        operation !=
                            TransportServiceOperation::receive_interaction) {
                      // HLA_IMMEDIATE may poll for queued process callbacks
                      // between the explicitly scripted service requests.
                      return handler(request);
                    }
                    if (request.operation != operation) {
                      throw std::runtime_error(
                          "The process time-advance scheduler server received an unexpected operation.");
                    }
                    expectedRequestServed = true;
                    return handler(request);
                  })) {
            return false;
          }
          if (expectedRequestServed) {
            return true;
          }
        }
      };
      if (!serveExpected(
              regulatingSession,
              regulatingHandler,
              TransportServiceOperation::create_federation_execution) ||
          !serveExpected(
              regulatingSession,
              regulatingHandler,
              TransportServiceOperation::join_federation_execution)) {
        throw std::runtime_error(
            "The process time-advance scheduler server lost the regulating Join.");
      }

      auto constrainedConnection = listener->accept(
          nullptr,
          {"process-time-advance-scheduler-server", 0x9211U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession constrainedSession(constrainedConnection);
      auto constrainedHandler = service.handlerFor(constrainedSession);
      if (!serveExpected(
              constrainedSession,
              constrainedHandler,
              TransportServiceOperation::join_federation_execution) ||
          !serveExpected(
              regulatingSession,
              regulatingHandler,
              TransportServiceOperation::enable_time_regulation) ||
          !serveExpected(
              regulatingSession,
              regulatingHandler,
              TransportServiceOperation::report_successful_void_service_invocation) ||
           !serveExpected(
               constrainedSession,
               constrainedHandler,
               TransportServiceOperation::enable_time_constrained) ||
           !serveExpected(
               constrainedSession,
               constrainedHandler,
               TransportServiceOperation::report_successful_void_service_invocation) ||
           !serveExpected(
               constrainedSession,
               constrainedHandler,
               requestKind == ProcessTimeAdvanceRequestKind::nmra
                   ? TransportServiceOperation::next_message_request_available
                   : requestKind == ProcessTimeAdvanceRequestKind::nmr
                       ? TransportServiceOperation::next_message_request
                      : requestKind == ProcessTimeAdvanceRequestKind::tara
                          ? TransportServiceOperation::time_advance_request_available
                          : TransportServiceOperation::time_advance_request) ||
           !serveExpected(
               constrainedSession,
               constrainedHandler,
               TransportServiceOperation::report_successful_void_service_invocation) ||
           (verifyNmraGaltBoundary &&
            (!serveExpected(
                 constrainedSession,
                 constrainedHandler,
                 TransportServiceOperation::query_time_bounds) ||
             !serveExpected(
                 constrainedSession,
                 constrainedHandler,
                 TransportServiceOperation::report_successful_service_invocation))) ||
           !serveExpected(
               constrainedSession,
               constrainedHandler,
               callbackModel == HLA_IMMEDIATE
                   ? TransportServiceOperation::get_object_class_handle
                   : TransportServiceOperation::receive_interaction)) {
        throw std::runtime_error(
            "The process time-advance scheduler server lost a temporal request.");
      }
      auto const regulatingAdvanceCount = verifyNmraGaltBoundary ? 2U : 1U;
      for (std::size_t index = 0U; index < regulatingAdvanceCount; ++index) {
        auto const accepted =
            serveExpected(
                regulatingSession,
                regulatingHandler,
                TransportServiceOperation::time_advance_request) &&
            serveExpected(
                regulatingSession,
                regulatingHandler,
                TransportServiceOperation::report_successful_void_service_invocation);
        if (!accepted) {
          throw std::runtime_error(
              "The process time-advance scheduler server lost a regulator advance.");
        }
        if (verifyNmraGaltBoundary) {
          if (!serveExpected(
                  constrainedSession,
                  constrainedHandler,
                  TransportServiceOperation::query_time_bounds) ||
              !serveExpected(
                  constrainedSession,
                  constrainedHandler,
                  TransportServiceOperation::report_successful_service_invocation)) {
            throw std::runtime_error(
                "The process time-advance scheduler server lost a staged GALT observation.");
          }
          // An HLA_EVOKED final grant is already queued locally by the time
          // the client queries the bound, so Evoke consumes it without an
          // additional process poll. Earlier empty polls and immediate-mode
          // call fences still cross the service boundary.
          if (callbackModel == HLA_IMMEDIATE || index == 0U) {
            if (!serveExpected(
                    constrainedSession,
                    constrainedHandler,
                    callbackModel == HLA_IMMEDIATE
                        ? TransportServiceOperation::get_object_class_handle
                        : TransportServiceOperation::receive_interaction)) {
              throw std::runtime_error(
                  "The process time-advance scheduler server lost a staged callback poll.");
            }
          }
        }
      }
      if (!serveExpected(
               regulatingSession,
               regulatingHandler,
               TransportServiceOperation::resign_federation_execution) ||
          !serveExpected(
              constrainedSession,
              constrainedHandler,
              TransportServiceOperation::resign_federation_execution)) {
        throw std::runtime_error(
            "The process time-advance scheduler server lost a temporal request.");
      }
      auto acknowledgeTermination = [](
          ProcessTransportSession& session,
          auto const& handler) {
        bool terminateSessionReceived = false;
        while (ProcessTransportServiceDispatcher::serveOne(
            session, handler, &terminateSessionReceived)) {
        }
        if (!terminateSessionReceived || !session.sendCloseAcknowledgement()) {
          throw std::runtime_error(
              "The process time-advance scheduler server did not complete session termination.");
        }
      };
      acknowledgeTermination(regulatingSession, regulatingHandler);
      acknowledgeTermination(constrainedSession, constrainedHandler);
      service.detach(regulatingSession);
      service.detach(constrainedSession);
      regulatingConnection->close();
      constrainedConnection->close();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  ProcessTimeFederateAmbassador regulatingFederate;
  ProcessTimeFederateAmbassador constrainedFederate;
  auto regulatingRti = makeRti();
  auto constrainedRti = makeRti();
  auto regulatingConfiguration = RtiConfiguration::createConfiguration()
                                     .withConfigurationName(
                                         L"process-time-advance-scheduler-regulating-client")
                                     .withRtiAddress(
                                         L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto constrainedConfiguration = RtiConfiguration::createConfiguration()
                                     .withConfigurationName(
                                         L"process-time-advance-scheduler-constrained-client")
                                     .withRtiAddress(
                                         L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool regulatingJoined = false;
  bool constrainedJoined = false;
  try {
    REQUIRE(regulatingRti->connect(
                regulatingFederate, callbackModel, regulatingConfiguration)
                .addressUsed);
    REQUIRE_NOTHROW(regulatingRti->createFederationExecution(
        federationName, L"urn:umbra:test:time-advance-scheduler-fom"));
    auto const regulatingHandle = regulatingRti->joinFederationExecution(
        regulatingName, L"process-time-advance-scheduler-type", federationName);
    REQUIRE(regulatingHandle.isValid());
    regulatingJoined = true;

    REQUIRE(constrainedRti->connect(
                constrainedFederate, callbackModel, constrainedConfiguration)
                .addressUsed);
    auto const constrainedHandle = constrainedRti->joinFederationExecution(
        constrainedName, L"process-time-advance-scheduler-type", federationName);
    REQUIRE(constrainedHandle.isValid());
    constrainedJoined = true;

    // Keep initial GALT strictly ahead of the shared current time so Time
    // Constrained Enabled completes before the scheduler cases begin. The
    // zero-lookahead setup made TCE remain pending at GALT == current time;
    // HLA_EVOKED then polled an extra receive operation the scripted process
    // service did not model, while HLA_IMMEDIATE never observed the callback.
    REQUIRE_NOTHROW(regulatingRti->enableTimeRegulation(
        rti1516_2025::HLAinteger64Interval(1)));
    if (callbackModel == HLA_EVOKED) {
      REQUIRE(regulatingFederate.timeRegulationEnabledCount == 0U);
      REQUIRE_FALSE(regulatingRti->evokeCallback(0.0));
    }
    REQUIRE(regulatingFederate.timeRegulationEnabledCount == 1U);

    REQUIRE_NOTHROW(constrainedRti->enableTimeConstrained());
    if (callbackModel == HLA_EVOKED) {
      REQUIRE(constrainedFederate.timeConstrainedEnabledCount == 0U);
      REQUIRE_FALSE(constrainedRti->evokeCallback(0.0));
    }
    REQUIRE(constrainedFederate.timeConstrainedEnabledCount == 1U);

    if (requestKind == ProcessTimeAdvanceRequestKind::nmr) {
      REQUIRE_NOTHROW(
          constrainedRti->nextMessageRequest(rti1516_2025::HLAinteger64Time(5)));
    } else if (requestKind == ProcessTimeAdvanceRequestKind::nmra) {
      REQUIRE_NOTHROW(constrainedRti->nextMessageRequestAvailable(
          rti1516_2025::HLAinteger64Time(5)));
    } else if (requestKind == ProcessTimeAdvanceRequestKind::tara) {
      REQUIRE_NOTHROW(constrainedRti->timeAdvanceRequestAvailable(
          rti1516_2025::HLAinteger64Time(5)));
    } else {
      REQUIRE_NOTHROW(
          constrainedRti->timeAdvanceRequest(rti1516_2025::HLAinteger64Time(5)));
    }
    REQUIRE(constrainedFederate.timeAdvanceGrantCount() == 0U);
    rti1516_2025::HLAinteger64Time observedGalt;
    if (verifyNmraGaltBoundary) {
      REQUIRE(constrainedRti->queryGALT(observedGalt));
      REQUIRE(observedGalt.getTime() < 5);
    }
    // The deferred request has no grant yet. HLA_EVOKED performs its
    // receive-order poll through Evoke; HLA_IMMEDIATE uses an ordinary
    // public call as the process-event polling fence.
    if (callbackModel == HLA_EVOKED) {
      REQUIRE_FALSE(constrainedRti->evokeCallback(0.0));
    } else {
      static_cast<void>(
          constrainedRti->getObjectClassHandle(standard_hla::fom::object_root));
    }
    REQUIRE(constrainedFederate.timeAdvanceGrantCount() == 0U);

    auto const regulatingAdvanceTimes = verifyNmraGaltBoundary
        ? std::array<std::int64_t, 2>{3, 4}
        : std::array<std::int64_t, 2>{5, 5};
    auto const regulatingAdvanceCount = verifyNmraGaltBoundary ? 2U : 1U;
    for (std::size_t index = 0U; index < regulatingAdvanceCount; ++index) {
      REQUIRE_NOTHROW(regulatingRti->timeAdvanceRequest(
          rti1516_2025::HLAinteger64Time(regulatingAdvanceTimes[index])));
      if (callbackModel == HLA_EVOKED) {
        REQUIRE(regulatingFederate.timeAdvanceGrantCount() == index);
        static_cast<void>(regulatingRti->evokeCallback(0.0));
      } else {
        REQUIRE(regulatingFederate.waitForTimeAdvanceGrantCount(
            index + 1U, std::chrono::seconds(2)));
      }
      REQUIRE(regulatingFederate.timeAdvanceGrantCount() == index + 1U);
      REQUIRE(regulatingFederate.timeAdvanceGrantValue ==
              regulatingAdvanceTimes[index]);

      if (verifyNmraGaltBoundary) {
        REQUIRE(constrainedRti->queryGALT(observedGalt));
        if (index == 0U) {
          REQUIRE(observedGalt.getTime() < 5);
        } else {
          REQUIRE(observedGalt.getTime() == 5);
        }
        if (callbackModel == HLA_EVOKED) {
          REQUIRE(constrainedFederate.timeAdvanceGrantCount() == 0U);
          static_cast<void>(constrainedRti->evokeCallback(0.0));
        } else {
          if (index == 0U) {
            REQUIRE_FALSE(constrainedFederate.waitForTimeAdvanceGrantCount(
                1U, std::chrono::milliseconds(100)));
          } else {
            REQUIRE(constrainedFederate.waitForTimeAdvanceGrantCount(
                1U, std::chrono::seconds(2)));
          }
          static_cast<void>(constrainedRti->getObjectClassHandle(
              standard_hla::fom::object_root));
        }
        if (index == 0U) {
          REQUIRE(constrainedFederate.timeAdvanceGrantCount() == 0U);
        } else {
          REQUIRE(constrainedFederate.timeAdvanceGrantCount() == 1U);
          REQUIRE(constrainedFederate.timeAdvanceGrantValue == 5);
        }
      }
    }

    if (!verifyNmraGaltBoundary) {
      if (callbackModel == HLA_EVOKED) {
        REQUIRE(constrainedFederate.timeAdvanceGrantCount() == 0U);
        static_cast<void>(constrainedRti->evokeCallback(0.0));
      } else {
        REQUIRE(constrainedFederate.waitForTimeAdvanceGrantCount(
            1U, std::chrono::seconds(2)));
      }
      REQUIRE(constrainedFederate.timeAdvanceGrantCount() == 1U);
      REQUIRE(constrainedFederate.timeAdvanceGrantValue == 5);
    }

    REQUIRE_NOTHROW(regulatingRti->resignFederationExecution(NO_ACTION));
    regulatingJoined = false;
    REQUIRE_NOTHROW(constrainedRti->resignFederationExecution(NO_ACTION));
    constrainedJoined = false;
    regulatingRti->disconnect();
    constrainedRti->disconnect();
  } catch (...) {
    clientError = std::current_exception();
    if (constrainedJoined) {
      try {
        constrainedRti->resignFederationExecution(NO_ACTION);
      } catch (...) {
      }
    }
    if (regulatingJoined) {
      try {
        regulatingRti->resignFederationExecution(NO_ACTION);
      } catch (...) {
      }
    }
    try {
      regulatingRti->disconnect();
    } catch (...) {
    }
    try {
      constrainedRti->disconnect();
    } catch (...) {
    }
  }
  if (listener) {
    listener->close();
  }
  if (server.joinable()) {
    server.join();
  }
  listener.reset();
  if (clientError) {
    std::rethrow_exception(clientError);
  }
  REQUIRE_FALSE(serverError);
}

TEST_CASE(
    "RTIambassadors coordinate deferred process time advances through the federation scheduler",
    "[integration][foundation][time-management][time-role][time-advance][transport][process-boundary][public-endpoint][multi-federate][scheduler][rti.service.enable-time-regulation][rti.service.enable-time-constrained][rti.service.time-advance-request][federate.callback.time-advance-grant][process-time-advance-federation-scheduler]") {
  verifyProcessTimeAdvanceFederationScheduler(ProcessTimeAdvanceRequestKind::tar);
}

TEST_CASE(
    "RTIambassadors coordinate deferred process TAR through the no-TSO federation scheduler under HLA_IMMEDIATE",
    "[integration][foundation][time-management][time-role][time-advance][transport]"
    "[process-boundary][public-endpoint][multi-federate][scheduler]"
    "[rti.service.enable-time-regulation][rti.service.enable-time-constrained]"
    "[rti.service.time-advance-request][federate.callback.time-advance-grant]"
    "[process-time-advance-federation-scheduler][process-no-tso-cross-federate-tar-immediate][HLA_IMMEDIATE][2025]") {
  verifyProcessTimeAdvanceFederationScheduler(
      ProcessTimeAdvanceRequestKind::tar, HLA_IMMEDIATE);
}

TEST_CASE(
    "RTIambassadors coordinate deferred process NMR through the no-TSO federation scheduler",
    "[integration][foundation][time-management][time-role][time-advance][transport]"
    "[process-boundary][public-endpoint][multi-federate][scheduler]"
    "[rti.service.enable-time-regulation][rti.service.enable-time-constrained]"
    "[rti.service.next-message-request][rti.service.time-advance-request]"
    "[federate.callback.time-advance-grant]"
    "[process-time-advance-federation-scheduler][process-no-tso-cross-federate-nmr-scheduler][2025]") {
  verifyProcessTimeAdvanceFederationScheduler(ProcessTimeAdvanceRequestKind::nmr);
}

TEST_CASE(
    "RTIambassadors coordinate deferred process NMRA through the no-TSO federation scheduler",
    "[integration][foundation][time-management][time-role][time-advance][transport]"
    "[process-boundary][public-endpoint][multi-federate][scheduler]"
    "[rti.service.enable-time-regulation][rti.service.enable-time-constrained]"
    "[rti.service.next-message-request-available][rti.service.time-advance-request]"
    "[federate.callback.time-advance-grant]"
    "[process-time-advance-federation-scheduler][process-no-tso-cross-federate-nmra-scheduler][2025]") {
  verifyProcessTimeAdvanceFederationScheduler(ProcessTimeAdvanceRequestKind::nmra);
}

TEST_CASE(
    "RTIambassadors defer a cross-federate NMRA grant until safe when no TSO is sent",
    "[integration][foundation][time-management][time-role][time-advance][transport]"
    "[process-boundary][public-endpoint][multi-federate][scheduler]"
    "[rti.service.enable-time-regulation][rti.service.enable-time-constrained]"
    "[rti.service.next-message-request-available][rti.service.query-galt]"
    "[rti.service.time-advance-request][federate.callback.time-advance-grant]"
    "[process-time-advance-nmra-no-tso-grant][HLA_EVOKED][HLA_IMMEDIATE][2025]") {
  SECTION("HLA_EVOKED") {
    verifyProcessTimeAdvanceFederationScheduler(
        ProcessTimeAdvanceRequestKind::nmra, HLA_EVOKED, true);
  }
  SECTION("HLA_IMMEDIATE") {
    verifyProcessTimeAdvanceFederationScheduler(
        ProcessTimeAdvanceRequestKind::nmra, HLA_IMMEDIATE, true);
  }
}

TEST_CASE(
    "RTIambassadors coordinate deferred process NMR, NMRA, and TARA through the no-TSO federation scheduler under HLA_IMMEDIATE",
    "[integration][foundation][time-management][time-role][time-advance][transport]"
    "[process-boundary][public-endpoint][multi-federate][scheduler]"
    "[rti.service.enable-time-regulation][rti.service.enable-time-constrained]"
    "[rti.service.next-message-request][rti.service.next-message-request-available]"
    "[rti.service.time-advance-request-available]"
    "[rti.service.time-advance-request][federate.callback.time-advance-grant]"
    "[process-time-advance-federation-scheduler][process-no-tso-cross-federate-nmr-nmra-immediate][HLA_IMMEDIATE][2025]") {
  SECTION("NMR") {
    verifyProcessTimeAdvanceFederationScheduler(
        ProcessTimeAdvanceRequestKind::nmr, HLA_IMMEDIATE);
  }
  SECTION("NMRA") {
    verifyProcessTimeAdvanceFederationScheduler(
        ProcessTimeAdvanceRequestKind::nmra, HLA_IMMEDIATE);
  }
  SECTION("TARA") {
    verifyProcessTimeAdvanceFederationScheduler(
        ProcessTimeAdvanceRequestKind::tara, HLA_IMMEDIATE);
  }
}

TEST_CASE(
    "RTIambassadors coordinate deferred process NMR, NMRA, and TARA through the no-TSO federation scheduler under HLA_EVOKED",
    "[integration][foundation][time-management][time-role][time-advance][transport]"
    "[process-boundary][public-endpoint][multi-federate][scheduler]"
    "[rti.service.enable-time-regulation][rti.service.enable-time-constrained]"
    "[rti.service.next-message-request][rti.service.next-message-request-available]"
    "[rti.service.time-advance-request-available]"
    "[rti.service.time-advance-request][federate.callback.time-advance-grant]"
    "[process-time-advance-federation-scheduler][process-no-tso-cross-federate-nmr-nmra-evoked][HLA_EVOKED][2025]") {
  SECTION("NMR") {
    verifyProcessTimeAdvanceFederationScheduler(
        ProcessTimeAdvanceRequestKind::nmr, HLA_EVOKED);
  }
  SECTION("NMRA") {
    verifyProcessTimeAdvanceFederationScheduler(
        ProcessTimeAdvanceRequestKind::nmra, HLA_EVOKED);
  }
  SECTION("TARA") {
    verifyProcessTimeAdvanceFederationScheduler(
        ProcessTimeAdvanceRequestKind::tara, HLA_EVOKED);
  }
}

TEST_CASE(
    "RTIambassadors coordinate deferred process TARA through the no-TSO federation scheduler",
    "[integration][foundation][time-management][time-role][time-advance][transport]"
    "[process-boundary][public-endpoint][multi-federate][scheduler]"
    "[rti.service.enable-time-regulation][rti.service.enable-time-constrained]"
    "[rti.service.time-advance-request-available][rti.service.time-advance-request]"
    "[federate.callback.time-advance-grant]"
    "[process-time-advance-federation-scheduler][process-no-tso-cross-federate-tara-scheduler][2025]") {
  verifyProcessTimeAdvanceFederationScheduler(ProcessTimeAdvanceRequestKind::tara);
}

#endif
#endif
