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
#include <map>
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
#include <RTI/encoding/HLAvariableArray.h>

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
    "RTIambassador reports process service invocation exceptions through HLAreportException when enabled",
    "[integration][development-profile][foundation][mom][switches]"
    "[process-mom-service-exception-report][transport][process-boundary][public-endpoint][2025]"
    "[mom-other-report-single-federate-region]"
    "[rti.service.connect][rti.service.create-federation-execution]"
    "[rti.service.join-federation-execution][rti.service.get-interaction-class-handle]"
    "[rti.service.get-parameter-handle][rti.service.get-object-class-handle]"
    "[rti.service.get-transportation-type-handle][rti.service.subscribe-interaction-class]"
    "[rti.service.unsubscribe-interaction-class][rti.service.send-interaction]"
    "[rti.service.get-exception-reporting-switch][rti.service.set-exception-reporting-switch]"
    "[rti.service.set-convey-region-designator-sets-switch]"
    "[requirement-candidate-content-clauses-11-management-object-model-page-291-l47-15]"
    "[rti.service.enable-callbacks][rti.service.disable-callbacks][rti.service.evoke-callback]"
    "[rti.service.resign-federation-execution][rti.service.disconnect]"
    "[federate.callback.receive-interaction]") {
  struct Report {
    rti1516_2025::InteractionClassHandle interaction;
    ParameterHandleValueMap parameters;
    rti1516_2025::TransportationTypeHandle transportation;
    rti1516_2025::FederateHandle producer;
    std::size_t tagSize;
    bool sentRegions;
    std::size_t sentRegionCount = 0U;
  };
  class ReportingFederate final : public NullFederateAmbassador {
   public:
    void receiveInteraction(
        rti1516_2025::InteractionClassHandle const& interaction,
        ParameterHandleValueMap const& parameters,
        VariableLengthData const& tag,
        rti1516_2025::TransportationTypeHandle const& transportation,
        rti1516_2025::FederateHandle const& producer,
        rti1516_2025::RegionHandleSet const* sentRegions) override {
      reports.push_back({interaction, parameters, transportation, producer,
                         tag.size(), sentRegions != nullptr,
                         sentRegions == nullptr ? 0U : sentRegions->size()});
    }
    std::vector<Report> reports;
  };

  auto runScenario = [&](CallbackModel callbackModel, bool pushEvents) {
    auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
    REQUIRE(listener);
    auto const port = listener->address().port;
    REQUIRE(port != 0U);
    constexpr wchar_t const* federationName = L"process-service-exception-reports";
    std::exception_ptr serverError;
    std::atomic<bool> rejectNextReport{false};
    std::thread server([&] {
      try {
        EmbeddedFederationRegistry registry;
        auto federationDefinition = composedProcessDefinition();
        ProcessFederationServiceOptions serviceOptions{pushEvents};
        umbra::test::configureProcessFomPreparation(
            serviceOptions, federationDefinition);
        ProcessFederationService service(
            registry, std::move(federationDefinition), std::move(serviceOptions));
        auto connection = listener->accept(
            nullptr, {"service-exception-report-server", 0x9E23U},
            [](std::wstring) {}, [](std::wstring) { return false; });
        ProcessTransportSession session(connection);
        auto handler = service.handlerFor(session);
        umbra::test::serveProcessSessionTermination(
            session,
            [&](TransportServiceMessage const& request) {
              if (request.operation == TransportServiceOperation::report_service_exception &&
                  rejectNextReport.exchange(false)) {
                return TransportServiceMessage{
                    TransportServiceMessageKind::response, request.operation,
                    TransportServiceStatus::internal_error, request.requestId, {}};
              }
              return handler(request);
            },
            "service-exception report process session did not terminate");
        service.detach(session);
        connection->close();
      } catch (...) {
        serverError = std::current_exception();
      }
    });

    ReportingFederate federate;
    auto rti = makeRti();
    auto configuration = RtiConfiguration::createConfiguration()
                             .withConfigurationName(L"service-exception-report-client")
                             .withRtiAddress(L"tcp://127.0.0.1:" + std::to_wstring(port));
    std::exception_ptr clientError;
    bool joined = false;
    try {
      REQUIRE(rti->connect(federate, callbackModel, configuration).addressUsed);
      rti->createFederationExecution(federationName, L"server-owned-fom.xml");
      auto const joinedHandle = rti->joinFederationExecution(
          L"reported-federate", L"exception-report-test", federationName);
      joined = true;
      REQUIRE(joinedHandle.isValid());
      auto const reportClass = rti->getInteractionClassHandle(
          L"HLAinteractionRoot.HLAmanager.HLAfederate.HLAreport.HLAreportException");
      auto const serviceParameter = rti->getParameterHandle(reportClass, L"HLAservice");
      auto const exceptionParameter = rti->getParameterHandle(reportClass, L"HLAexception");
      auto const federateParameter = rti->getParameterHandle(reportClass, L"HLAfederate");
      auto const reliable = rti->getTransportationTypeHandle(L"HLAreliable");
      REQUIRE(reportClass.isValid());
      REQUIRE(serviceParameter.isValid());
      REQUIRE(exceptionParameter.isValid());
      REQUIRE(federateParameter.isValid());
      REQUIRE(reliable.isValid());
      rti->subscribeInteractionClass(reportClass, true);
      rti->setConveyRegionDesignatorSetsSwitch(true);
      auto drain = [&] {
        try {
          while (rti->evokeCallback(0.0)) {}
        } catch (rti1516_2025::Exception const& error) {
          auto const diagnostic = error.name() + L": " + error.what();
          std::string printable;
          for (auto character : diagnostic) {
            printable.push_back(character <= 127 ? static_cast<char>(character) : '?');
          }
          throw std::runtime_error(printable);
        }
      };
      auto failLookup = [&] {
        std::wstring description;
        try {
          static_cast<void>(rti->getObjectClassHandle(L"HLAobjectRoot.UndefinedReportProbe"));
        } catch (rti1516_2025::NameNotFound const& exception) {
          description = exception.name();
          if (!exception.what().empty()) {
            description += L": " + exception.what();
          }
        }
        REQUIRE_FALSE(description.empty()); // The original typed service exception survives.
        return description;
      };

      REQUIRE_FALSE(rti->getExceptionReportingSwitch());
      static_cast<void>(failLookup());
      drain();
      REQUIRE(federate.reports.empty());

      rti->setExceptionReportingSwitch(true);
      REQUIRE(rti->getExceptionReportingSwitch());
      auto const expectedException = failLookup();
      drain();
      REQUIRE(federate.reports.size() == 1U);
      auto const& report = federate.reports.front();
      REQUIRE(report.interaction == reportClass);
      REQUIRE(report.parameters.size() == 3U);
      REQUIRE(report.transportation == reliable);
      REQUIRE_FALSE(report.producer.isValid());
      REQUIRE(report.tagSize == 0U);
      REQUIRE(report.sentRegions);
      REQUIRE(report.sentRegionCount == 1U);
      rti1516_2025::HLAunicodeString decodedService;
      REQUIRE_NOTHROW(decodedService.decode(report.parameters.at(serviceParameter)));
      REQUIRE(decodedService.get() == L"Get Object Class Handle");
      rti1516_2025::HLAunicodeString decodedException;
      REQUIRE_NOTHROW(decodedException.decode(report.parameters.at(exceptionParameter)));
      REQUIRE(decodedException.get() == expectedException);
      rti1516_2025::HLAvariableArray decodedFederate{rti1516_2025::HLAbyte{}};
      REQUIRE_NOTHROW(decodedFederate.decode(report.parameters.at(federateParameter)));
      auto const handleEncoding = joinedHandle.encode();
      auto const& reportedHandle = report.parameters.at(federateParameter);
      REQUIRE(reportedHandle.size() == handleEncoding.size());
      REQUIRE(std::memcmp(reportedHandle.data(), handleEncoding.data(), handleEncoding.size()) == 0);

      // Change the switch through MOM, not through a client-side cached setter.
      auto const switches = rti->getInteractionClassHandle(
          L"HLAinteractionRoot.HLAmanager.HLAfederate.HLAadjust.HLAsetSwitches");
      auto const exceptionSwitch = rti->getParameterHandle(switches, L"HLAexceptionReporting");
      rti->sendInteraction(switches,
          {{exceptionSwitch, rti1516_2025::HLAinteger32BE(0).encode()}}, VariableLengthData{});
      static_cast<void>(failLookup());
      drain();
      REQUIRE(federate.reports.size() == 1U);
      rti->sendInteraction(switches,
          {{exceptionSwitch, rti1516_2025::HLAinteger32BE(1).encode()}}, VariableLengthData{});
      static_cast<void>(failLookup());
      drain();
      REQUIRE(federate.reports.size() == 2U);

      // Subscription is checked again at callback time for already queued reports.
      rti->disableCallbacks();
      static_cast<void>(failLookup());
      REQUIRE(federate.reports.size() == 2U);
      rti->unsubscribeInteractionClass(reportClass);
      rti->enableCallbacks();
      drain();
      REQUIRE(federate.reports.size() == 2U);
      static_cast<void>(failLookup());
      drain();
      REQUIRE(federate.reports.size() == 2U);
      rti->subscribeInteractionClass(reportClass, true);
      static_cast<void>(failLookup());
      drain();
      REQUIRE(federate.reports.size() == 3U);

      // Failure to route advisory traffic must not replace the original exception.
      rejectNextReport.store(true);
      REQUIRE(failLookup() == expectedException);
      REQUIRE_FALSE(rejectNextReport.load());
      drain();
      REQUIRE(federate.reports.size() == 3U);

      rti->resignFederationExecution(NO_ACTION);
      joined = false;
      rti->disconnect();
    } catch (...) {
      clientError = std::current_exception();
      if (joined) {
        try { rti->resignFederationExecution(NO_ACTION); } catch (...) {}
      }
      try { rti->disconnect(); } catch (...) {}
    }
    listener.reset();
    server.join();
    if (clientError) {
      std::rethrow_exception(clientError);
    }
    REQUIRE_FALSE(serverError);
    REQUIRE_FALSE(joined);
  };
  SECTION("HLA_EVOKED pull") { runScenario(HLA_EVOKED, false); }
  SECTION("HLA_EVOKED push") { runScenario(HLA_EVOKED, true); }
  SECTION("HLA_IMMEDIATE pull") { runScenario(HLA_IMMEDIATE, false); }
  SECTION("HLA_IMMEDIATE push") { runScenario(HLA_IMMEDIATE, true); }
}
#endif
#endif
