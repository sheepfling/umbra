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
#include "internal/federation/process_federation_service_host.hpp"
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

class ProcessImplicitAdvanceFederateAmbassador final
    : public NullFederateAmbassador {
 public:
  void timeConstrainedEnabled(
      rti1516_2025::LogicalTime const& time) override {
    constrainedEnabledTime = time.toString();
  }

  void timeRegulationEnabled(
      rti1516_2025::LogicalTime const& time) override {
    regulationEnabledTime = time.toString();
    callbackOrder.push_back('R');
  }

  void timeAdvanceGrant(
      rti1516_2025::LogicalTime const& time) override {
    grantTimes.push_back(time.toString());
    callbackOrder.push_back('G');
  }

  void receiveInteraction(
      rti1516_2025::InteractionClassHandle const& interactionClass,
      ParameterHandleValueMap const&,
      VariableLengthData const&,
      rti1516_2025::TransportationTypeHandle const&,
      rti1516_2025::FederateHandle const& producer,
      rti1516_2025::RegionHandleSet const*,
      rti1516_2025::LogicalTime const& time,
      rti1516_2025::OrderType sentOrder,
      rti1516_2025::OrderType receivedOrder,
      rti1516_2025::MessageRetractionHandle const* retraction) override {
    ++deliveryCount;
    deliveredClass = interactionClass;
    deliveredProducer = producer;
    deliveredTime = time.toString();
    deliveredSentOrder = sentOrder;
    deliveredReceivedOrder = receivedOrder;
    deliveredRetractionValid = retraction && retraction->isValid();
    callbackOrder.push_back('I');
  }

  std::wstring constrainedEnabledTime;
  std::wstring regulationEnabledTime;
  std::vector<std::wstring> grantTimes;
  std::size_t deliveryCount = 0U;
  rti1516_2025::InteractionClassHandle deliveredClass;
  rti1516_2025::FederateHandle deliveredProducer;
  std::wstring deliveredTime;
  rti1516_2025::OrderType deliveredSentOrder = rti1516_2025::RECEIVE;
  rti1516_2025::OrderType deliveredReceivedOrder = rti1516_2025::RECEIVE;
  bool deliveredRetractionValid = false;
  std::vector<char> callbackOrder;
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
using umbra::detail::ProcessFederationServiceHost;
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
  if (relative == std::filesystem::path(
                      "examples/RestaurantFOMmodule-2025.xml")) {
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
    throw std::runtime_error(
        "The public process FOM did not compose: " + result.diagnostics);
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
    "RTIambassador rejects a process time advance while time regulation enable is pending",
    "[integration][foundation][time-management][time-role][time-advance][transport][process-boundary][public-endpoint][rti.service.enable-time-regulation][rti.service.time-advance-request][rti.error.request-for-time-regulation-pending][federate.callback.time-regulation-enabled]") {
  constexpr wchar_t const* federationName =
      L"process-time-advance-time-regulation-pending-execution";
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      auto definition = composedProcessDefinition();
      ProcessFederationServiceOptions serviceOptions;
      umbra::test::configureProcessFomPreparation(serviceOptions, definition);
      ProcessFederationService service(
          registry, std::move(definition), std::move(serviceOptions));
      auto connection = listener->accept(
          nullptr,
          {"process-time-advance-time-regulation-pending-server", 0x9207U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      std::atomic_bool serverTimedOut = false;
      std::jthread timeoutGuard([connection, &serverTimedOut](
                                    std::stop_token stop) {
        std::mutex waitMutex;
        std::condition_variable_any waitCondition;
        std::unique_lock waitLock(waitMutex);
        waitCondition.wait_for(
            waitLock, stop, std::chrono::seconds(10), [] { return false; });
        if (!stop.stop_requested()) {
          serverTimedOut = true;
          connection->close();
        }
      });
      ProcessTransportSession session(connection);
      auto handler = service.handlerFor(session);
      auto serveExpected = [&](TransportServiceOperation operation) {
        return umbra::test::servePrimaryProcessRequestWithSuccessfulInvocationReports(
            session, handler,
            [&](TransportServiceMessage const& request) {
              if (request.operation != operation) {
                throw std::runtime_error(
                    "The process time-regulation-pending server received an unexpected operation.");
              }
              return handler(request);
            },
            operation);
      };
      if (!serveExpected(TransportServiceOperation::create_federation_execution) ||
          !serveExpected(TransportServiceOperation::join_federation_execution) ||
          !serveExpected(TransportServiceOperation::enable_time_regulation) ||
          !serveExpected(TransportServiceOperation::report_successful_void_service_invocation) ||
          !serveExpected(TransportServiceOperation::resign_federation_execution)) {
        throw std::runtime_error(
            "The process time-regulation-pending server lost a temporal request.");
      }
      umbra::test::serveProcessSessionTermination(
          session, handler,
          "The process time-regulation-pending server lost session termination.");
      timeoutGuard.request_stop();
      if (serverTimedOut) {
        throw std::runtime_error(
            "The process time-regulation-pending server timed out before Resign.");
      }
      service.detach(session);
      connection->close();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  ProcessTimeFederateAmbassador federate;
  auto rti = makeRti();
  auto configuration = RtiConfiguration::createConfiguration()
                           .withConfigurationName(
                               L"process-time-advance-time-regulation-pending-client")
                           .withRtiAddress(
                               L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  try {
    auto const connectionResult = rti->connect(federate, HLA_EVOKED, configuration);
    REQUIRE(connectionResult.addressUsed);
    REQUIRE_NOTHROW(rti->createFederationExecution(
        federationName, L"server-owned-fom.xml"));
    auto const joined = rti->joinFederationExecution(
        L"process-time-advance-time-regulation-pending-type", federationName);
    REQUIRE(joined.isValid());

    REQUIRE_NOTHROW(
        rti->enableTimeRegulation(rti1516_2025::HLAinteger64Interval(1)));
    REQUIRE(federate.timeRegulationEnabledCount == 0U);
    REQUIRE_THROWS_AS(
        rti->timeAdvanceRequest(rti1516_2025::HLAinteger64Time(5)),
        rti1516_2025::RequestForTimeRegulationPending);
    REQUIRE(federate.timeAdvanceGrantCount == 0U);
    REQUIRE_FALSE(rti->evokeCallback(0.0));
    REQUIRE(federate.timeRegulationEnabledCount == 1U);
    REQUIRE(
        federate.timeRegulationEnabledImplementation == L"HLAinteger64Time");
    REQUIRE_NOTHROW(rti->resignFederationExecution(NO_ACTION));
    rti->disconnect();
  } catch (...) {
    clientError = std::current_exception();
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

TEST_CASE(
    "Process time-regulation enablement advances through queued TSO before Time Regulation Enabled",
    "[integration][foundation][process-boundary][public-endpoint]"
    "[time-management][tso][time-regulation-implicit-advance-process]"
    "[time-regulation-smallest-feasible-enable-time]"
    "[rti.service.enable-time-regulation][rti.service.enable-time-constrained]"
    "[federate.callback.receive-interaction][federate.callback.time-regulation-enabled][2025]") {
  constexpr wchar_t const* federationName =
      L"process-time-regulation-implicit-advance-execution";
  constexpr wchar_t const* interactionName =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";

  EmbeddedFederationRegistry registry;
  auto definition = composedProcessDefinition();
  ProcessFederationServiceOptions serviceOptions;
  umbra::test::configureProcessFomPreparation(serviceOptions, definition);
  ProcessFederationServiceHost authority(
      registry,
      definition,
      {"127.0.0.1", 0U},
      {"process-time-regulation-implicit-advance-authority", 0x9237U},
      serviceOptions);
  authority.start();
  REQUIRE(authority.address().port != 0U);

  ProcessImplicitAdvanceFederateAmbassador producerReports;
  ProcessImplicitAdvanceFederateAmbassador enablingReports;
  ProcessImplicitAdvanceFederateAmbassador peerReports;
  auto producer = makeRti();
  auto enabling = makeRti();
  auto peer = makeRti();
  auto const address =
      L"tcp://127.0.0.1:" + std::to_wstring(authority.address().port);
  auto connectFor = [&](RTIambassador& rti,
                        ProcessImplicitAdvanceFederateAmbassador& reports,
                        std::wstring const& name) {
    auto const configuration = RtiConfiguration::createConfiguration()
                                   .withConfigurationName(name)
                                   .withRtiAddress(address);
    return rti.connect(reports, HLA_EVOKED, configuration).addressUsed;
  };
  REQUIRE(connectFor(*producer, producerReports, L"implicit-producer"));
  REQUIRE(connectFor(*enabling, enablingReports, L"implicit-enabling"));
  REQUIRE(connectFor(*peer, peerReports, L"implicit-constrained-peer"));
  REQUIRE_NOTHROW(producer->createFederationExecution(
      federationName, L"server-owned-restaurant-fom.xml"));
  auto const producerHandle = producer->joinFederationExecution(
      L"implicit-producer", L"implicit-process-type", federationName);
  REQUIRE(producerHandle.isValid());
  REQUIRE(enabling->joinFederationExecution(
      L"implicit-enabling", L"implicit-process-type", federationName)
              .isValid());
  REQUIRE(peer->joinFederationExecution(
      L"implicit-constrained-peer", L"implicit-process-type", federationName)
              .isValid());

  auto const interactionClass =
      producer->getInteractionClassHandle(interactionName);
  REQUIRE(interactionClass.isValid());
  REQUIRE(enabling->getInteractionClassHandle(interactionName) ==
          interactionClass);
  REQUIRE_NOTHROW(producer->publishInteractionClass(interactionClass));
  REQUIRE_NOTHROW(enabling->subscribeInteractionClass(interactionClass, true));

  REQUIRE_NOTHROW(enabling->enableTimeConstrained());
  for (int attempt = 0;
       attempt != 8 && enablingReports.constrainedEnabledTime.empty();
       ++attempt) {
    enabling->evokeCallback(0.25);
  }
  REQUIRE(enablingReports.constrainedEnabledTime == L"0");
  REQUIRE_NOTHROW(peer->enableTimeConstrained());
  for (int attempt = 0;
       attempt != 8 && peerReports.constrainedEnabledTime.empty(); ++attempt) {
    peer->evokeCallback(0.25);
  }
  REQUIRE(peerReports.constrainedEnabledTime == L"0");
  REQUIRE_NOTHROW(producer->enableTimeRegulation(
      rti1516_2025::HLAinteger64Interval(1)));
  for (int attempt = 0;
       attempt != 8 && producerReports.regulationEnabledTime.empty();
       ++attempt) {
    producer->evokeCallback(0.25);
  }
  REQUIRE(producerReports.regulationEnabledTime == L"0");

  auto const retraction = producer->sendInteraction(
      interactionClass,
      ParameterHandleValueMap{},
      VariableLengthData{},
      rti1516_2025::HLAinteger64Time(5));
  REQUIRE(retraction.isValid());
  REQUIRE_FALSE(enabling->evokeCallback(0.0));
  REQUIRE(enablingReports.deliveryCount == 0U);
  REQUIRE(enablingReports.regulationEnabledTime.empty());

  // The peer at 10 and lookahead 2 place the smallest feasible regulation
  // grant at 8, beyond the queued timestamp-5 interaction; there is no TAR.
  REQUIRE_NOTHROW(producer->timeAdvanceRequest(
      rti1516_2025::HLAinteger64Time(10)));
  for (int attempt = 0;
       attempt != 8 && producerReports.grantTimes.empty(); ++attempt) {
    producer->evokeCallback(0.25);
  }
  REQUIRE(producerReports.grantTimes == std::vector<std::wstring>{L"10"});
  REQUIRE_NOTHROW(peer->timeAdvanceRequest(
      rti1516_2025::HLAinteger64Time(10)));
  for (int attempt = 0; attempt != 8 && peerReports.grantTimes.empty();
       ++attempt) {
    peer->evokeCallback(0.25);
  }
  REQUIRE(peerReports.grantTimes == std::vector<std::wstring>{L"10"});
  REQUIRE(enablingReports.deliveryCount == 0U);

  REQUIRE_NOTHROW(enabling->enableTimeRegulation(
      rti1516_2025::HLAinteger64Interval(2)));
  for (int attempt = 0;
       attempt != 16 && enablingReports.regulationEnabledTime.empty();
       ++attempt) {
    enabling->evokeCallback(0.25);
  }
  REQUIRE_FALSE(enablingReports.regulationEnabledTime.empty());
  REQUIRE(std::stoll(enablingReports.regulationEnabledTime) == 8);
  REQUIRE(enablingReports.callbackOrder == std::vector<char>{'I', 'R'});
  REQUIRE(enablingReports.grantTimes.empty());
  REQUIRE(enablingReports.deliveryCount == 1U);
  REQUIRE(enablingReports.deliveredClass == interactionClass);
  REQUIRE(enablingReports.deliveredProducer == producerHandle);
  REQUIRE(enablingReports.deliveredTime == L"5");
  REQUIRE(enablingReports.deliveredSentOrder == rti1516_2025::TIMESTAMP);
  REQUIRE(enablingReports.deliveredReceivedOrder == rti1516_2025::TIMESTAMP);
  REQUIRE(enablingReports.deliveredRetractionValid);
  enabling->evokeCallback(0.0);
  REQUIRE(enablingReports.deliveryCount == 1U);
  REQUIRE(enablingReports.grantTimes.empty());

  REQUIRE_NOTHROW(peer->resignFederationExecution(NO_ACTION));
  REQUIRE_NOTHROW(enabling->resignFederationExecution(NO_ACTION));
  REQUIRE_NOTHROW(producer->resignFederationExecution(NO_ACTION));
  REQUIRE_NOTHROW(producer->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(peer->disconnect());
  REQUIRE_NOTHROW(enabling->disconnect());
  REQUIRE_NOTHROW(producer->disconnect());
  authority.stop();
  REQUIRE_NOTHROW(authority.rethrowIfFailed());
}

#endif
#endif
