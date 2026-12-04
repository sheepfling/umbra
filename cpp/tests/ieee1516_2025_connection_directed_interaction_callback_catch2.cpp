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
    "RTIambassador delivers a directed interaction through the official Evoke callback surface",
    "[integration][foundation][federation-management][interaction-management][object-management]"
    "[directed-interaction][timestamped-directed-interaction][timestamped-directed-retraction][retract][directed-routing][callbacks][callback-controls][callback-gating][callback-immediate][transport][process-boundary][public-endpoint]"
    "[process-event.receive-object-instance-discovery][process-event.receive-directed-interaction][process-event.request-retraction][federate.callback.request-retraction][process-directed-callback-control]") {
  auto runScenario = [](CallbackModel callbackModel,
                        bool timestamped,
                        bool gateCallbacks,
                        bool retractBeforeReceive,
                        bool retractAfterReceive = false) {
  class RecordingFederateAmbassador final : public NullFederateAmbassador {
   public:
    void discoverObjectInstance(
        rti1516_2025::ObjectInstanceHandle const& objectInstance,
        rti1516_2025::ObjectClassHandle const& objectClass,
        std::wstring const& objectInstanceName,
        rti1516_2025::FederateHandle const& producingFederate) override {
      discovered = true;
      discoveredObjectInstance = objectInstance;
      discoveredObjectClass = objectClass;
      discoveredObjectInstanceName = objectInstanceName;
      discoveredProducingFederate = producingFederate;
    }

    void receiveDirectedInteraction(
        rti1516_2025::InteractionClassHandle const& interactionClass,
        rti1516_2025::ObjectInstanceHandle const& objectInstance,
        rti1516_2025::ParameterHandleValueMap const& parameterValues,
        rti1516_2025::VariableLengthData const& userSuppliedTag,
        rti1516_2025::TransportationTypeHandle const& transportationType,
        rti1516_2025::FederateHandle const& producingFederate) override {
      received = true;
      receivedInteractionClass = interactionClass;
      receivedObjectInstance = objectInstance;
      receivedParameterCount = parameterValues.size();
      receivedTransportationType = transportationType;
      receivedProducingFederate = producingFederate;
      receivedTag.clear();
      if (userSuppliedTag.size() != 0U) {
        auto const* first =
            static_cast<std::uint8_t const*>(userSuppliedTag.data());
        receivedTag.assign(first, first + userSuppliedTag.size());
      }
    }

    void receiveDirectedInteraction(
        rti1516_2025::InteractionClassHandle const& interactionClass,
        rti1516_2025::ObjectInstanceHandle const& objectInstance,
        rti1516_2025::ParameterHandleValueMap const& parameterValues,
        rti1516_2025::VariableLengthData const& userSuppliedTag,
        rti1516_2025::TransportationTypeHandle const& transportationType,
        rti1516_2025::FederateHandle const& producingFederate,
        rti1516_2025::LogicalTime const& time,
        rti1516_2025::OrderType sentOrder,
        rti1516_2025::OrderType receivedOrder,
        rti1516_2025::MessageRetractionHandle const* optionalRetraction) override {
      receiveDirectedInteraction(
          interactionClass,
          objectInstance,
          parameterValues,
          userSuppliedTag,
          transportationType,
          producingFederate);
      receivedTimestampImplementationName = time.implementationName();
      auto const encoded = time.encode();
      receivedTimestampEncoding.clear();
      if (encoded.size() != 0U) {
        auto const* first = static_cast<std::uint8_t const*>(encoded.data());
        receivedTimestampEncoding.assign(first, first + encoded.size());
      }
      receivedSentOrderType = sentOrder;
      receivedReceivedOrderType = receivedOrder;
      receivedHasOptionalRetraction = optionalRetraction != nullptr;
    }

    void requestRetraction(
        rti1516_2025::MessageRetractionHandle const& retraction) override {
      ++requestRetractionCount;
      requestRetractionHandle = retraction;
    }

    bool discovered = false;
    rti1516_2025::ObjectInstanceHandle discoveredObjectInstance;
    rti1516_2025::ObjectClassHandle discoveredObjectClass;
    std::wstring discoveredObjectInstanceName;
    rti1516_2025::FederateHandle discoveredProducingFederate;
    bool received = false;
    rti1516_2025::InteractionClassHandle receivedInteractionClass;
    rti1516_2025::ObjectInstanceHandle receivedObjectInstance;
    std::size_t receivedParameterCount = 0U;
    rti1516_2025::TransportationTypeHandle receivedTransportationType;
    rti1516_2025::FederateHandle receivedProducingFederate;
    std::vector<std::uint8_t> receivedTag;
    std::wstring receivedTimestampImplementationName;
    std::vector<std::uint8_t> receivedTimestampEncoding;
    rti1516_2025::OrderType receivedSentOrderType = rti1516_2025::RECEIVE;
    rti1516_2025::OrderType receivedReceivedOrderType = rti1516_2025::RECEIVE;
    bool receivedHasOptionalRetraction = false;
    std::size_t requestRetractionCount = 0U;
    rti1516_2025::MessageRetractionHandle requestRetractionHandle;
  };

  constexpr wchar_t const* federationName =
      L"public-process-directed-callback-execution";
  constexpr wchar_t const* senderName =
      L"public-process-directed-callback-sender";
  constexpr wchar_t const* receiverName =
      L"public-process-directed-callback-receiver";
  constexpr wchar_t const* objectClassName =
      L"HLAobjectRoot.UmbraDirectedFixtureObject";
  constexpr char const* objectClassNameUtf8 =
      "HLAobjectRoot.UmbraDirectedFixtureObject";
  constexpr wchar_t const* interactionClassName =
      L"HLAinteractionRoot.UmbraDirectedFixtureInteraction";
  constexpr char const* interactionClassNameUtf8 =
      "HLAinteractionRoot.UmbraDirectedFixtureInteraction";
  constexpr wchar_t const* attributeName = L"DirectedTargetMarker";
  constexpr char const* attributeNameUtf8 = "DirectedTargetMarker";

  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  std::atomic_uint64_t expectedObjectClass{0U};
  std::atomic_uint64_t expectedAttribute{0U};
  std::atomic_uint64_t expectedInteractionClass{0U};
  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      auto definition = composedDirectedProcessDefinition();
      ProcessFederationServiceOptions options{
          callbackModel == HLA_IMMEDIATE};
      umbra::test::configureProcessFomPreparation(options, definition);
      ProcessFederationService service(
          registry, std::move(definition), std::move(options));

      auto senderConnection = listener->accept(
          nullptr,
          {"public-process-directed-callback-server", 0x9711U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession sender(senderConnection);
      auto senderHandler = service.handlerFor(sender);
      auto serveExpected = [&](ProcessTransportSession& session,
                               auto const& handler,
                               TransportServiceOperation operation,
                               char const* description) {
        if (!umbra::test::servePrimaryProcessRequest(
                session, handler,
                [&](TransportServiceMessage const& request) {
                  if (request.operation != operation) {
                    throw std::runtime_error(description);
                  }
                  auto response = handler(request);
                  return response;
                })) {
          throw std::runtime_error(description);
        }
      };

      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::create_federation_execution,
          "The public directed callback server lost Create.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::join_federation_execution,
          "The public directed callback server lost sender Join.");

      auto const objectClass =
          registry.objectClassHandleFor(federationName, objectClassNameUtf8);
      auto const attribute = registry.attributeHandleFor(
          federationName, objectClassNameUtf8, attributeNameUtf8);
      auto const interactionClass =
          registry.interactionClassHandleFor(federationName, interactionClassNameUtf8);
      if (!objectClass || !attribute || !interactionClass) {
        throw std::runtime_error(
            "The public directed callback server could not resolve its FOM handles.");
      }
      expectedObjectClass.store(*objectClass, std::memory_order_release);
      expectedAttribute.store(*attribute, std::memory_order_release);
      expectedInteractionClass.store(*interactionClass, std::memory_order_release);

      auto receiverConnection = listener->accept(
          nullptr,
          {"public-process-directed-callback-server", 0x9712U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession receiver(receiverConnection);
      auto receiverHandler = service.handlerFor(receiver);
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::join_federation_execution,
          "The public directed callback server lost receiver Join.");

      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::get_object_class_handle,
          "The public directed callback server lost sender object lookup.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::get_object_class_handle,
          "The public directed callback server lost receiver object lookup.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::get_attribute_handle,
          "The public directed callback server lost sender attribute lookup.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::get_attribute_handle,
          "The public directed callback server lost receiver attribute lookup.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::get_interaction_class_handle,
          "The public directed callback server lost sender interaction lookup.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::get_interaction_class_handle,
          "The public directed callback server lost receiver interaction lookup.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::publish_object_class_attributes,
          "The public directed callback server lost target publication.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::subscribe_object_class_attributes,
          "The public directed callback server lost target subscription.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::publish_object_class_directed_interactions,
          "The public directed callback server lost directed publication.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::subscribe_object_class_directed_interactions,
          "The public directed callback server lost directed subscription.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::register_object_instance,
          "The public directed callback server lost target registration.");
      if (callbackModel == HLA_IMMEDIATE) {
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::get_object_class_handle,
            "The public directed callback server lost immediate discovery polling.");
      } else {
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::receive_interaction,
            "The public directed callback server lost discovery polling.");
      }
      if (timestamped) {
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::enable_time_regulation,
            "The public directed callback server lost sender time-regulation enable.");
        umbra::test::serveExpectedSuccessfulVoidInvocationReport(
            serveExpected, sender, senderHandler);
      }
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::send_directed_interaction,
          "The public directed callback server lost directed Send.");
      if (retractBeforeReceive && callbackModel == HLA_IMMEDIATE) {
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::get_object_class_handle,
            "The public directed callback server lost pre-retraction admission.");
      }
      if (retractBeforeReceive) {
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::retract,
            "The public directed callback server lost directed Retract.");
      }
      if (timestamped && retractBeforeReceive && callbackModel == HLA_IMMEDIATE) {
        // The pushed retraction may acknowledge its removed reservation before
        // or after the receiver's lookup fence. Require exactly one of each.
        bool sawLookup = false;
        bool sawAcknowledgement = false;
        for (int operation = 0; operation != 2; ++operation) {
          if (!umbra::test::servePrimaryProcessRequest(
                  receiver, receiverHandler,
                  [&](TransportServiceMessage const& request) {
                    if (request.operation ==
                            TransportServiceOperation::get_object_class_handle &&
                        !sawLookup) {
                      sawLookup = true;
                    } else if (request.operation ==
                                   TransportServiceOperation::acknowledge_tso_delivery &&
                               !sawAcknowledgement) {
                      sawAcknowledgement = true;
                    } else {
                      throw std::runtime_error(
                          "The public directed callback server received an unexpected pre-delivery retraction operation.");
                    }
                    return receiverHandler(request);
                  })) {
            throw std::runtime_error(
                "The public directed callback server lost the pre-delivery retraction fence.");
          }
        }
        if (!sawLookup || !sawAcknowledgement) {
          throw std::runtime_error(
              "The public directed callback server lost the pre-delivery retraction acknowledgement.");
        }
      } else if (callbackModel == HLA_IMMEDIATE) {
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::get_object_class_handle,
            "The public directed callback server lost immediate directed polling.");
      } else {
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::receive_interaction,
            "The public directed callback server lost directed polling.");
      }
      // This fixture deliberately receives timestamped interactions in
      // RECEIVE order, so normal delivery has no TSO completion to acknowledge.
      // Normal RECEIVE delivery has no TSO completion to acknowledge.
      if (retractAfterReceive) {
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::retract,
            "The public directed callback server lost post-delivery directed Retract.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::get_object_class_handle,
            "The public directed callback server lost retraction admission.");
      }
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::resign_federation_execution,
          "The public directed callback server lost sender Resign.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::resign_federation_execution,
          "The public directed callback server lost receiver Resign.");

      umbra::test::serveProcessSessionTermination(
          sender, senderHandler,
          "The public directed callback server lost sender session termination.");
      umbra::test::serveProcessSessionTermination(
          receiver, receiverHandler,
          "The public directed callback server lost receiver session termination.");

      service.detach(sender);
      service.detach(receiver);
      senderConnection->close();
      receiverConnection->close();
    } catch (std::exception const& error) {
      serverError = std::current_exception();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  RecordingFederateAmbassador senderFederate;
  RecordingFederateAmbassador receiverFederate;
  auto senderRti = makeRti();
  auto receiverRti = makeRti();
  auto configuration = RtiConfiguration::createConfiguration()
                           .withConfigurationName(L"public-process-directed-callback-client")
                           .withRtiAddress(
                               L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool senderJoined = false;
  bool receiverJoined = false;
  try {
    REQUIRE(senderRti->connect(senderFederate, callbackModel, configuration).addressUsed);
    senderRti->createFederationExecution(
        federationName, L"server-owned-directed-callback-fom.xml");
    auto const senderHandle = senderRti->joinFederationExecution(
        senderName, L"public-process-directed-callback-type", federationName);
    senderJoined = true;

    REQUIRE(receiverRti->connect(receiverFederate, callbackModel, configuration).addressUsed);
    auto const receiverHandle = receiverRti->joinFederationExecution(
        receiverName, L"public-process-directed-callback-type", federationName);
    receiverJoined = true;

    auto const senderObjectClass = senderRti->getObjectClassHandle(objectClassName);
    auto const receiverObjectClass = receiverRti->getObjectClassHandle(objectClassName);
    auto const senderAttribute =
        senderRti->getAttributeHandle(senderObjectClass, attributeName);
    auto const receiverAttribute =
        receiverRti->getAttributeHandle(receiverObjectClass, attributeName);
    auto const senderInteraction =
        senderRti->getInteractionClassHandle(interactionClassName);
    auto const receiverInteraction =
        receiverRti->getInteractionClassHandle(interactionClassName);
    REQUIRE(senderObjectClass == receiverObjectClass);
    REQUIRE(senderAttribute == receiverAttribute);
    REQUIRE(senderInteraction == receiverInteraction);
    REQUIRE(senderAttribute ==
            rti1516_2025::umbra_binding_detail::makeAttributeHandle(
                expectedAttribute.load(std::memory_order_acquire)));
    REQUIRE(senderInteraction ==
            rti1516_2025::umbra_binding_detail::makeInteractionClassHandle(
                expectedInteractionClass.load(std::memory_order_acquire)));

    REQUIRE_NOTHROW(senderRti->publishObjectClassAttributes(
        senderObjectClass,
        rti1516_2025::AttributeHandleSet{senderAttribute}));
    REQUIRE_NOTHROW(receiverRti->subscribeObjectClassAttributes(
        receiverObjectClass,
        rti1516_2025::AttributeHandleSet{receiverAttribute},
        true));
    REQUIRE_NOTHROW(senderRti->publishObjectClassDirectedInteractions(
        senderObjectClass,
        rti1516_2025::InteractionClassHandleSet{senderInteraction}));
    REQUIRE_NOTHROW(receiverRti->subscribeObjectClassDirectedInteractions(
        receiverObjectClass,
        rti1516_2025::InteractionClassHandleSet{receiverInteraction},
        true));

    auto const objectInstance = senderRti->registerObjectInstance(senderObjectClass);
    REQUIRE(objectInstance.isValid());
    // Registration can push discovery before this call returns in the
    // IMMEDIATE model. Only EVOKED requires it to remain pending here.
    if (callbackModel == HLA_EVOKED) {
      REQUIRE_FALSE(receiverFederate.discovered);
    }
    REQUIRE_FALSE(receiverFederate.received);

    // Process Receive Interaction has one shared polling fence: registration
    // discovery is admitted before the later directed event. HLA_IMMEDIATE
    // uses the next ordinary service request as the transport polling fence.
    if (callbackModel == HLA_IMMEDIATE) {
      static_cast<void>(receiverRti->getObjectClassHandle(objectClassName));
    } else {
      // A zero-duration Evoke may return before the process callback reaches
      // the dispatcher. Section 10.57 permits a bounded wait for one callback.
      for (int attempt = 0; attempt != 2 && !receiverFederate.discovered;
           ++attempt) {
        static_cast<void>(receiverRti->evokeCallback(0.05));
      }
    }
    REQUIRE(receiverFederate.discovered);
    REQUIRE(receiverFederate.discoveredObjectInstance == objectInstance);
    REQUIRE(receiverFederate.discoveredObjectClass == receiverObjectClass);
    REQUIRE(receiverFederate.discoveredProducingFederate == senderHandle);
    REQUIRE_FALSE(receiverFederate.discoveredObjectInstanceName.empty());
    REQUIRE_FALSE(receiverFederate.received);

    std::array<std::uint8_t, 3U> encodedTag{0x44U, 0x49U, 0x52U};
    VariableLengthData userSuppliedTag(encodedTag.data(), encodedTag.size());
    bool const gatePreDeliveryRetraction =
        retractBeforeReceive && callbackModel == HLA_IMMEDIATE;
    if (gateCallbacks || gatePreDeliveryRetraction) {
      REQUIRE_NOTHROW(receiverRti->disableCallbacks());
    }
    std::vector<std::uint8_t> expectedTimestampBytes;
    std::optional<rti1516_2025::MessageRetractionHandle> retraction;
    if (timestamped) {
      // Retract is a producer-side time-management service.  Establish the
      // role through the official API before creating the timestamped
      // designator, and consume the Evoked callback when that callback model
      // is selected.
      try {
        senderRti->enableTimeRegulation(
            rti1516_2025::HLAinteger64Interval(1));
      } catch (rti1516_2025::Exception const& exception) {
        auto const name = exception.name();
        auto const detail = exception.what();
        FAIL_CHECK(
            "Enable Time Regulation threw "
            << std::string(name.begin(), name.end()) << ": "
            << std::string(detail.begin(), detail.end()));
      }
      if (callbackModel == HLA_EVOKED) {
        REQUIRE_FALSE(senderRti->evokeCallback(0.0));
      }
      auto factory = rti1516_2025::HLAlogicalTimeFactoryFactory::makeLogicalTimeFactory(
          L"HLAinteger64Time");
      auto* integerFactory =
          dynamic_cast<rti1516_2025::HLAinteger64TimeFactory*>(factory.get());
      REQUIRE(integerFactory != nullptr);
      auto timestamp = integerFactory->makeLogicalTime(5);
      REQUIRE(timestamp);
      auto const encodedTimestamp = timestamp->encode();
      if (encodedTimestamp.size() != 0U) {
        auto const* first =
            static_cast<std::uint8_t const*>(encodedTimestamp.data());
        expectedTimestampBytes.assign(
            first, first + encodedTimestamp.size());
      }
      retraction.emplace(senderRti->sendDirectedInteraction(
          senderInteraction,
          objectInstance,
          ParameterHandleValueMap{},
          userSuppliedTag,
          *timestamp));
      REQUIRE(retraction->isValid());
      if (retractBeforeReceive) {
        if (gatePreDeliveryRetraction) {
          // Admit the pushed event while callbacks are disabled, making this
          // a true pre-delivery Retract rather than a race with IMMEDIATE.
          static_cast<void>(receiverRti->getObjectClassHandle(objectClassName));
          REQUIRE_FALSE(receiverFederate.received);
        }
        REQUIRE_NOTHROW(senderRti->retract(*retraction));
      }
    } else {
      REQUIRE_NOTHROW(senderRti->sendDirectedInteraction(
          senderInteraction,
          objectInstance,
          ParameterHandleValueMap{},
          userSuppliedTag));
    }

    if (retractBeforeReceive) {
      REQUIRE(timestamped);
      if (callbackModel == HLA_IMMEDIATE) {
        static_cast<void>(receiverRti->getObjectClassHandle(objectClassName));
      } else {
        REQUIRE_FALSE(receiverRti->evokeCallback(0.0));
      }
      // Retract precedes the explicit receiver poll, not necessarily an
      // IMMEDIATE callback. A delivered message must produce Request
      // Retraction (1516.1-2025, 8.23); the RTI may also request retraction
      // before actual federate delivery (E.8.22).
      if (receiverFederate.received) {
        REQUIRE(callbackModel == HLA_IMMEDIATE);
        REQUIRE(receiverFederate.requestRetractionCount == 1U);
      } else {
        REQUIRE(receiverFederate.requestRetractionCount <= 1U);
      }
      if (receiverFederate.requestRetractionCount == 1U) {
        REQUIRE(receiverFederate.requestRetractionHandle == *retraction);
      }
      if (gatePreDeliveryRetraction) {
        REQUIRE_NOTHROW(receiverRti->enableCallbacks());
        REQUIRE_FALSE(receiverFederate.received);
      }
    } else if (gateCallbacks) {
      // The process event is admitted while callbacks are disabled, but the
      // official FederateAmbassador must not observe it until the switch is
      // re-enabled. HLA_IMMEDIATE drains on Enable Callbacks; HLA_EVOKED
      // retains the event for the next Evoke Callback call.
      if (callbackModel == HLA_IMMEDIATE) {
        static_cast<void>(receiverRti->getObjectClassHandle(objectClassName));
        REQUIRE_FALSE(receiverFederate.received);
        REQUIRE_NOTHROW(receiverRti->enableCallbacks());
        REQUIRE(receiverFederate.received);
      } else {
        // Evoke Callback performs exactly one process receive poll. Using
        // Evoke Multiple here would intentionally ask the server for a
        // second empty poll, which this one-event fixture does not provide.
        REQUIRE(receiverRti->evokeCallback(0.0));
        REQUIRE_FALSE(receiverFederate.received);
        REQUIRE_NOTHROW(receiverRti->enableCallbacks());
        REQUIRE_FALSE(receiverRti->evokeCallback(0.0));
      }
    } else if (callbackModel == HLA_IMMEDIATE) {
      static_cast<void>(receiverRti->getObjectClassHandle(objectClassName));
    } else {
      REQUIRE_FALSE(receiverRti->evokeCallback(0.0));
    }
    if (!retractBeforeReceive) {
      REQUIRE(receiverFederate.received);
      REQUIRE(receiverFederate.receivedInteractionClass == receiverInteraction);
      REQUIRE(receiverFederate.receivedObjectInstance == objectInstance);
      REQUIRE(receiverFederate.receivedParameterCount == 0U);
      REQUIRE(receiverFederate.receivedProducingFederate == senderHandle);
      REQUIRE(receiverFederate.receivedTag ==
              std::vector<std::uint8_t>{0x44U, 0x49U, 0x52U});
      REQUIRE(receiverFederate.receivedTransportationType.isValid());
      if (timestamped) {
        REQUIRE(receiverFederate.receivedTimestampImplementationName ==
                L"HLAinteger64Time");
        REQUIRE(receiverFederate.receivedTimestampEncoding == expectedTimestampBytes);
        REQUIRE(receiverFederate.receivedSentOrderType == rti1516_2025::RECEIVE);
        REQUIRE(receiverFederate.receivedReceivedOrderType == rti1516_2025::RECEIVE);
        REQUIRE(receiverFederate.receivedHasOptionalRetraction);
      }
    }
    if (retractAfterReceive) {
      REQUIRE(timestamped);
      REQUIRE(retraction.has_value());
      REQUIRE(receiverFederate.received);
      REQUIRE(receiverFederate.requestRetractionCount == 0U);
      REQUIRE_NOTHROW(senderRti->retract(*retraction));
      // The pushed retraction frame is sent before the producer's Retract
      // response. This lookup fences admission on the receiver stream; Evoke
      // then exposes it only in the EVOKED model.
      static_cast<void>(receiverRti->getObjectClassHandle(objectClassName));
      if (callbackModel == HLA_EVOKED) {
        static_cast<void>(receiverRti->evokeCallback(0.05));
      }
      REQUIRE(receiverFederate.requestRetractionCount == 1U);
      REQUIRE(receiverFederate.requestRetractionHandle == *retraction);
    }

    senderRti->resignFederationExecution(DELETE_OBJECTS);
    senderJoined = false;
    receiverRti->resignFederationExecution(NO_ACTION);
    receiverJoined = false;
    senderRti->disconnect();
    receiverRti->disconnect();
  } catch (...) {
    clientError = std::current_exception();
    if (senderJoined) {
      try {
        senderRti->resignFederationExecution(DELETE_OBJECTS);
      } catch (...) {
      }
    }
    if (receiverJoined) {
      try {
        receiverRti->resignFederationExecution(NO_ACTION);
      } catch (...) {
      }
    }
    try {
      senderRti->disconnect();
    } catch (...) {
    }
    try {
      receiverRti->disconnect();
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
  REQUIRE_FALSE(senderJoined);
  REQUIRE_FALSE(receiverJoined);
  };

  SECTION("HLA_EVOKED receive-order") {
    runScenario(HLA_EVOKED, false, false, false);
  }
  SECTION("HLA_IMMEDIATE receive-order") {
    runScenario(HLA_IMMEDIATE, false, false, false);
  }
  SECTION("HLA_EVOKED timestamped") {
    runScenario(HLA_EVOKED, true, false, false);
  }
  SECTION("HLA_IMMEDIATE timestamped") {
    runScenario(HLA_IMMEDIATE, true, false, false);
  }
  SECTION("HLA_EVOKED callback-disabled queue") {
    runScenario(HLA_EVOKED, false, true, false);
  }
  SECTION("HLA_IMMEDIATE callback-disabled queue") {
    runScenario(HLA_IMMEDIATE, false, true, false);
  }
  SECTION("HLA_EVOKED timestamped retraction") {
    runScenario(HLA_EVOKED, true, false, true);
  }
  SECTION("HLA_IMMEDIATE timestamped retraction") {
    runScenario(HLA_IMMEDIATE, true, false, true);
  }
  SECTION("HLA_EVOKED timestamped post-delivery Request Retraction") {
    runScenario(HLA_EVOKED, true, false, false, true);
  }
  SECTION("HLA_IMMEDIATE timestamped post-delivery Request Retraction") {
    runScenario(HLA_IMMEDIATE, true, false, false, true);
  }
}

#endif
#endif
