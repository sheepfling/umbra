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
#include "restaurant_fom_test_fixture.hpp"
#include "internal/fom/libxml2_fom_composer.hpp"
#include "internal/fom/fom_validation.hpp"
#include "internal/fom/libxml2_fom_validator.hpp"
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
    ++timeAdvanceGrantCount;
    timeAdvanceGrantImplementation = time.implementationName();
    if (auto const* integerTime =
            dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
      timeAdvanceGrantValue = integerTime->getTime();
    }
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
  std::size_t timeAdvanceGrantCount = 0U;
  std::wstring timeAdvanceGrantImplementation;
  std::int64_t timeAdvanceGrantValue = -1;
  std::size_t flushQueueGrantCount = 0U;
  std::wstring flushQueueGrantImplementation;
  std::wstring flushQueueGrantOptimisticImplementation;
  std::int64_t flushQueueGrantValue = -1;
  std::int64_t flushQueueGrantOptimisticValue = -1;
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
    {
      std::scoped_lock lock(callbackMutex);
      ++restoreSucceededCount;
      restoreLabel = label;
      callbackOrder.push_back("restore-request-succeeded");
    }
    callbackChanged.notify_all();
  }

  void requestFederationRestoreFailed(std::wstring const& label) override {
    {
      std::scoped_lock lock(callbackMutex);
      ++restoreFailedCount;
      restoreLabel = label;
      callbackOrder.push_back("restore-request-failed");
    }
    callbackChanged.notify_all();
  }

  void initiateFederateSave(std::wstring const& label) override {
    {
      std::scoped_lock lock(callbackMutex);
      ++saveInitiateCount;
      saveLabel = label;
    }
    callbackChanged.notify_all();
  }

  bool waitForSaveInitiation() {
    std::unique_lock lock(callbackMutex);
    return callbackChanged.wait_for(
        lock, std::chrono::seconds(2), [this] {
          return saveInitiateCount != 0U;
        });
  }

  std::size_t observedSaveInitiateCount() const {
    std::scoped_lock lock(callbackMutex);
    return saveInitiateCount;
  }

  bool waitForCount(
      std::size_t ProcessRestoreFederateAmbassador::* count,
      std::size_t expected) {
    std::unique_lock lock(callbackMutex);
    return callbackChanged.wait_for(
        lock, std::chrono::seconds(2), [this, count, expected] {
          return this->*count >= expected;
        });
  }

  bool waitForStatusReports(std::size_t expected) {
    std::unique_lock lock(callbackMutex);
    return callbackChanged.wait_for(
        lock, std::chrono::seconds(2), [this, expected] {
          return federationRestoreStatusReports.size() >= expected;
        });
  }

  void federationSaved() override {
    {
      std::scoped_lock lock(callbackMutex);
      ++saveCompleteCount;
    }
    callbackChanged.notify_all();
  }

  void federationNotSaved(rti1516_2025::SaveFailureReason reason) override {
    {
      std::scoped_lock lock(callbackMutex);
      ++saveNotCompleteCount;
      saveFailureReason = reason;
    }
    callbackChanged.notify_all();
  }

  void federationRestoreBegun() override {
    {
      std::scoped_lock lock(callbackMutex);
      ++restoreBegunCount;
      callbackOrder.push_back("restore-begun");
    }
    callbackChanged.notify_all();
  }

  void initiateFederateRestore(
      std::wstring const& label,
      std::wstring const& federateName,
      rti1516_2025::FederateHandle const& postRestoreFederateHandle) override {
    {
      std::scoped_lock lock(callbackMutex);
      ++restoreInitiateCount;
      restoreLabel = label;
      restoreFederateName = federateName;
      restorePostFederateHandle = postRestoreFederateHandle;
      callbackOrder.push_back("restore-initiate");
    }
    callbackChanged.notify_all();
  }

  void federationRestored() override {
    {
      std::scoped_lock lock(callbackMutex);
      ++restoreCompleteCount;
      callbackOrder.push_back("restore-complete");
    }
    callbackChanged.notify_all();
  }

  void federationNotRestored(rti1516_2025::RestoreFailureReason reason) override {
    {
      std::scoped_lock lock(callbackMutex);
      ++restoreNotCompleteCount;
      restoreFailureReason = reason;
      callbackOrder.push_back("restore-failed");
    }
    callbackChanged.notify_all();
  }

  void federationRestoreStatusResponse(
      rti1516_2025::FederateRestoreStatusVector const& response) override {
    {
      std::scoped_lock lock(callbackMutex);
      federationRestoreStatusReports.push_back(response);
      callbackOrder.push_back("restore-status");
    }
    callbackChanged.notify_all();
  }

  std::size_t restoreSucceededCount = 0U;
  std::size_t restoreFailedCount = 0U;
  std::size_t restoreBegunCount = 0U;
  std::size_t restoreInitiateCount = 0U;
  std::size_t restoreCompleteCount = 0U;
  std::size_t restoreNotCompleteCount = 0U;
  mutable std::mutex callbackMutex;
  std::condition_variable callbackChanged;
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
  if (relative ==
      std::filesystem::path("examples/RestaurantFOMmodule-2025.xml")) {
    return umbra::test::fom_fixture::restaurant2025ModuleWithNaCapabilities();
  }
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
  std::vector<PrevalidatedFomModule> modules{
      validatedProcessModule(
          processResourcePath("mim/HLAstandardMIM-2025.xml"),
          FomModuleKind::mim,
          L"urn:umbra:test:public-process-mim"),
      validatedProcessModule(
          processResourcePath("examples/RestaurantFOMmodule-2025.xml"),
          FomModuleKind::fom,
          L"urn:umbra:test:public-process-restaurant"),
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
TEST_CASE(
    "RTIambassadors preserve multi-federate federation restore status projections under HLA_IMMEDIATE through the configured process endpoint",
    "[integration][foundation][federation-management][save-restore][callbacks][transport][process-boundary][public-endpoint][multi-federate][2025][callback-model-hla-immediate][process-federation-restore-status-multi-federate-immediate][rti.service.request-federation-save][rti.service.federate-save-begun][rti.service.federate-save-complete][rti.service.request-federation-restore][rti.service.query-federation-restore-status][rti.service.federate-restore-complete][federate.callback.request-federation-restore-succeeded][federate.callback.federation-restore-begun][federate.callback.initiate-federate-restore][federate.callback.federation-restore-status-response][federate.callback.federation-restored]") {
  using umbra::detail::ProcessTransportListener;

  constexpr wchar_t const* federationName =
      L"process-federation-restore-status-multi-federate-immediate-execution";
  constexpr wchar_t const* firstFederateType =
      L"process-federation-restore-status-multi-federate-immediate-first-type";
  constexpr wchar_t const* secondFederateType =
      L"process-federation-restore-status-multi-federate-immediate-second-type";
  constexpr wchar_t const* saveLabel =
      L"process-federation-restore-status-multi-federate-immediate-label";
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      auto service = umbra::test::makePreparedProcessFederationService<ProcessFederationService>(
          registry,
          composedProcessDefinition(),
          ProcessFederationServiceOptions{true});
      auto firstConnection = listener->accept(
          nullptr,
          {"process-federation-restore-status-multi-federate-immediate-server",
           0x9763U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession first(firstConnection);
      auto firstHandler = service.handlerFor(first);
      auto serveExpected = [&](ProcessTransportSession& session,
                               auto const& handler,
                               TransportServiceOperation operation,
                               char const* description) {
        if (!umbra::test::servePrimaryProcessRequest(
                session, handler,
                [&](TransportServiceMessage const& request) {
                  if (request.operation != operation) {
                    throw std::runtime_error(
                        std::string(description) +
                        " received an unexpected process operation.");
                  }
                  return handler(request);
                })) {
          throw std::runtime_error(description);
        }
      };
      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::create_federation_execution,
          "The immediate multi-federate restore-status server lost Create.");
      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::join_federation_execution,
          "The immediate multi-federate restore-status server lost first Join.");

      auto secondConnection = listener->accept(
          nullptr,
          {"process-federation-restore-status-multi-federate-immediate-server",
           0x9764U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession second(secondConnection);
      auto secondHandler = service.handlerFor(second);
      serveExpected(
          second,
          secondHandler,
          TransportServiceOperation::join_federation_execution,
          "The immediate multi-federate restore-status server lost second Join.");

      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::request_federation_save,
          "The immediate multi-federate restore-status server lost Request Federation Save.");
      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::federate_save_begun,
          "The immediate multi-federate restore-status server lost first Federate Save Begun.");
      serveExpected(
          second,
          secondHandler,
          TransportServiceOperation::federate_save_begun,
          "The immediate multi-federate restore-status server lost second Federate Save Begun.");
      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::federate_save_complete,
          "The immediate multi-federate restore-status server lost first Federate Save Complete.");
      serveExpected(
          second,
          secondHandler,
          TransportServiceOperation::federate_save_complete,
          "The immediate multi-federate restore-status server lost second Federate Save Complete.");

      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::request_federation_restore,
          "The immediate multi-federate restore-status server lost Request Federation Restore.");
      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::query_federation_restore_status,
          "The immediate multi-federate restore-status server lost first in-progress Query Federation Restore Status.");
      serveExpected(
          second,
          secondHandler,
          TransportServiceOperation::query_federation_restore_status,
          "The immediate multi-federate restore-status server lost second in-progress Query Federation Restore Status.");
      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::federate_restore_complete,
          "The immediate multi-federate restore-status server lost first Federate Restore Complete.");
      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::query_federation_restore_status,
          "The immediate multi-federate restore-status server lost first waiting Query Federation Restore Status.");
      serveExpected(
          second,
          secondHandler,
          TransportServiceOperation::query_federation_restore_status,
          "The immediate multi-federate restore-status server lost second waiting Query Federation Restore Status.");
      serveExpected(
          second,
          secondHandler,
          TransportServiceOperation::federate_restore_complete,
          "The immediate multi-federate restore-status server lost second Federate Restore Complete.");
      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::query_federation_restore_status,
          "The immediate multi-federate restore-status server lost first terminal Query Federation Restore Status.");
      serveExpected(
          second,
          secondHandler,
          TransportServiceOperation::query_federation_restore_status,
          "The immediate multi-federate restore-status server lost second terminal Query Federation Restore Status.");

      serveExpected(
          second,
          secondHandler,
          TransportServiceOperation::resign_federation_execution,
          "The immediate multi-federate restore-status server lost second Resign.");
      umbra::test::serveProcessSessionTermination(
          second, secondHandler,
          "The ieee1516-2025-connection-process-federation-restore-status-multi-federate-immediate-catch2 test lost session termination.");
      serveExpected(
          first,
          firstHandler,
          TransportServiceOperation::resign_federation_execution,
          "The immediate multi-federate restore-status server lost first Resign.");
      umbra::test::serveProcessSessionTermination(
          first, firstHandler,
          "The ieee1516-2025-connection-process-federation-restore-status-multi-federate-immediate-catch2 test lost session termination.");
      service.detach(second);
      service.detach(first);
      secondConnection->close();
      firstConnection->close();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  auto firstRti = makeRti();
  auto secondRti = makeRti();
  ProcessRestoreFederateAmbassador firstFederate;
  ProcessRestoreFederateAmbassador secondFederate;
  auto firstConfiguration = RtiConfiguration::createConfiguration()
                                .withConfigurationName(
                                    L"process-federation-restore-status-multi-federate-immediate-first")
                                .withRtiAddress(
                                    L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto secondConfiguration = RtiConfiguration::createConfiguration()
                                 .withConfigurationName(
                                     L"process-federation-restore-status-multi-federate-immediate-second")
                                 .withRtiAddress(
                                     L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool firstJoined = false;
  bool secondJoined = false;
  try {
    REQUIRE(firstRti->connect(firstFederate, HLA_IMMEDIATE, firstConfiguration)
                .addressUsed);
    REQUIRE_NOTHROW(firstRti->createFederationExecution(
        federationName,
        L"server-owned-process-federation-restore-status-fom.xml"));
    auto const firstHandle = firstRti->joinFederationExecution(
        firstFederateType,
        federationName);
    REQUIRE(firstHandle.isValid());
    firstJoined = true;

    REQUIRE(secondRti->connect(
                secondFederate,
                HLA_IMMEDIATE,
                secondConfiguration)
                .addressUsed);
    auto const secondHandle = secondRti->joinFederationExecution(
        secondFederateType,
        federationName);
    REQUIRE(secondHandle.isValid());
    REQUIRE(firstHandle != secondHandle);
    secondJoined = true;

    REQUIRE_NOTHROW(firstRti->requestFederationSave(saveLabel));
    // The process server pushes both Initiate Federate Save notifications
    // before responding. HLA_IMMEDIATE may admit either callback now, rather
    // than waiting for a later service on that federate's connection.
    REQUIRE(firstFederate.waitForSaveInitiation());
    REQUIRE(secondFederate.waitForSaveInitiation());
    REQUIRE(firstFederate.observedSaveInitiateCount() == 1U);
    REQUIRE(secondFederate.observedSaveInitiateCount() == 1U);
    REQUIRE_NOTHROW(firstRti->federateSaveBegun());
    REQUIRE(firstFederate.observedSaveInitiateCount() == 1U);
    REQUIRE(secondFederate.observedSaveInitiateCount() == 1U);
    REQUIRE_NOTHROW(secondRti->federateSaveBegun());
    REQUIRE(secondFederate.observedSaveInitiateCount() == 1U);
    REQUIRE_NOTHROW(firstRti->federateSaveComplete());
    REQUIRE(firstFederate.saveCompleteCount == 0U);
    REQUIRE_NOTHROW(secondRti->federateSaveComplete());
    REQUIRE(secondFederate.waitForCount(
        &ProcessRestoreFederateAmbassador::saveCompleteCount, 1U));
    REQUIRE(secondFederate.saveCompleteCount == 1U);

    REQUIRE_NOTHROW(firstRti->requestFederationRestore(saveLabel));
    REQUIRE(firstFederate.waitForCount(
        &ProcessRestoreFederateAmbassador::saveCompleteCount, 1U));
    REQUIRE(firstFederate.waitForCount(
        &ProcessRestoreFederateAmbassador::restoreSucceededCount, 1U));
    REQUIRE(firstFederate.waitForCount(
        &ProcessRestoreFederateAmbassador::restoreInitiateCount, 1U));
    REQUIRE(secondFederate.waitForCount(
        &ProcessRestoreFederateAmbassador::restoreInitiateCount, 1U));
    REQUIRE(firstFederate.saveCompleteCount == 1U);
    REQUIRE(firstFederate.restoreSucceededCount == 1U);
    REQUIRE(firstFederate.restoreBegunCount == 1U);
    REQUIRE(firstFederate.restoreInitiateCount == 1U);
    REQUIRE(secondFederate.restoreSucceededCount == 0U);
    // Restore begun/initiate are also pushed to all members before the
    // requester receives its service response in HLA_IMMEDIATE mode.
    REQUIRE(secondFederate.restoreBegunCount == 1U);
    REQUIRE(secondFederate.restoreInitiateCount == 1U);

    auto requireStatus = [](auto const& statuses,
                            auto const& handle,
                            rti1516_2025::RestoreStatus expectedStatus,
                            bool expectedPostHandleValidity) {
      auto const status = std::find_if(
          statuses.begin(),
          statuses.end(),
          [&handle](auto const& candidate) {
            return candidate.preRestoreHandle == handle;
          });
      REQUIRE(status != statuses.end());
      if (status == statuses.end()) {
        return;
      }
      REQUIRE(status->status == expectedStatus);
      REQUIRE(status->postRestoreHandle.isValid() == expectedPostHandleValidity);
      if (expectedPostHandleValidity) {
        REQUIRE(status->postRestoreHandle == handle);
      }
    };

    REQUIRE_NOTHROW(firstRti->queryFederationRestoreStatus());
    REQUIRE(firstFederate.waitForStatusReports(1U));
    REQUIRE(firstFederate.federationRestoreStatusReports.size() == 1U);
    auto const& firstRestoringStatuses =
        firstFederate.federationRestoreStatusReports.back();
    REQUIRE(firstRestoringStatuses.size() == 2U);
    requireStatus(
        firstRestoringStatuses,
        firstHandle,
        rti1516_2025::FEDERATE_RESTORING,
        true);
    requireStatus(
        firstRestoringStatuses,
        secondHandle,
        rti1516_2025::FEDERATE_RESTORING,
        true);

    REQUIRE_NOTHROW(secondRti->queryFederationRestoreStatus());
    REQUIRE(secondFederate.waitForStatusReports(1U));
    REQUIRE(secondFederate.saveCompleteCount == 1U);
    REQUIRE(secondFederate.restoreSucceededCount == 0U);
    REQUIRE(secondFederate.restoreBegunCount == 1U);
    REQUIRE(secondFederate.restoreInitiateCount == 1U);
    REQUIRE(secondFederate.federationRestoreStatusReports.size() == 1U);
    auto const& secondRestoringStatuses =
        secondFederate.federationRestoreStatusReports.back();
    REQUIRE(secondRestoringStatuses.size() == 2U);
    requireStatus(
        secondRestoringStatuses,
        firstHandle,
        rti1516_2025::FEDERATE_RESTORING,
        true);
    requireStatus(
        secondRestoringStatuses,
        secondHandle,
        rti1516_2025::FEDERATE_RESTORING,
        true);

    REQUIRE_NOTHROW(firstRti->federateRestoreComplete());
    REQUIRE(firstFederate.restoreCompleteCount == 0U);
    REQUIRE_NOTHROW(firstRti->queryFederationRestoreStatus());
    REQUIRE(firstFederate.waitForStatusReports(2U));
    REQUIRE(firstFederate.federationRestoreStatusReports.size() == 2U);
    auto const& firstWaitingStatuses =
        firstFederate.federationRestoreStatusReports.back();
    REQUIRE(firstWaitingStatuses.size() == 2U);
    requireStatus(
        firstWaitingStatuses,
        firstHandle,
        rti1516_2025::FEDERATE_WAITING_FOR_FEDERATION_TO_RESTORE,
        true);
    requireStatus(
        firstWaitingStatuses,
        secondHandle,
        rti1516_2025::FEDERATE_RESTORING,
        true);

    REQUIRE_NOTHROW(secondRti->queryFederationRestoreStatus());
    REQUIRE(secondFederate.waitForStatusReports(2U));
    REQUIRE(secondFederate.federationRestoreStatusReports.size() == 2U);
    auto const& secondWaitingStatuses =
        secondFederate.federationRestoreStatusReports.back();
    REQUIRE(secondWaitingStatuses.size() == 2U);
    requireStatus(
        secondWaitingStatuses,
        firstHandle,
        rti1516_2025::FEDERATE_WAITING_FOR_FEDERATION_TO_RESTORE,
        true);
    requireStatus(
        secondWaitingStatuses,
        secondHandle,
        rti1516_2025::FEDERATE_RESTORING,
        true);

    REQUIRE_NOTHROW(secondRti->federateRestoreComplete());
    REQUIRE(secondFederate.waitForCount(
        &ProcessRestoreFederateAmbassador::restoreCompleteCount, 1U));
    REQUIRE(secondFederate.restoreCompleteCount == 1U);

    REQUIRE_NOTHROW(firstRti->queryFederationRestoreStatus());
    REQUIRE(firstFederate.waitForCount(
        &ProcessRestoreFederateAmbassador::restoreCompleteCount, 1U));
    REQUIRE(firstFederate.waitForStatusReports(3U));
    REQUIRE(firstFederate.restoreCompleteCount == 1U);
    REQUIRE(firstFederate.federationRestoreStatusReports.size() == 3U);
    auto const& firstTerminalStatuses =
        firstFederate.federationRestoreStatusReports.back();
    REQUIRE(firstTerminalStatuses.size() == 2U);
    requireStatus(
        firstTerminalStatuses,
        firstHandle,
        rti1516_2025::NO_RESTORE_IN_PROGRESS,
        false);
    requireStatus(
        firstTerminalStatuses,
        secondHandle,
        rti1516_2025::NO_RESTORE_IN_PROGRESS,
        false);

    REQUIRE_NOTHROW(secondRti->queryFederationRestoreStatus());
    REQUIRE(secondFederate.waitForStatusReports(3U));
    REQUIRE(secondFederate.federationRestoreStatusReports.size() == 3U);
    auto const& secondTerminalStatuses =
        secondFederate.federationRestoreStatusReports.back();
    REQUIRE(secondTerminalStatuses.size() == 2U);
    requireStatus(
        secondTerminalStatuses,
        firstHandle,
        rti1516_2025::NO_RESTORE_IN_PROGRESS,
        false);
    requireStatus(
        secondTerminalStatuses,
        secondHandle,
        rti1516_2025::NO_RESTORE_IN_PROGRESS,
        false);
    REQUIRE(firstFederate.callbackOrder ==
            std::vector<std::string>{
                "restore-request-succeeded",
                "restore-begun",
                "restore-initiate",
                "restore-status",
                "restore-status",
                "restore-complete",
                "restore-status"});
    REQUIRE(secondFederate.callbackOrder ==
            std::vector<std::string>{
                "restore-begun",
                "restore-initiate",
                "restore-status",
                "restore-status",
                "restore-complete",
                "restore-status"});

    REQUIRE_NOTHROW(secondRti->resignFederationExecution(NO_ACTION));
    secondJoined = false;
    REQUIRE_NOTHROW(secondRti->disconnect());
    REQUIRE_NOTHROW(firstRti->resignFederationExecution(NO_ACTION));
    firstJoined = false;
    REQUIRE_NOTHROW(firstRti->disconnect());
  } catch (...) {
    clientError = std::current_exception();
    if (secondJoined) {
      try {
        secondRti->resignFederationExecution(NO_ACTION);
      } catch (...) {
      }
    }
    if (firstJoined) {
      try {
        firstRti->resignFederationExecution(NO_ACTION);
      } catch (...) {
      }
    }
    try {
      secondRti->disconnect();
    } catch (...) {
    }
    try {
      firstRti->disconnect();
    } catch (...) {
    }
  }
  if (listener) {
    listener.reset();
  }
  if (server.joinable()) {
    server.join();
  }
  if (clientError) {
    std::rethrow_exception(clientError);
  }
  REQUIRE_FALSE(serverError);
}
#endif

#if defined(UMBRA_ENABLE_EMBEDDED_FEDERATION_MANAGEMENT)
#endif
#endif
