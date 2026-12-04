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
class TimestampedRegionalInteractionTransportationFederateAmbassador final
    : public NullFederateAmbassador {
 public:
  void confirmInteractionTransportationTypeChange(
      rti1516_2025::InteractionClassHandle const& interactionClass,
      rti1516_2025::TransportationTypeHandle const& transportationType) override {
    {
      std::scoped_lock lock(callbackMutex);
      changedInteractionClass = interactionClass;
      changedTransportationType = transportationType;
      ++changeCount;
    }
    callbackAvailable.notify_all();
  }

  void receiveInteraction(
      rti1516_2025::InteractionClassHandle const& interactionClass,
      rti1516_2025::ParameterHandleValueMap const& parameterValues,
      rti1516_2025::VariableLengthData const& userSuppliedTag,
      rti1516_2025::TransportationTypeHandle const& transportationType,
      rti1516_2025::FederateHandle const& producingFederate,
      rti1516_2025::RegionHandleSet const* optionalSentRegions,
      rti1516_2025::LogicalTime const& time,
      rti1516_2025::OrderType sentOrderType,
      rti1516_2025::OrderType receivedOrderType,
      rti1516_2025::MessageRetractionHandle const* optionalRetraction) override {
    {
      std::scoped_lock lock(callbackMutex);
      callbackOrder.push_back('I');
      receivedInteractionClass = interactionClass;
      receivedTransportationType = transportationType;
      receivedProducingFederate = producingFederate;
      receivedParameterCount = parameterValues.size();
      receivedOptionalRegions = optionalSentRegions != nullptr;
      receivedRegionCount = optionalSentRegions == nullptr
          ? 0U
          : optionalSentRegions->size();
      receivedOptionalRetraction = optionalRetraction != nullptr;
      receivedRetractionValid = optionalRetraction != nullptr &&
          optionalRetraction->isValid();
      receivedTimestampImplementation = time.implementationName();
      receivedTimestampValue = -1;
      if (auto const* integerTime =
              dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
        receivedTimestampValue = integerTime->getTime();
      }
      receivedSentOrder = sentOrderType;
      receivedOrder = receivedOrderType;
      receivedTag.clear();
      if (userSuppliedTag.size() != 0U) {
        auto const* data =
            static_cast<std::uint8_t const*>(userSuppliedTag.data());
        receivedTag.assign(data, data + userSuppliedTag.size());
      }
      ++receiveCount;
    }
    callbackAvailable.notify_all();
  }

  void timeConstrainedEnabled(rti1516_2025::LogicalTime const&) override {
    {
      std::scoped_lock lock(callbackMutex);
      ++timeConstrainedEnabledCount;
    }
    callbackAvailable.notify_all();
  }

  void timeAdvanceGrant(rti1516_2025::LogicalTime const& time) override {
    {
      std::scoped_lock lock(callbackMutex);
      callbackOrder.push_back('G');
      timeAdvanceGrantValue = -1;
      if (auto const* integerTime =
              dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
        timeAdvanceGrantValue = integerTime->getTime();
      }
      ++timeAdvanceGrantCount;
    }
    callbackAvailable.notify_all();
  }

  bool waitForChange() {
    std::unique_lock lock(callbackMutex);
    return callbackAvailable.wait_for(lock, std::chrono::seconds(2), [this] {
      return changeCount != 0U;
    });
  }

  bool waitForTimeConstrained() {
    std::unique_lock lock(callbackMutex);
    return callbackAvailable.wait_for(lock, std::chrono::seconds(2), [this] {
      return timeConstrainedEnabledCount != 0U;
    });
  }

  bool hasInteractionAndGrant() {
    std::scoped_lock lock(callbackMutex);
    return receiveCount != 0U && timeAdvanceGrantCount != 0U;
  }

  bool waitForInteractionAndGrant() {
    std::unique_lock lock(callbackMutex);
    return callbackAvailable.wait_for(lock, std::chrono::seconds(2), [this] {
      return receiveCount != 0U && timeAdvanceGrantCount != 0U;
    });
  }

  std::mutex callbackMutex;
  std::condition_variable callbackAvailable;
  std::size_t changeCount = 0U;
  rti1516_2025::InteractionClassHandle changedInteractionClass;
  rti1516_2025::TransportationTypeHandle changedTransportationType;
  std::size_t receiveCount = 0U;
  rti1516_2025::InteractionClassHandle receivedInteractionClass;
  rti1516_2025::TransportationTypeHandle receivedTransportationType;
  rti1516_2025::FederateHandle receivedProducingFederate;
  std::size_t receivedParameterCount = 0U;
  bool receivedOptionalRegions = false;
  std::size_t receivedRegionCount = 0U;
  bool receivedOptionalRetraction = false;
  bool receivedRetractionValid = false;
  std::wstring receivedTimestampImplementation;
  std::int64_t receivedTimestampValue = -1;
  rti1516_2025::OrderType receivedSentOrder = rti1516_2025::RECEIVE;
  rti1516_2025::OrderType receivedOrder = rti1516_2025::RECEIVE;
  std::vector<std::uint8_t> receivedTag;
  std::size_t timeConstrainedEnabledCount = 0U;
  std::size_t timeAdvanceGrantCount = 0U;
  std::int64_t timeAdvanceGrantValue = -1;
  std::vector<char> callbackOrder;
};

TEST_CASE(
    "RTIambassadors preserve a timestamped regional interaction transportation override through a configured process endpoint",
    "[integration][foundation][data-distribution-management][interaction-management][time-management][transportation][transport][process-boundary][public-endpoint][timestamped-regional-interaction][process-transportation-timestamped-regional-interaction-control][rti.service.get-interaction-class-handle][rti.service.get-parameter-handle][rti.service.get-dimension-handle][rti.service.get-transportation-type-handle][rti.service.publish-interaction-class][rti.service.create-region][rti.service.set-range-bounds][rti.service.commit-region-modifications][rti.service.request-interaction-transportation-type-change][rti.service.get-convey-region-designator-sets-switch][rti.service.set-convey-region-designator-sets-switch][rti.service.subscribe-interaction-class-with-regions][rti.service.send-interaction-with-regions][rti.service.enable-time-regulation][rti.service.enable-time-constrained][rti.service.time-advance-request][rti.service.evoke-callback][federate.callback.confirm-interaction-transportation-type-change][federate.callback.receive-interaction][federate.callback.time-advance-grant][2025]") {
  auto runScenario = [](CallbackModel callbackModel) {
    constexpr wchar_t const* federationName =
        L"public-process-transportation-timestamped-regional-execution";
    constexpr wchar_t const* senderName =
        L"public-process-transportation-timestamped-regional-sender";
    constexpr wchar_t const* receiverName =
        L"public-process-transportation-timestamped-regional-receiver";
    constexpr wchar_t const* federateType =
        L"public-process-transportation-timestamped-regional-type";
    constexpr wchar_t const* interactionNameWide =
        L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
    constexpr wchar_t const* parameterNameWide = L"TimelinessOk";
    constexpr wchar_t const* dimensionNameWide = L"ServerId";

    auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
    REQUIRE(listener);
    auto const port = listener->address().port;
    REQUIRE(port != 0U);

    std::atomic_uint64_t expectedInteractionClass{0U};
    std::atomic_uint64_t expectedParameter{0U};
    std::atomic_uint64_t expectedDimension{0U};
    std::atomic_uint64_t expectedTransportation{0U};
    std::atomic_uint64_t recipientCount{0U};
    std::exception_ptr serverError;
    std::shared_ptr<ProcessTransportConnection> serverSenderConnection;
    std::shared_ptr<ProcessTransportConnection> serverReceiverConnection;
    std::thread server([&] {
      try {
        EmbeddedFederationRegistry registry;
        ProcessFederationServiceOptions options;
        options.pushReceiveOrderEvents = callbackModel == HLA_IMMEDIATE;
        auto service = umbra::test::makePreparedProcessFederationService<ProcessFederationService>(
            registry, composedProcessDefinition(), options);
        auto senderConnection = listener->accept(
            nullptr,
            {"public-process-transportation-timestamped-regional-server", 0x9607U},
            [](std::wstring) {},
            [](std::wstring) { return false; });
        serverSenderConnection = senderConnection;
        ProcessTransportSession sender(senderConnection);
        auto const senderHandler = service.handlerFor(sender);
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
                    if (response.status != TransportServiceStatus::ok) {
                      throw std::runtime_error(description);
                    }
                    return response;
                  })) {
            throw std::runtime_error(description);
          }
        };

        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::create_federation_execution,
            "The timestamped regional transportation server lost Create.");
        auto const interactionClass = registry.interactionClassHandleFor(
            federationName,
            "HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed");
        auto const parameter = registry.parameterHandleFor(
            federationName,
            "HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed",
            "TimelinessOk");
        auto const dimension = registry.dimensionHandleFor(
            federationName, "ServerId");
        auto const transportation = registry.transportationTypeHandleFor(
            federationName, "HLAbestEffort");
        if (!interactionClass || !parameter || !dimension || !transportation) {
          throw std::runtime_error(
              "The timestamped regional transportation server could not resolve its FOM handles.");
        }
        expectedInteractionClass.store(*interactionClass, std::memory_order_release);
        expectedParameter.store(*parameter, std::memory_order_release);
        expectedDimension.store(*dimension, std::memory_order_release);
        expectedTransportation.store(*transportation, std::memory_order_release);
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::join_federation_execution,
            "The timestamped regional transportation server lost sender Join.");

        auto receiverConnection = listener->accept(
            nullptr,
            {"public-process-transportation-timestamped-regional-server", 0x9608U},
            [](std::wstring) {},
            [](std::wstring) { return false; });
        serverReceiverConnection = receiverConnection;
        ProcessTransportSession receiver(receiverConnection);
        auto const receiverHandler = service.handlerFor(receiver);
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::join_federation_execution,
            "The timestamped regional transportation server lost receiver Join.");

        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::get_interaction_class_handle,
            "The timestamped regional transportation server lost sender class lookup.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::get_interaction_class_handle,
            "The timestamped regional transportation server lost receiver class lookup.");
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::get_parameter_handle,
            "The timestamped regional transportation server lost sender parameter lookup.");
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::report_successful_service_invocation,
            "The timestamped regional transportation server lost sender parameter-lookup report.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::get_parameter_handle,
            "The timestamped regional transportation server lost receiver parameter lookup.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::report_successful_service_invocation,
            "The timestamped regional transportation server lost receiver parameter-lookup report.");
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::get_dimension_handle,
            "The timestamped regional transportation server lost sender dimension lookup.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::get_dimension_handle,
            "The timestamped regional transportation server lost receiver dimension lookup.");
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::get_transportation_type_handle,
            "The timestamped regional transportation server lost transportation lookup.");
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::create_region,
            "The timestamped regional transportation server lost sender region creation.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::create_region,
            "The timestamped regional transportation server lost receiver region creation.");
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::set_range_bounds,
            "The timestamped regional transportation server lost sender bounds.");
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::commit_region_modifications,
            "The timestamped regional transportation server lost sender region commit.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::set_range_bounds,
            "The timestamped regional transportation server lost receiver bounds.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::commit_region_modifications,
            "The timestamped regional transportation server lost receiver region commit.");
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::publish_interaction_class,
            "The timestamped regional transportation server lost Publish.");
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::request_interaction_transportation_type_change,
            "The timestamped regional transportation server lost transportation override.");
        if (callbackModel == HLA_EVOKED) {
          serveExpected(
              sender,
              senderHandler,
              TransportServiceOperation::receive_interaction,
              "The timestamped regional transportation server lost transportation confirmation.");
        }
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::get_convey_region_designator_sets_switch,
            "The timestamped regional transportation server lost Convey lookup.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::set_convey_region_designator_sets_switch,
            "The timestamped regional transportation server lost Convey set.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::get_convey_region_designator_sets_switch,
            "The timestamped regional transportation server lost Convey verification.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::subscribe_interaction_class_with_regions,
            "The timestamped regional transportation server lost regional Subscribe.");
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::enable_time_regulation,
            "The timestamped regional transportation server lost Enable Time Regulation.");
        umbra::test::serveExpectedSuccessfulVoidInvocationReport(
            serveExpected, sender, senderHandler);
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::enable_time_constrained,
            "The timestamped regional transportation server lost Enable Time Constrained.");
        umbra::test::serveExpectedSuccessfulVoidInvocationReport(
            serveExpected, receiver, receiverHandler);
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::time_advance_request,
            "The timestamped regional transportation server lost receiver TAR.");
        umbra::test::serveExpectedSuccessfulVoidInvocationReport(
            serveExpected, receiver, receiverHandler);
        if (callbackModel == HLA_EVOKED) {
          serveExpected(
              receiver,
              receiverHandler,
              TransportServiceOperation::receive_interaction,
              "The timestamped regional transportation server lost receiver pre-send poll.");
        }

        if (!umbra::test::servePrimaryProcessRequest(
                sender, senderHandler,
                [&](TransportServiceMessage const& request) {
                  if (request.operation !=
                      TransportServiceOperation::send_interaction_with_regions) {
                    throw std::runtime_error(
                        "The timestamped regional transportation server lost regional Send.");
                  }
                  auto response = senderHandler(request);
                  if (response.status != TransportServiceStatus::ok) {
                    throw std::runtime_error(
                        "The timestamped regional transportation server rejected regional Send.");
                  }
                  auto const result =
                      umbra::detail::decodeProcessFederationSendInteractionResult(
                          response.payload);
                  recipientCount.store(result.recipientCount, std::memory_order_release);
                  return response;
                })) {
          throw std::runtime_error(
              "The timestamped regional transportation server lost regional Send.");
        }
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::time_advance_request,
            "The timestamped regional transportation server lost sender TAR.");
        umbra::test::serveExpectedSuccessfulVoidInvocationReport(
            serveExpected, sender, senderHandler);
        // Timestamped payloads arrive as unsolicited process events before
        // their grant. Evoked callback entry may issue an empty poll while the
        // event frame is in flight, but it must not replace the TSO
        // acknowledgement or allow Unsubscribe ahead of acknowledgement.
        bool acknowledgedTso = false;
        bool unsubscribed = false;
        while (!unsubscribed) {
          if (!umbra::test::servePrimaryProcessRequest(
                  receiver, receiverHandler,
                  [&](TransportServiceMessage const& request) {
                    if (request.operation ==
                        TransportServiceOperation::receive_interaction) {
                      if (callbackModel != HLA_EVOKED) {
                        throw std::runtime_error(
                            "Immediate delivery unexpectedly issued a receiver poll.");
                      }
                    } else if (request.operation ==
                               TransportServiceOperation::acknowledge_tso_delivery) {
                      if (acknowledgedTso) {
                        throw std::runtime_error(
                            "The receiver acknowledged the TSO interaction twice.");
                      }
                      acknowledgedTso = true;
                    } else if (request.operation ==
                               TransportServiceOperation::unsubscribe_interaction_class_with_regions) {
                      if (!acknowledgedTso) {
                        throw std::runtime_error(
                            "The receiver unsubscribed before TSO acknowledgement.");
                      }
                      unsubscribed = true;
                    } else {
                      throw std::runtime_error(
                          "The timestamped regional transportation server lost receiver delivery order.");
                    }
                    auto response = receiverHandler(request);
                    if (response.status != TransportServiceStatus::ok) {
                      throw std::runtime_error(
                          "The timestamped regional transportation server rejected receiver delivery.");
                    }
                    if (request.operation ==
                            TransportServiceOperation::receive_interaction &&
                        umbra::detail::decodeProcessFederationReceiveInteractionResult(
                            response.payload).event) {
                      throw std::runtime_error(
                          "The receiver polling path duplicated the pushed TSO interaction.");
                    }
                    return response;
                  })) {
            throw std::runtime_error(
                "The timestamped regional transportation server lost receiver delivery.");
          }
        }
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::resign_federation_execution,
            "The timestamped regional transportation server lost sender Resign.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::resign_federation_execution,
            "The timestamped regional transportation server lost receiver Resign.");
        umbra::test::serveProcessSessionTermination(
            sender, senderHandler,
            "The ieee1516-2025-connection-process-tso-regional-interaction-transportation-catch2 test lost session termination.");
        umbra::test::serveProcessSessionTermination(
            receiver, receiverHandler,
            "The ieee1516-2025-connection-process-tso-regional-interaction-transportation-catch2 test lost session termination.");
        service.detach(sender);
        service.detach(receiver);
        senderConnection->close();
        receiverConnection->close();
      } catch (...) {
        serverError = std::current_exception();
        if (serverSenderConnection) {
          serverSenderConnection->close();
        }
        if (serverReceiverConnection) {
          serverReceiverConnection->close();
        }
      }
    });

    TimestampedRegionalInteractionTransportationFederateAmbassador senderFederate;
    TimestampedRegionalInteractionTransportationFederateAmbassador receiverFederate;
    auto senderRti = makeRti();
    auto receiverRti = makeRti();
    auto configurationFor = [&](wchar_t const* name) {
      return RtiConfiguration::createConfiguration()
          .withConfigurationName(name)
          .withRtiAddress(L"tcp://127.0.0.1:" + std::to_wstring(port));
    };
    std::exception_ptr clientError;
    bool senderJoined = false;
    bool receiverJoined = false;
    try {
      REQUIRE(senderRti->connect(
                  senderFederate,
                  callbackModel,
                  configurationFor(
                      L"public-process-transportation-timestamped-regional-sender-client"))
                  .addressUsed);
      REQUIRE_NOTHROW(senderRti->createFederationExecution(
          federationName, L"server-owned-fom.xml"));
      auto const senderHandle = senderRti->joinFederationExecution(
          senderName, federateType, federationName);
      REQUIRE(senderHandle.isValid());
      senderJoined = true;

      REQUIRE(receiverRti->connect(
                  receiverFederate,
                  callbackModel,
                  configurationFor(
                      L"public-process-transportation-timestamped-regional-receiver-client"))
                  .addressUsed);
      auto const receiverHandle = receiverRti->joinFederationExecution(
          receiverName, federateType, federationName);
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
      auto const senderParameter =
          senderRti->getParameterHandle(senderInteraction, parameterNameWide);
      auto const receiverParameter = receiverRti->getParameterHandle(
          receiverInteraction, parameterNameWide);
      auto const expectedParameterHandle =
          rti1516_2025::umbra_binding_detail::makeParameterHandle(
              expectedParameter.load(std::memory_order_acquire));
      REQUIRE(senderParameter == expectedParameterHandle);
      REQUIRE(receiverParameter == expectedParameterHandle);
      auto const senderDimension = senderRti->getDimensionHandle(dimensionNameWide);
      auto const receiverDimension =
          receiverRti->getDimensionHandle(dimensionNameWide);
      auto const expectedDimensionText =
          L"DimensionHandle(" +
          std::to_wstring(expectedDimension.load(std::memory_order_acquire)) +
          L")";
      REQUIRE(senderDimension.toString() == expectedDimensionText);
      REQUIRE(receiverDimension.toString() == expectedDimensionText);
      auto const transportation =
          senderRti->getTransportationTypeHandle(L"HLAbestEffort");
      auto const expectedTransportationText =
          L"TransportationTypeHandle(" +
          std::to_wstring(expectedTransportation.load(std::memory_order_acquire)) +
          L")";
      REQUIRE(transportation.toString() == expectedTransportationText);

      auto const senderRegion = senderRti->createRegion(
          rti1516_2025::DimensionHandleSet{senderDimension});
      auto const receiverRegion = receiverRti->createRegion(
          rti1516_2025::DimensionHandleSet{receiverDimension});
      REQUIRE(senderRegion.isValid());
      REQUIRE(receiverRegion.isValid());
      REQUIRE_NOTHROW(senderRti->setRangeBounds(
          senderRegion, senderDimension, rti1516_2025::RangeBounds(0UL, 5UL)));
      REQUIRE_NOTHROW(senderRti->commitRegionModifications(
          rti1516_2025::RegionHandleSet{senderRegion}));
      REQUIRE_NOTHROW(receiverRti->setRangeBounds(
          receiverRegion,
          receiverDimension,
          rti1516_2025::RangeBounds(0UL, 5UL)));
      REQUIRE_NOTHROW(receiverRti->commitRegionModifications(
          rti1516_2025::RegionHandleSet{receiverRegion}));
      REQUIRE_NOTHROW(senderRti->publishInteractionClass(senderInteraction));
      REQUIRE_NOTHROW(senderRti->requestInteractionTransportationTypeChange(
          senderInteraction, transportation));
      if (callbackModel == HLA_EVOKED) {
        static_cast<void>(senderRti->evokeCallback(1.0));
      }
      REQUIRE(senderFederate.waitForChange());
      {
        std::scoped_lock lock(senderFederate.callbackMutex);
        REQUIRE(senderFederate.changeCount == 1U);
        REQUIRE(senderFederate.changedInteractionClass == senderInteraction);
        REQUIRE(senderFederate.changedTransportationType == transportation);
      }

      REQUIRE_FALSE(receiverRti->getConveyRegionDesignatorSetsSwitch());
      REQUIRE_NOTHROW(receiverRti->setConveyRegionDesignatorSetsSwitch(true));
      REQUIRE(receiverRti->getConveyRegionDesignatorSetsSwitch());
      REQUIRE_NOTHROW(receiverRti->subscribeInteractionClassWithRegions(
          receiverInteraction,
          rti1516_2025::RegionHandleSet{receiverRegion},
          true));
      REQUIRE_NOTHROW(senderRti->enableTimeRegulation(
          rti1516_2025::HLAinteger64Interval(1)));
      if (callbackModel == HLA_EVOKED) {
        static_cast<void>(senderRti->evokeCallback(0.0));
      }
      REQUIRE_NOTHROW(receiverRti->enableTimeConstrained());
      if (callbackModel == HLA_EVOKED) {
        static_cast<void>(receiverRti->evokeCallback(1.0));
      }
      REQUIRE(receiverFederate.waitForTimeConstrained());
      {
        std::scoped_lock lock(receiverFederate.callbackMutex);
        REQUIRE(receiverFederate.timeConstrainedEnabledCount == 1U);
      }
      REQUIRE_NOTHROW(receiverRti->timeAdvanceRequest(
          rti1516_2025::HLAinteger64Time(5)));
      // In the evoked model this poll completes the receiver's constrained
      // TAR before the timestamped interaction is admitted. Immediate
      // delivery does not use Evoke as a process-poll fence.
      if (callbackModel == HLA_EVOKED) {
        static_cast<void>(receiverRti->evokeCallback(0.0));
      }

      ParameterHandleValueMap parameterValues;
      std::array<std::uint8_t, 2U> const parameterBytes{0x05U, 0x00U};
      parameterValues.emplace(
          senderParameter,
          VariableLengthData(parameterBytes.data(), parameterBytes.size()));
      std::array<std::uint8_t, 3U> const tagBytes{0x54U, 0x53U, 0x4FU};
      auto const retraction = senderRti->sendInteractionWithRegions(
          senderInteraction,
          parameterValues,
          rti1516_2025::RegionHandleSet{senderRegion},
          VariableLengthData(tagBytes.data(), tagBytes.size()),
          rti1516_2025::HLAinteger64Time(5));
      REQUIRE(retraction.isValid());
      REQUIRE(recipientCount.load(std::memory_order_acquire) == 1U);
      REQUIRE_NOTHROW(senderRti->timeAdvanceRequest(
          rti1516_2025::HLAinteger64Time(5)));
      // The timestamped event is pushed before its matching grant. In the
      // evoked model, keep invoking the official callback service within a
      // bounded deadline until both callbacks have run. In the immediate
      // model, wait for the callback thread without invoking Evoke (§10.57).
      if (callbackModel == HLA_EVOKED) {
        auto const deadline = std::chrono::steady_clock::now() +
            std::chrono::seconds(2);
        while (!receiverFederate.hasInteractionAndGrant() &&
               std::chrono::steady_clock::now() < deadline) {
          static_cast<void>(receiverRti->evokeCallback(0.2));
        }
      } else {
        REQUIRE(receiverFederate.waitForInteractionAndGrant());
      }

      {
        std::scoped_lock lock(receiverFederate.callbackMutex);
        REQUIRE(receiverFederate.receiveCount == 1U);
        REQUIRE(receiverFederate.timeAdvanceGrantCount == 1U);
        REQUIRE(receiverFederate.callbackOrder == std::vector<char>{'I', 'G'});
        REQUIRE(receiverFederate.receivedInteractionClass == receiverInteraction);
        REQUIRE(receiverFederate.receivedTransportationType == transportation);
        REQUIRE(receiverFederate.receivedProducingFederate == senderHandle);
        REQUIRE(receiverFederate.receivedParameterCount == 1U);
        REQUIRE(receiverFederate.receivedOptionalRegions);
        REQUIRE(receiverFederate.receivedRegionCount == 1U);
        REQUIRE(receiverFederate.receivedOptionalRetraction);
        REQUIRE(receiverFederate.receivedRetractionValid);
        REQUIRE(receiverFederate.receivedTimestampImplementation ==
                L"HLAinteger64Time");
        REQUIRE(receiverFederate.receivedTimestampValue == 5);
        REQUIRE(receiverFederate.receivedSentOrder == rti1516_2025::TIMESTAMP);
        REQUIRE(receiverFederate.receivedOrder == rti1516_2025::TIMESTAMP);
        REQUIRE(receiverFederate.timeAdvanceGrantValue == 5);
        REQUIRE(receiverFederate.receivedTag ==
                std::vector<std::uint8_t>{0x54U, 0x53U, 0x4FU});
      }

      REQUIRE_NOTHROW(receiverRti->unsubscribeInteractionClassWithRegions(
          receiverInteraction,
          rti1516_2025::RegionHandleSet{receiverRegion}));
      REQUIRE_NOTHROW(senderRti->resignFederationExecution(NO_ACTION));
      senderJoined = false;
      REQUIRE_NOTHROW(receiverRti->resignFederationExecution(NO_ACTION));
      receiverJoined = false;
      REQUIRE_NOTHROW(senderRti->disconnect());
      REQUIRE_NOTHROW(receiverRti->disconnect());
    } catch (...) {
      clientError = std::current_exception();
      if (senderJoined) {
        try {
          senderRti->resignFederationExecution(NO_ACTION);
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
    listener.reset();
    if (server.joinable()) {
      server.join();
    }
    if (serverError) {
      try {
        std::rethrow_exception(serverError);
      } catch (std::exception const& error) {
        FAIL_CHECK(std::string("timestamped regional transportation server: ") +
                   error.what());
      } catch (...) {
        FAIL_CHECK(
            "timestamped regional transportation server failed with an unknown exception");
      }
    }
    if (clientError) {
      std::rethrow_exception(clientError);
    }
    REQUIRE_FALSE(serverError);
    REQUIRE_FALSE(senderJoined);
    REQUIRE_FALSE(receiverJoined);
  };

  SECTION("HLA_EVOKED") {
    runScenario(HLA_EVOKED);
  }
  SECTION("HLA_IMMEDIATE") {
    runScenario(HLA_IMMEDIATE);
  }
}

#endif
#endif
