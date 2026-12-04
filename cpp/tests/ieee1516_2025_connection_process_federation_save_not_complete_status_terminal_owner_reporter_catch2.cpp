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
    "RTIambassadors preserve terminal federation save status after an owner-reported process save failure",
    "[integration][foundation][federation-management][save-restore][transport][process-boundary][public-endpoint][multi-federate][owner-reporter][2025][save-not-complete][terminal-save-status][multi-federate-callback-ordering][process-federation-save-not-complete-status-terminal-owner-reporter][rti.service.request-federation-save][rti.service.federate-save-begun][rti.service.federate-save-not-complete][rti.service.query-federation-save-status][federate.callback.initiate-federate-save][federate.callback.federation-not-saved][federate.callback.federation-save-status-response]") {
  using umbra::detail::ProcessTransportListener;

  constexpr wchar_t const* federationName =
      L"process-federation-save-status-owner-reporter-execution";
  constexpr wchar_t const* ownerType =
      L"process-federation-save-status-owner-reporter-owner-type";
  constexpr wchar_t const* receiverType =
      L"process-federation-save-status-owner-reporter-receiver-type";
  constexpr wchar_t const* saveLabel =
      L"process-federation-save-status-owner-reporter-label";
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
          ProcessFederationServiceOptions{false});
      auto ownerConnection = listener->accept(
          nullptr,
          {"process-federation-save-status-owner-reporter-server", 0x9758U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession ownerSession(ownerConnection);
      auto ownerHandler = service.handlerFor(ownerSession);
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
          ownerSession,
          ownerHandler,
          TransportServiceOperation::create_federation_execution,
          "The owner-reporter terminal save-status server lost Create.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::join_federation_execution,
          "The owner-reporter terminal save-status server lost owner Join.");

      auto receiverConnection = listener->accept(
          nullptr,
          {"process-federation-save-status-owner-reporter-server", 0x9759U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession receiverSession(receiverConnection);
      auto receiverHandler = service.handlerFor(receiverSession);
      serveExpected(
          receiverSession,
          receiverHandler,
          TransportServiceOperation::join_federation_execution,
          "The owner-reporter terminal save-status server lost receiver Join.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::request_federation_save,
          "The owner-reporter terminal save-status server lost Request Federation Save.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::receive_interaction,
          "The owner-reporter terminal save-status server lost owner initiation polling.");
      serveExpected(
          receiverSession,
          receiverHandler,
          TransportServiceOperation::receive_interaction,
          "The owner-reporter terminal save-status server lost receiver initiation polling.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::federate_save_begun,
          "The owner-reporter terminal save-status server lost owner Federate Save Begun.");
      serveExpected(
          receiverSession,
          receiverHandler,
          TransportServiceOperation::federate_save_begun,
          "The owner-reporter terminal save-status server lost receiver Federate Save Begun.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::federate_save_not_complete,
          "The owner-reporter terminal save-status server lost owner Federate Save Not Complete.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::receive_interaction,
          "The owner-reporter terminal save-status server lost owner failure polling.");
      serveExpected(
          receiverSession,
          receiverHandler,
          TransportServiceOperation::receive_interaction,
          "The owner-reporter terminal save-status server lost receiver failure polling.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::query_federation_save_status,
          "The owner-reporter terminal save-status server lost the owner terminal-status query.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::receive_interaction,
          "The owner-reporter terminal save-status server lost owner terminal-status polling.");
      serveExpected(
          receiverSession,
          receiverHandler,
          TransportServiceOperation::query_federation_save_status,
          "The owner-reporter terminal save-status server lost the receiver terminal-status query.");
      serveExpected(
          receiverSession,
          receiverHandler,
          TransportServiceOperation::receive_interaction,
          "The owner-reporter terminal save-status server lost receiver terminal-status polling.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::resign_federation_execution,
          "The owner-reporter terminal save-status server lost owner Resign.");
      serveExpected(
          receiverSession,
          receiverHandler,
          TransportServiceOperation::resign_federation_execution,
          "The owner-reporter terminal save-status server lost receiver Resign.");
      umbra::test::serveProcessSessionTermination(
          ownerSession, ownerHandler,
          "The ieee1516-2025-connection-process-federation-save-not-complete-status-terminal-owner-reporter-catch2 test lost session termination.");
      umbra::test::serveProcessSessionTermination(
          receiverSession, receiverHandler,
          "The ieee1516-2025-connection-process-federation-save-not-complete-status-terminal-owner-reporter-catch2 test lost session termination.");
      service.detach(receiverSession);
      service.detach(ownerSession);
      receiverConnection->close();
      ownerConnection->close();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  ProcessSaveFederateAmbassador ownerFederate;
  ProcessSaveFederateAmbassador receiverFederate;
  auto ownerRti = makeRti();
  auto receiverRti = makeRti();
  auto ownerConfiguration = RtiConfiguration::createConfiguration()
                                .withConfigurationName(
                                    L"process-federation-save-status-owner-reporter-owner")
                                .withRtiAddress(
                                    L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto receiverConfiguration = RtiConfiguration::createConfiguration()
                                   .withConfigurationName(
                                       L"process-federation-save-status-owner-reporter-receiver")
                                   .withRtiAddress(
                                       L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  // One process poll admits the expected event, but its stream reader may
  // submit the callback just after a zero-duration Evoke checks the queue.
  // Wait for that callback without issuing a second, unscripted process poll.
  constexpr double callbackWaitSeconds = 2.0;
  try {
    REQUIRE(ownerRti->connect(ownerFederate, HLA_EVOKED, ownerConfiguration)
                .addressUsed);
    REQUIRE_NOTHROW(ownerRti->createFederationExecution(
        federationName,
        L"server-owned-process-federation-save-status-owner-reporter-fom.xml"));
    auto const ownerHandle =
        ownerRti->joinFederationExecution(ownerType, federationName);
    REQUIRE(ownerHandle.isValid());

    REQUIRE(receiverRti->connect(
                receiverFederate,
                HLA_EVOKED,
                receiverConfiguration)
                .addressUsed);
    auto const receiverHandle =
        receiverRti->joinFederationExecution(receiverType, federationName);
    REQUIRE(receiverHandle.isValid());

    REQUIRE_NOTHROW(ownerRti->requestFederationSave(saveLabel));
    REQUIRE_FALSE(ownerRti->evokeCallback(callbackWaitSeconds));
    REQUIRE(ownerFederate.initiateCount == 1U);
    REQUIRE(ownerFederate.initiateLabel == saveLabel);
    REQUIRE_FALSE(receiverRti->evokeCallback(callbackWaitSeconds));
    REQUIRE(receiverFederate.initiateCount == 1U);
    REQUIRE(receiverFederate.initiateLabel == saveLabel);

    REQUIRE_NOTHROW(ownerRti->federateSaveBegun());
    REQUIRE_NOTHROW(receiverRti->federateSaveBegun());
    REQUIRE_NOTHROW(ownerRti->federateSaveNotComplete());
    REQUIRE(ownerFederate.notSavedCount == 0U);
    REQUIRE(receiverFederate.notSavedCount == 0U);
    REQUIRE_FALSE(ownerRti->evokeCallback(callbackWaitSeconds));
    REQUIRE_FALSE(receiverRti->evokeCallback(callbackWaitSeconds));
    REQUIRE(ownerFederate.notSavedCount == 1U);
    REQUIRE(receiverFederate.notSavedCount == 1U);
    REQUIRE(ownerFederate.notSavedReason ==
            rti1516_2025::FEDERATE_REPORTED_FAILURE_DURING_SAVE);
    REQUIRE(receiverFederate.notSavedReason ==
            rti1516_2025::FEDERATE_REPORTED_FAILURE_DURING_SAVE);

    REQUIRE_NOTHROW(ownerRti->queryFederationSaveStatus());
    REQUIRE_FALSE(ownerRti->evokeCallback(callbackWaitSeconds));
    REQUIRE(ownerFederate.federationSaveStatusReports.size() == 1U);
    REQUIRE(ownerFederate.federationSaveStatusReports.back().size() == 2U);
    REQUIRE(ownerFederate.federationSaveStatusReports.back()[0].first ==
            ownerHandle);
    REQUIRE(ownerFederate.federationSaveStatusReports.back()[0].second ==
            rti1516_2025::NO_SAVE_IN_PROGRESS);
    REQUIRE(ownerFederate.federationSaveStatusReports.back()[1].first ==
            receiverHandle);
    REQUIRE(ownerFederate.federationSaveStatusReports.back()[1].second ==
            rti1516_2025::NO_SAVE_IN_PROGRESS);

    REQUIRE_NOTHROW(receiverRti->queryFederationSaveStatus());
    REQUIRE_FALSE(receiverRti->evokeCallback(callbackWaitSeconds));
    REQUIRE(receiverFederate.federationSaveStatusReports.size() == 1U);
    REQUIRE(receiverFederate.federationSaveStatusReports.back().size() == 2U);
    REQUIRE(receiverFederate.federationSaveStatusReports.back()[0].first ==
            ownerHandle);
    REQUIRE(receiverFederate.federationSaveStatusReports.back()[0].second ==
            rti1516_2025::NO_SAVE_IN_PROGRESS);
    REQUIRE(receiverFederate.federationSaveStatusReports.back()[1].first ==
            receiverHandle);
    REQUIRE(receiverFederate.federationSaveStatusReports.back()[1].second ==
            rti1516_2025::NO_SAVE_IN_PROGRESS);

    REQUIRE_NOTHROW(ownerRti->resignFederationExecution(NO_ACTION));
    REQUIRE_NOTHROW(receiverRti->resignFederationExecution(NO_ACTION));
    REQUIRE_NOTHROW(ownerRti->disconnect());
    REQUIRE_NOTHROW(receiverRti->disconnect());
  } catch (...) {
    clientError = std::current_exception();
    // A failed assertion can leave the scripted server expecting a different
    // operation. Closing both process streams unblocks that server; sending a
    // synchronous Resign at this point could wait forever for a reply.
    receiverRti.reset();
    ownerRti.reset();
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
#endif
