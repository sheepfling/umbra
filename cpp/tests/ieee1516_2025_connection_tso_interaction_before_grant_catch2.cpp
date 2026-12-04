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
#include "process_service_report_fixture.hpp"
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
    "RTIambassadors deliver a deferred timestamped process interaction before the grant",
    "[integration][foundation][interaction-management][time-management][time-advance][transport][process-boundary][public-endpoint][multi-federate][timestamped-process-interaction][process-tso-in-transit][galt][lits][query-galt-lits][rti.service.send-interaction][rti.service.enable-time-regulation][rti.service.enable-time-constrained][rti.service.time-advance-request][rti.service.query-galt][rti.service.query-lits][federate.callback.receive-interaction][federate.callback.time-advance-grant]") {
  class RecordingFederateAmbassador final : public NullFederateAmbassador {
   public:
    void receiveInteraction(
        rti1516_2025::InteractionClassHandle const& interactionClass,
        rti1516_2025::ParameterHandleValueMap const& parameterValues,
        rti1516_2025::VariableLengthData const& userSuppliedTag,
        rti1516_2025::TransportationTypeHandle const& transportationType,
        rti1516_2025::FederateHandle const& producingFederate,
        rti1516_2025::RegionHandleSet const* optionalSentRegions,
        rti1516_2025::LogicalTime const& time,
        rti1516_2025::OrderType sentOrder,
        rti1516_2025::OrderType receivedOrder,
        rti1516_2025::MessageRetractionHandle const* optionalRetraction) override {
      ++receivedInteractionCount;
      callbackOrder.push_back('I');
      receivedInteractionClass = interactionClass;
      receivedTransportationType = transportationType;
      receivedProducingFederate = producingFederate;
      receivedParameterCount = parameterValues.size();
      hasOptionalSentRegions = optionalSentRegions != nullptr;
      hasOptionalRetraction = optionalRetraction != nullptr;
      sentOrderType = sentOrder;
      receivedOrderType = receivedOrder;
      receivedTimestampImplementation = time.implementationName();
      if (auto const* integerTime =
              dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
        receivedTimestampValue = integerTime->getTime();
      }
      receivedTag.clear();
      if (userSuppliedTag.size() != 0U) {
        auto const* data = static_cast<std::uint8_t const*>(userSuppliedTag.data());
        receivedTag.assign(data, data + userSuppliedTag.size());
      }
      if (optionalRetraction != nullptr) {
        retractionIsValid = optionalRetraction->isValid();
      }
    }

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
      callbackOrder.push_back('G');
      timeAdvanceGrantImplementation = time.implementationName();
      if (auto const* integerTime =
              dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
        timeAdvanceGrantValue = integerTime->getTime();
      }
    }

    std::size_t receivedInteractionCount = 0U;
    rti1516_2025::InteractionClassHandle receivedInteractionClass;
    rti1516_2025::TransportationTypeHandle receivedTransportationType;
    rti1516_2025::FederateHandle receivedProducingFederate;
    std::size_t receivedParameterCount = 0U;
    bool hasOptionalSentRegions = false;
    bool hasOptionalRetraction = false;
    bool retractionIsValid = false;
    rti1516_2025::OrderType sentOrderType = rti1516_2025::RECEIVE;
    rti1516_2025::OrderType receivedOrderType = rti1516_2025::RECEIVE;
    std::wstring receivedTimestampImplementation;
    std::int64_t receivedTimestampValue = -1;
    std::vector<std::uint8_t> receivedTag;
    std::size_t timeRegulationEnabledCount = 0U;
    std::wstring timeRegulationEnabledImplementation;
    std::size_t timeConstrainedEnabledCount = 0U;
    std::wstring timeConstrainedEnabledImplementation;
    std::size_t timeAdvanceGrantCount = 0U;
    std::wstring timeAdvanceGrantImplementation;
    std::int64_t timeAdvanceGrantValue = -1;
    std::vector<char> callbackOrder;
  };

  constexpr wchar_t const* federationName =
      L"process-timestamped-interaction-scheduler-execution";
  constexpr wchar_t const* senderName =
      L"process-timestamped-interaction-scheduler-sender";
  constexpr wchar_t const* receiverName =
      L"process-timestamped-interaction-scheduler-receiver";
  constexpr char const* interactionName =
      "HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
  constexpr wchar_t const* interactionNameWide =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
  constexpr char const* parameterName = "TimelinessOk";
  constexpr wchar_t const* parameterNameWide = L"TimelinessOk";

  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  std::atomic_uint64_t expectedInteractionClass{0U};
  std::atomic_uint64_t expectedParameter{0U};
  std::atomic_uint64_t sendRecipientCount{0U};
  std::atomic_uint64_t sendMessageId{0U};
  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      auto service = umbra::test::makePreparedProcessFederationService<
          ProcessFederationService>(
          registry, composedProcessDefinition(), ProcessFederationServiceOptions{});
      auto senderConnection = listener->accept(
          nullptr,
          {"process-timestamped-interaction-scheduler-server", 0x9220U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession sender(senderConnection);
      auto senderHandler = service.handlerFor(sender);
      auto serveExpected = [&](ProcessTransportSession& session,
                               auto const& handler,
                               TransportServiceOperation operation,
                               char const* description) {
        umbra::test::serveExpectedPrimaryProcessRequest(
            session,
            handler,
            operation,
            description,
            [&](TransportServiceMessage const& response) {
              if (operation == TransportServiceOperation::send_interaction) {
                auto const result =
                    umbra::detail::decodeProcessFederationSendInteractionResult(
                        response.payload);
                sendRecipientCount.store(
                    result.recipientCount, std::memory_order_release);
                sendMessageId.store(result.messageId, std::memory_order_release);
              }
            });
      };

      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::create_federation_execution,
          "The process timestamped-interaction scheduler server lost Create.");
      auto const interactionClass = registry.interactionClassHandleFor(
          federationName, interactionName);
      auto const parameter = registry.parameterHandleFor(
          federationName, interactionName, parameterName);
      if (!interactionClass || !parameter) {
        throw std::runtime_error(
            "The process timestamped-interaction scheduler server could not resolve its FOM handles.");
      }
      expectedInteractionClass.store(*interactionClass, std::memory_order_release);
      expectedParameter.store(*parameter, std::memory_order_release);
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::join_federation_execution,
          "The process timestamped-interaction scheduler server lost sender Join.");

      auto receiverConnection = listener->accept(
          nullptr,
          {"process-timestamped-interaction-scheduler-server", 0x9221U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession receiver(receiverConnection);
      auto receiverHandler = service.handlerFor(receiver);
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::join_federation_execution,
          "The process timestamped-interaction scheduler server lost receiver Join.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::get_interaction_class_handle,
          "The process timestamped-interaction scheduler server lost sender lookup.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::get_interaction_class_handle,
          "The process timestamped-interaction scheduler server lost receiver lookup.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::get_parameter_handle,
          "The process timestamped-interaction scheduler server lost parameter lookup.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::publish_interaction_class,
          "The process timestamped-interaction scheduler server lost Publish.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::subscribe_interaction_class,
          "The process timestamped-interaction scheduler server lost Subscribe.");
      umbra::test::serveExpectedProcessSuccessfulVoidService(
          serveExpected, sender, senderHandler,
          TransportServiceOperation::enable_time_regulation,
          "The process timestamped-interaction scheduler server lost Enable Time Regulation.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::enable_time_constrained,
          "The process timestamped-interaction scheduler server lost Enable Time Constrained.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::time_advance_request,
          "The process timestamped-interaction scheduler server lost receiver TAR.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::receive_interaction,
          "The process timestamped-interaction scheduler server lost receiver Evoke poll.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::send_interaction,
          "The process timestamped-interaction scheduler server lost Send Interaction.");
      umbra::test::serveExpectedProcessSuccessfulVoidService(
          serveExpected, sender, senderHandler,
          TransportServiceOperation::time_advance_request,
          "The process timestamped-interaction scheduler server lost sender TAR.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::query_time_bounds,
          "The process timestamped-interaction scheduler server lost in-transit Query GALT.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::query_time_bounds,
          "The process timestamped-interaction scheduler server lost in-transit Query LITS.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::acknowledge_tso_delivery,
          "The process timestamped-interaction scheduler server lost the receiver TSO acknowledgement.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::resign_federation_execution,
          "The process timestamped-interaction scheduler server lost sender Resign.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::resign_federation_execution,
          "The process timestamped-interaction scheduler server lost receiver Resign.");
      umbra::test::serveProcessSessionTermination(
          sender, senderHandler,
          "The process timestamped-interaction scheduler lost sender session termination.");
      umbra::test::serveProcessSessionTermination(
          receiver, receiverHandler,
          "The process timestamped-interaction scheduler lost receiver session termination.");
      service.detach(sender);
      service.detach(receiver);
      senderConnection->close();
      receiverConnection->close();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  RecordingFederateAmbassador senderFederate;
  RecordingFederateAmbassador receiverFederate;
  auto senderRti = makeRti();
  auto receiverRti = makeRti();
  auto senderConfiguration = RtiConfiguration::createConfiguration()
                                 .withConfigurationName(
                                     L"process-timestamped-interaction-scheduler-sender-client")
                                 .withRtiAddress(
                                     L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto receiverConfiguration = RtiConfiguration::createConfiguration()
                                   .withConfigurationName(
                                       L"process-timestamped-interaction-scheduler-receiver-client")
                                   .withRtiAddress(
                                       L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool senderJoined = false;
  bool receiverJoined = false;
  try {
    REQUIRE(senderRti->connect(
                senderFederate, HLA_EVOKED, senderConfiguration)
                .addressUsed);
    REQUIRE_NOTHROW(senderRti->createFederationExecution(
        federationName, L"server-owned-fom.xml"));
    auto const senderHandle = senderRti->joinFederationExecution(
        senderName,
        L"process-timestamped-interaction-scheduler-type",
        federationName);
    REQUIRE(senderHandle.isValid());
    senderJoined = true;

    REQUIRE(receiverRti->connect(
                receiverFederate, HLA_EVOKED, receiverConfiguration)
                .addressUsed);
    auto const receiverHandle = receiverRti->joinFederationExecution(
        receiverName,
        L"process-timestamped-interaction-scheduler-type",
        federationName);
    REQUIRE(receiverHandle.isValid());
    receiverJoined = true;

    auto const senderInteraction =
        senderRti->getInteractionClassHandle(interactionNameWide);
    auto const receiverInteraction =
        receiverRti->getInteractionClassHandle(interactionNameWide);
    auto const expectedClass =
        rti1516_2025::umbra_binding_detail::makeInteractionClassHandle(
            expectedInteractionClass.load(std::memory_order_acquire));
    REQUIRE(senderInteraction == expectedClass);
    REQUIRE(receiverInteraction == expectedClass);
    auto const parameter = senderRti->getParameterHandle(
        senderInteraction, parameterNameWide);
    REQUIRE(parameter ==
            rti1516_2025::umbra_binding_detail::makeParameterHandle(
                expectedParameter.load(std::memory_order_acquire)));
    REQUIRE_NOTHROW(senderRti->publishInteractionClass(senderInteraction));
    REQUIRE_NOTHROW(receiverRti->subscribeInteractionClass(receiverInteraction, true));

    REQUIRE_NOTHROW(senderRti->enableTimeRegulation(
        rti1516_2025::HLAinteger64Interval(1)));
    REQUIRE(senderFederate.timeRegulationEnabledCount == 0U);
    REQUIRE_FALSE(senderRti->evokeCallback(0.0));
    REQUIRE(senderFederate.timeRegulationEnabledCount == 1U);

    REQUIRE_NOTHROW(receiverRti->enableTimeConstrained());
    REQUIRE(receiverFederate.timeConstrainedEnabledCount == 0U);
    static_cast<void>(receiverRti->evokeCallback(0.0));
    REQUIRE(receiverFederate.timeConstrainedEnabledCount == 1U);

    auto factory = rti1516_2025::HLAlogicalTimeFactoryFactory::makeLogicalTimeFactory(
        L"HLAinteger64Time");
    auto* integerFactory =
        dynamic_cast<rti1516_2025::HLAinteger64TimeFactory*>(factory.get());
    REQUIRE(integerFactory != nullptr);
    auto timestamp = integerFactory->makeLogicalTime(5);
    REQUIRE(timestamp);

    std::array<std::uint8_t, 2U> encodedParameter{0x01U, 0x00U};
    ParameterHandleValueMap parameterValues;
    parameterValues.emplace(
        parameter,
        VariableLengthData(encodedParameter.data(), encodedParameter.size()));
    std::array<std::uint8_t, 3U> encodedTag{0x54U, 0x53U, 0x4FU};
    VariableLengthData userSuppliedTag(encodedTag.data(), encodedTag.size());
    REQUIRE_NOTHROW(receiverRti->timeAdvanceRequest(
        rti1516_2025::HLAinteger64Time(5)));
    REQUIRE(receiverFederate.timeAdvanceGrantCount == 0U);
    static_cast<void>(receiverRti->evokeCallback(0.0));
    REQUIRE(receiverFederate.timeAdvanceGrantCount == 0U);

    auto const retraction = senderRti->sendInteraction(
        senderInteraction, parameterValues, userSuppliedTag, *timestamp);
    REQUIRE(retraction.isValid());
    REQUIRE(sendMessageId.load(std::memory_order_acquire) != 0U);

    REQUIRE_NOTHROW(senderRti->timeAdvanceRequest(
        rti1516_2025::HLAinteger64Time(5)));
    REQUIRE(senderFederate.timeAdvanceGrantCount == 0U);
    REQUIRE_FALSE(senderRti->evokeCallback(0.0));
    REQUIRE(senderFederate.timeAdvanceGrantCount == 1U);
    REQUIRE(senderFederate.timeAdvanceGrantValue == 5);

    // The process event has crossed transport but has not crossed the
    // receiver callback boundary yet. Query the public federation bounds at
    // that exact point: both bounds include the timestamp-5 in-transit
    // payload (the TSO boundary is earlier than the regulator's next value).
    REQUIRE(receiverFederate.receivedInteractionCount == 0U);
    rti1516_2025::HLAinteger64Time inTransitGaltValue(99);
    REQUIRE(receiverRti->queryGALT(inTransitGaltValue));
    REQUIRE(inTransitGaltValue.getTime() == 5);
    rti1516_2025::HLAinteger64Time inTransitLitsValue(101);
    REQUIRE(receiverRti->queryLITS(inTransitLitsValue));
    REQUIRE(inTransitLitsValue.getTime() == 5);
    REQUIRE(receiverFederate.timeAdvanceGrantCount == 0U);
    static_cast<void>(receiverRti->evokeCallback(0.0));
    REQUIRE(receiverFederate.receivedInteractionCount == 1U);
    REQUIRE(receiverFederate.timeAdvanceGrantCount == 0U);
    REQUIRE(receiverFederate.callbackOrder == std::vector<char>{'I'});
    static_cast<void>(receiverRti->evokeCallback(0.0));
    REQUIRE(receiverFederate.timeAdvanceGrantCount == 1U);
    REQUIRE(receiverFederate.callbackOrder == std::vector<char>{'I', 'G'});
    REQUIRE(receiverFederate.receivedInteractionClass == expectedClass);
    REQUIRE(receiverFederate.receivedProducingFederate == senderHandle);
    REQUIRE(receiverFederate.receivedParameterCount == 1U);
    REQUIRE(receiverFederate.receivedTag ==
            std::vector<std::uint8_t>{0x54U, 0x53U, 0x4FU});
    REQUIRE_FALSE(receiverFederate.hasOptionalSentRegions);
    REQUIRE(receiverFederate.hasOptionalRetraction);
    REQUIRE(receiverFederate.retractionIsValid);
    REQUIRE(receiverFederate.receivedTimestampImplementation ==
            L"HLAinteger64Time");
    REQUIRE(receiverFederate.receivedTimestampValue == 5);
    REQUIRE(receiverFederate.sentOrderType == rti1516_2025::TIMESTAMP);
    REQUIRE(receiverFederate.receivedOrderType == rti1516_2025::TIMESTAMP);
    REQUIRE(receiverFederate.timeAdvanceGrantImplementation ==
            L"HLAinteger64Time");
    REQUIRE(receiverFederate.timeAdvanceGrantValue == 5);

    REQUIRE_NOTHROW(senderRti->resignFederationExecution(
        rti1516_2025::UNCONDITIONALLY_DIVEST_ATTRIBUTES));
    senderJoined = false;
    REQUIRE_NOTHROW(receiverRti->resignFederationExecution(NO_ACTION));
    receiverJoined = false;
    senderRti->disconnect();
    receiverRti->disconnect();
  } catch (...) {
    clientError = std::current_exception();
    if (receiverJoined) {
      try {
        receiverRti->resignFederationExecution(NO_ACTION);
      } catch (...) {
      }
    }
    if (senderJoined) {
      try {
        senderRti->resignFederationExecution(NO_ACTION);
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
  REQUIRE(sendRecipientCount.load(std::memory_order_acquire) == 1U);
  REQUIRE(sendMessageId.load(std::memory_order_acquire) != 0U);
  REQUIRE_FALSE(senderJoined);
  REQUIRE_FALSE(receiverJoined);
}

TEST_CASE(
    "RTIambassadors deliver an eligible timestamped process interaction in HLA_IMMEDIATE without a later service poll",
    "[integration][foundation][interaction-management][time-management][time-advance]"
    "[transport][process-boundary][public-endpoint][multi-federate]"
    "[timestamped-process-interaction][process-tso-immediate-callback-no-service-poll]"
    "[rti.service.send-interaction][rti.service.enable-time-regulation]"
    "[rti.service.enable-time-constrained][rti.service.time-advance-request]"
    "[federate.callback.receive-interaction][federate.callback.time-advance-grant]"
    "[2025]") {
  class ImmediateInteractionAmbassador final : public NullFederateAmbassador {
   public:
    void timeConstrainedEnabled(
        rti1516_2025::LogicalTime const&) override {
      std::scoped_lock lock(mutex);
      ++timeConstrainedEnabledCount;
      callbacksAvailable.notify_all();
    }

    void receiveInteraction(
        rti1516_2025::InteractionClassHandle const& interactionClass,
        rti1516_2025::ParameterHandleValueMap const& parameterValues,
        rti1516_2025::VariableLengthData const& userSuppliedTag,
        rti1516_2025::TransportationTypeHandle const&,
        rti1516_2025::FederateHandle const& producingFederate,
        rti1516_2025::RegionHandleSet const*,
        rti1516_2025::LogicalTime const& time,
        rti1516_2025::OrderType sentOrder,
        rti1516_2025::OrderType receivedOrder,
        rti1516_2025::MessageRetractionHandle const* optionalRetraction) override {
      std::scoped_lock lock(mutex);
      ++receivedInteractionCount;
      callbackOrder.push_back('I');
      receivedInteractionClass = interactionClass;
      receivedProducingFederate = producingFederate;
      receivedParameterCount = parameterValues.size();
      receivedParameterHandle = parameterValues.empty()
          ? rti1516_2025::ParameterHandle{}
          : parameterValues.begin()->first;
      receivedParameterValue.clear();
      if (!parameterValues.empty() && parameterValues.begin()->second.size() != 0U) {
        auto const* data = static_cast<std::uint8_t const*>(
            parameterValues.begin()->second.data());
        receivedParameterValue.assign(
            data, data + parameterValues.begin()->second.size());
      }
      receivedTag.clear();
      if (userSuppliedTag.size() != 0U) {
        auto const* data = static_cast<std::uint8_t const*>(userSuppliedTag.data());
        receivedTag.assign(data, data + userSuppliedTag.size());
      }
      if (auto const* integerTime =
              dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
        receivedTimestampValue = integerTime->getTime();
      }
      sentOrderType = sentOrder;
      receivedOrderType = receivedOrder;
      hasOptionalRetraction = optionalRetraction != nullptr;
      retractionIsValid = optionalRetraction != nullptr &&
          optionalRetraction->isValid();
      callbacksAvailable.notify_all();
    }

    void timeAdvanceGrant(rti1516_2025::LogicalTime const& time) override {
      std::scoped_lock lock(mutex);
      ++timeAdvanceGrantCount;
      callbackOrder.push_back('G');
      if (auto const* integerTime =
              dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
        timeAdvanceGrantValue = integerTime->getTime();
      }
      callbacksAvailable.notify_all();
    }

    bool waitForInteractionAndGrant(std::chrono::milliseconds timeout) {
      std::unique_lock lock(mutex);
      return callbacksAvailable.wait_for(lock, timeout, [this] {
        return receivedInteractionCount == 1U && timeAdvanceGrantCount == 1U;
      });
    }

    bool waitForTimeConstrainedEnabled(std::chrono::milliseconds timeout) {
      std::unique_lock lock(mutex);
      return callbacksAvailable.wait_for(
          lock, timeout, [this] { return timeConstrainedEnabledCount == 1U; });
    }

    std::mutex mutex;
    std::condition_variable callbacksAvailable;
    std::size_t timeConstrainedEnabledCount = 0U;
    std::size_t receivedInteractionCount = 0U;
    std::size_t receivedParameterCount = 0U;
    std::size_t timeAdvanceGrantCount = 0U;
    rti1516_2025::InteractionClassHandle receivedInteractionClass;
    rti1516_2025::FederateHandle receivedProducingFederate;
    rti1516_2025::ParameterHandle receivedParameterHandle;
    std::vector<std::uint8_t> receivedParameterValue;
    std::vector<std::uint8_t> receivedTag;
    std::int64_t receivedTimestampValue = -1;
    std::int64_t timeAdvanceGrantValue = -1;
    rti1516_2025::OrderType sentOrderType = rti1516_2025::RECEIVE;
    rti1516_2025::OrderType receivedOrderType = rti1516_2025::RECEIVE;
    bool hasOptionalRetraction = false;
    bool retractionIsValid = false;
    std::vector<char> callbackOrder;
  };

  constexpr wchar_t const* federationName =
      L"process-immediate-tso-callback-execution";
  constexpr wchar_t const* senderName = L"process-immediate-tso-sender";
  constexpr wchar_t const* receiverName = L"process-immediate-tso-receiver";
  constexpr char const* interactionName =
      "HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
  constexpr wchar_t const* interactionNameWide =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
  constexpr char const* parameterName = "TimelinessOk";
  constexpr wchar_t const* parameterNameWide = L"TimelinessOk";

  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  std::atomic_uint64_t expectedInteractionClass{0U};
  std::atomic_uint64_t expectedParameter{0U};
  std::exception_ptr serverError;
  std::string serverErrorMessage;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      auto service = umbra::test::makePreparedProcessFederationService<
          ProcessFederationService>(
          registry, composedProcessDefinition(), ProcessFederationServiceOptions{});
      auto senderConnection = listener->accept(
          nullptr,
          {"process-immediate-tso-server", 0x9240U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession sender(senderConnection);
      auto senderHandler = service.handlerFor(sender);
      auto serveExpected = [&](ProcessTransportSession& session,
                               auto const& handler,
                               TransportServiceOperation operation,
                               char const* description) {
        umbra::test::serveExpectedPrimaryProcessRequest(
            session, handler, operation, description);
      };

      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::create_federation_execution,
          "The immediate TSO server lost Create.");
      auto const interactionClass = registry.interactionClassHandleFor(
          federationName, interactionName);
      auto const parameter = registry.parameterHandleFor(
          federationName, interactionName, parameterName);
      if (!interactionClass || !parameter) {
        throw std::runtime_error(
            "The immediate TSO server could not resolve its FOM handles.");
      }
      expectedInteractionClass.store(*interactionClass, std::memory_order_release);
      expectedParameter.store(*parameter, std::memory_order_release);
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::join_federation_execution,
          "The immediate TSO server lost sender Join.");

      auto receiverConnection = listener->accept(
          nullptr,
          {"process-immediate-tso-server", 0x9241U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession receiver(receiverConnection);
      auto receiverHandler = service.handlerFor(receiver);
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::join_federation_execution,
          "The immediate TSO server lost receiver Join.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::get_interaction_class_handle,
          "The immediate TSO server lost sender class lookup.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::get_interaction_class_handle,
          "The immediate TSO server lost receiver class lookup.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::get_parameter_handle,
          "The immediate TSO server lost parameter lookup.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::publish_interaction_class,
          "The immediate TSO server lost Publish.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::subscribe_interaction_class,
          "The immediate TSO server lost Subscribe.");
      umbra::test::serveExpectedProcessSuccessfulVoidService(
          serveExpected, sender, senderHandler,
          TransportServiceOperation::enable_time_regulation,
          "The immediate TSO server lost Enable Time Regulation.");
      umbra::test::serveExpectedProcessSuccessfulVoidService(
          serveExpected, receiver, receiverHandler,
          TransportServiceOperation::enable_time_constrained,
          "The immediate TSO server lost Enable Time Constrained.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::time_advance_request,
          "The immediate TSO server lost receiver TAR.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::report_successful_void_service_invocation,
          "The immediate TSO server lost the receiver TAR success report.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::send_interaction,
          "The immediate TSO server lost Send Interaction.");
      umbra::test::serveExpectedProcessSuccessfulVoidService(
          serveExpected, sender, senderHandler,
          TransportServiceOperation::time_advance_request,
          "The immediate TSO server lost sender TAR.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::acknowledge_tso_delivery,
          "The immediate TSO server lost the callback delivery acknowledgement.");
      serveExpected(
          sender,
          senderHandler,
          TransportServiceOperation::resign_federation_execution,
          "The immediate TSO server lost sender Resign.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::resign_federation_execution,
          "The immediate TSO server lost receiver Resign.");
      umbra::test::serveProcessSessionTermination(
          sender, senderHandler,
          "The immediate TSO server lost sender session termination.");
      umbra::test::serveProcessSessionTermination(
          receiver, receiverHandler,
          "The immediate TSO server lost receiver session termination.");
      service.detach(sender);
      service.detach(receiver);
      senderConnection->close();
      receiverConnection->close();
    } catch (std::exception const& error) {
      serverError = std::current_exception();
      serverErrorMessage = error.what();
    } catch (...) {
      serverError = std::current_exception();
      serverErrorMessage = "non-standard process-server exception";
    }
  });

  ImmediateInteractionAmbassador senderFederate;
  ImmediateInteractionAmbassador receiverFederate;
  auto senderRti = makeRti();
  auto receiverRti = makeRti();
  auto senderConfiguration = RtiConfiguration::createConfiguration()
                                 .withConfigurationName(
                                     L"process-immediate-tso-sender-client")
                                 .withRtiAddress(
                                     L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto receiverConfiguration = RtiConfiguration::createConfiguration()
                                   .withConfigurationName(
                                       L"process-immediate-tso-receiver-client")
                                   .withRtiAddress(
                                       L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool senderJoined = false;
  bool receiverJoined = false;
  try {
    auto const senderConnectionResult = [&] {
      try {
        return senderRti->connect(
            senderFederate, HLA_IMMEDIATE, senderConfiguration);
      } catch (rti1516_2025::Exception const& error) {
        auto const name = error.name();
        auto const message = error.what();
        throw std::runtime_error(
            "Sender Connect(HLA_IMMEDIATE) failed with " +
            std::string(name.begin(), name.end()) + ": " +
            std::string(message.begin(), message.end()));
      } catch (std::exception const& error) {
        throw std::runtime_error(
            std::string("Sender Connect(HLA_IMMEDIATE) failed: ") + error.what());
      } catch (...) {
        throw std::runtime_error(
            "Sender Connect(HLA_IMMEDIATE) threw a non-standard exception.");
      }
    }();
    REQUIRE(senderConnectionResult.addressUsed);
    REQUIRE_NOTHROW(senderRti->createFederationExecution(
        federationName, L"server-owned-fom.xml"));
    auto const senderHandle = senderRti->joinFederationExecution(
        senderName, L"process-immediate-tso-type", federationName);
    REQUIRE(senderHandle.isValid());
    senderJoined = true;

    REQUIRE(receiverRti->connect(
                receiverFederate, HLA_IMMEDIATE, receiverConfiguration)
                .addressUsed);
    auto const receiverHandle = receiverRti->joinFederationExecution(
        receiverName, L"process-immediate-tso-type", federationName);
    REQUIRE(receiverHandle.isValid());
    receiverJoined = true;

    auto const senderInteraction =
        senderRti->getInteractionClassHandle(interactionNameWide);
    auto const receiverInteraction =
        receiverRti->getInteractionClassHandle(interactionNameWide);
    auto const expectedClass =
        rti1516_2025::umbra_binding_detail::makeInteractionClassHandle(
            expectedInteractionClass.load(std::memory_order_acquire));
    REQUIRE(senderInteraction == expectedClass);
    REQUIRE(receiverInteraction == expectedClass);
    auto const parameter = senderRti->getParameterHandle(
        senderInteraction, parameterNameWide);
    REQUIRE(parameter ==
            rti1516_2025::umbra_binding_detail::makeParameterHandle(
                expectedParameter.load(std::memory_order_acquire)));
    REQUIRE_NOTHROW(senderRti->publishInteractionClass(senderInteraction));
    REQUIRE_NOTHROW(receiverRti->subscribeInteractionClass(receiverInteraction, true));

    REQUIRE_NOTHROW(senderRti->enableTimeRegulation(
        rti1516_2025::HLAinteger64Interval(1)));
    REQUIRE_NOTHROW(receiverRti->enableTimeConstrained());
    REQUIRE(receiverFederate.waitForTimeConstrainedEnabled(
        std::chrono::seconds(5)));
    try {
      receiverRti->timeAdvanceRequest(rti1516_2025::HLAinteger64Time(5));
    } catch (rti1516_2025::Exception const& error) {
      auto const name = error.name();
      auto const message = error.what();
      throw std::runtime_error(
          "Receiver TAR failed with " + std::string(name.begin(), name.end()) +
          ": " + std::string(message.begin(), message.end()));
    }
    {
      std::scoped_lock lock(receiverFederate.mutex);
      REQUIRE(receiverFederate.timeAdvanceGrantCount == 0U);
    }

    std::array<std::uint8_t, 2U> encodedParameter{0x01U, 0x00U};
    ParameterHandleValueMap parameterValues;
    parameterValues.emplace(
        parameter,
        VariableLengthData(encodedParameter.data(), encodedParameter.size()));
    std::array<std::uint8_t, 3U> encodedTag{0x54U, 0x53U, 0x4FU};
    VariableLengthData userSuppliedTag(encodedTag.data(), encodedTag.size());
    auto const retraction = senderRti->sendInteraction(
        senderInteraction,
        parameterValues,
        userSuppliedTag,
        rti1516_2025::HLAinteger64Time(5));
    REQUIRE(retraction.isValid());
    REQUIRE_NOTHROW(senderRti->timeAdvanceRequest(
        rti1516_2025::HLAinteger64Time(5)));

    // The receiver has made no public RTI call since its pending TAR. Waiting
    // here is test synchronization only; HLA_IMMEDIATE must deliver callbacks
    // as soon as they become available without a later Evoke/service poll.
    REQUIRE(receiverFederate.waitForInteractionAndGrant(
        std::chrono::seconds(5)));
    {
      std::scoped_lock lock(receiverFederate.mutex);
      REQUIRE(receiverFederate.receivedInteractionCount == 1U);
      REQUIRE(receiverFederate.timeAdvanceGrantCount == 1U);
      REQUIRE(receiverFederate.callbackOrder == std::vector<char>{'I', 'G'});
      REQUIRE(receiverFederate.receivedInteractionClass == expectedClass);
      REQUIRE(receiverFederate.receivedProducingFederate == senderHandle);
      REQUIRE(receiverFederate.receivedParameterCount == 1U);
      REQUIRE(receiverFederate.receivedParameterHandle == parameter);
      REQUIRE(receiverFederate.receivedParameterValue ==
              std::vector<std::uint8_t>{0x01U, 0x00U});
      REQUIRE(receiverFederate.receivedTag ==
              std::vector<std::uint8_t>{0x54U, 0x53U, 0x4FU});
      REQUIRE(receiverFederate.receivedTimestampValue == 5);
      REQUIRE(receiverFederate.sentOrderType == rti1516_2025::TIMESTAMP);
      REQUIRE(receiverFederate.receivedOrderType == rti1516_2025::TIMESTAMP);
      REQUIRE(receiverFederate.hasOptionalRetraction);
      REQUIRE(receiverFederate.retractionIsValid);
      REQUIRE(receiverFederate.timeAdvanceGrantValue == 5);
    }

    REQUIRE_NOTHROW(senderRti->resignFederationExecution(
        rti1516_2025::UNCONDITIONALLY_DIVEST_ATTRIBUTES));
    senderJoined = false;
    REQUIRE_NOTHROW(receiverRti->resignFederationExecution(NO_ACTION));
    receiverJoined = false;
    senderRti->disconnect();
    receiverRti->disconnect();
  } catch (...) {
    clientError = std::current_exception();
    if (receiverJoined) {
      try {
        receiverRti->resignFederationExecution(NO_ACTION);
      } catch (...) {
      }
    }
    if (senderJoined) {
      try {
        senderRti->resignFederationExecution(NO_ACTION);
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
    listener->close();
  }
  if (server.joinable()) {
    server.join();
  }
  listener.reset();
  if (clientError) {
    try {
      std::rethrow_exception(clientError);
    } catch (std::exception const& error) {
      if (!serverErrorMessage.empty()) {
        throw std::runtime_error(
            std::string(error.what()) + "; process server: " + serverErrorMessage);
      }
    } catch (...) {
      if (!serverErrorMessage.empty()) {
        throw std::runtime_error(
            "Client test failed with a non-standard exception; process server: " +
            serverErrorMessage);
      }
    }
    std::rethrow_exception(clientError);
  }
  REQUIRE_FALSE(serverError);
  REQUIRE_FALSE(senderJoined);
  REQUIRE_FALSE(receiverJoined);
}

#endif
#endif
