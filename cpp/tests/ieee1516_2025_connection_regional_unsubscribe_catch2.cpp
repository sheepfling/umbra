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
    "RTIambassador removes a regional subscription through a configured process endpoint",
    "[integration][foundation][data-distribution-management][object-management][callbacks][transport][process-boundary][process-regional-unsubscribe][2025][public-endpoint][rti.service.subscribe-object-class-attributes-with-regions][rti.service.unsubscribe-object-class-attributes-with-regions][rti.service.register-object-instance-with-regions][rti.service.associate-regions-for-updates][rti.service.unassociate-regions-for-updates][rti.service.update-attribute-values][rti.service.set-attribute-scope-advisory-switch][rti.service.get-attribute-scope-advisory-switch][federate.callback.discover-object-instance][federate.callback.reflect-attribute-values][federate.callback.attributes-in-scope][federate.callback.attributes-out-of-scope]") {
  auto runScenario = [](CallbackModel callbackModel) {
  class RecordingRegionalFederateAmbassador final : public NullFederateAmbassador {
   public:
    struct State {
      bool discovered = false;
      rti1516_2025::ObjectInstanceHandle discoveredObjectInstance;
      rti1516_2025::ObjectClassHandle discoveredObjectClass;
      std::wstring discoveredObjectInstanceName;
      rti1516_2025::FederateHandle discoveredProducingFederate;
      bool reflected = false;
      rti1516_2025::ObjectInstanceHandle reflectedObjectInstance;
      std::size_t reflectedAttributeCount = 0U;
      rti1516_2025::TransportationTypeHandle reflectedTransportationType;
      rti1516_2025::FederateHandle reflectedProducingFederate;
      bool reflectedHasOptionalSentRegions = false;
      std::size_t reflectedTagSize = 0U;
      bool outOfScope = false;
      std::size_t outOfScopeCount = 0U;
      rti1516_2025::ObjectInstanceHandle outOfScopeObjectInstance;
      std::size_t outOfScopeAttributeCount = 0U;
      bool inScope = false;
      std::size_t inScopeCount = 0U;
      rti1516_2025::ObjectInstanceHandle inScopeObjectInstance;
      std::size_t inScopeAttributeCount = 0U;
    };

    void discoverObjectInstance(
        rti1516_2025::ObjectInstanceHandle const& objectInstance,
        rti1516_2025::ObjectClassHandle const& objectClass,
        std::wstring const& objectInstanceName,
        rti1516_2025::FederateHandle const& producingFederate) override {
      {
        std::scoped_lock lock(callbackMutex);
        state.discovered = true;
        state.discoveredObjectInstance = objectInstance;
        state.discoveredObjectClass = objectClass;
        state.discoveredObjectInstanceName = objectInstanceName;
        state.discoveredProducingFederate = producingFederate;
      }
      callbackAvailable.notify_all();
    }

    void reflectAttributeValues(
        rti1516_2025::ObjectInstanceHandle const& objectInstance,
        rti1516_2025::AttributeHandleValueMap const& attributeValues,
        rti1516_2025::VariableLengthData const& userSuppliedTag,
        rti1516_2025::TransportationTypeHandle const& transportationType,
        rti1516_2025::FederateHandle const& producingFederate,
        rti1516_2025::RegionHandleSet const* optionalSentRegions) override {
      {
        std::scoped_lock lock(callbackMutex);
        state.reflected = true;
        state.reflectedObjectInstance = objectInstance;
        state.reflectedAttributeCount = attributeValues.size();
        state.reflectedTransportationType = transportationType;
        state.reflectedProducingFederate = producingFederate;
        state.reflectedHasOptionalSentRegions = optionalSentRegions != nullptr;
        state.reflectedTagSize = userSuppliedTag.size();
      }
      callbackAvailable.notify_all();
    }

    void attributesOutOfScope(
        rti1516_2025::ObjectInstanceHandle const& objectInstance,
        rti1516_2025::AttributeHandleSet const& attributes) override {
      {
        std::scoped_lock lock(callbackMutex);
        state.outOfScope = true;
        ++state.outOfScopeCount;
        state.outOfScopeObjectInstance = objectInstance;
        state.outOfScopeAttributeCount = attributes.size();
      }
      callbackAvailable.notify_all();
    }

    void attributesInScope(
        rti1516_2025::ObjectInstanceHandle const& objectInstance,
        rti1516_2025::AttributeHandleSet const& attributes) override {
      {
        std::scoped_lock lock(callbackMutex);
        state.inScope = true;
        ++state.inScopeCount;
        state.inScopeObjectInstance = objectInstance;
        state.inScopeAttributeCount = attributes.size();
      }
      callbackAvailable.notify_all();
    }

    [[nodiscard]] State snapshot() const {
      std::scoped_lock lock(callbackMutex);
      return state;
    }

    void waitFor(
        std::function<bool(State const&)> predicate,
        std::chrono::milliseconds maximumWait) {
      std::unique_lock lock(callbackMutex);
      callbackAvailable.wait_for(lock, maximumWait, [&] {
        return predicate(state);
      });
    }

   private:
    mutable std::mutex callbackMutex;
    std::condition_variable callbackAvailable;
    State state;
  } receiverFederate;

  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  constexpr wchar_t const* federationName =
      L"public-process-regional-unsubscribe-execution";
  constexpr char const* objectClassName = "HLAobjectRoot.Food.Drink.Soda";
  constexpr wchar_t const* objectClassNameWide =
      L"HLAobjectRoot.Food.Drink.Soda";
  constexpr char const* attributeName = "Flavor";
  constexpr wchar_t const* attributeNameWide = L"Flavor";
  constexpr char const* dimensionName = "SodaFlavor";
  constexpr wchar_t const* dimensionNameWide = L"SodaFlavor";
  std::atomic_uint64_t expectedObjectClass{0U};
  std::atomic_uint64_t expectedAttribute{0U};
  std::atomic_uint64_t expectedDimension{0U};
  std::atomic_uint64_t expectedObjectInstance{0U};
  std::atomic_uint64_t expectedSenderFederate{0U};
  std::atomic_uint64_t recipientCount{std::numeric_limits<std::uint32_t>::max()};
  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      auto definition = composedProcessDefinition();
      ProcessFederationServiceOptions serviceOptions{
          callbackModel == HLA_IMMEDIATE};
      umbra::test::configureProcessFomPreparation(serviceOptions, definition);
      ProcessFederationService service(
          registry, std::move(definition), std::move(serviceOptions));
      auto senderConnection = listener->accept(
          nullptr,
          {"public-process-regional-unsubscribe-server", 0x9E01U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession sender(senderConnection);
      auto senderHandler = service.handlerFor(sender);
      auto receiverConnection = std::shared_ptr<ProcessTransportConnection>{};
      auto serveExpected = [&](ProcessTransportSession& session,
                               auto const& handler,
                               TransportServiceOperation operation,
                               char const* description) {
        // The immediate callback scheduler may interleave an idle receive
        // poll with a public request. An empty poll is not that request; keep
        // serving until the exact primary operation arrives, with a bound.
        for (unsigned emptyPollCount = 0U; emptyPollCount < 32U;
             ++emptyPollCount) {
          bool servedEmptyPoll = false;
          if (!umbra::test::servePrimaryProcessRequestWithSuccessfulInvocationReports(
                  session, handler,
                  [&](TransportServiceMessage const& request) {
                    if (callbackModel == HLA_IMMEDIATE &&
                        request.operation ==
                            TransportServiceOperation::receive_interaction) {
                      auto response = handler(request);
                      if (response.status != TransportServiceStatus::ok ||
                          response.payload !=
                              umbra::detail::encodeProcessFederationReceiveInteractionResult(
                                  umbra::detail::ProcessFederationReceiveInteractionResult{})) {
                        throw std::runtime_error(
                            "The regional-unsubscribe server received a nonempty idle callback poll.");
                      }
                      servedEmptyPoll = true;
                      return response;
                    }
                    if (request.operation != operation) {
                      throw std::runtime_error(
                          std::string(description) + " expected operation " +
                          std::to_string(static_cast<unsigned>(operation)) +
                          " but received " +
                          std::to_string(static_cast<unsigned>(request.operation)));
                    }
                    return handler(request);
                  })) {
            throw std::runtime_error(description);
          }
          if (!servedEmptyPoll) {
            return;
          }
        }
        throw std::runtime_error(
            std::string(description) + " saw too many idle callback polls.");
      };

      auto senderRecordingHandler = [&](TransportServiceMessage const& request) {
        auto response = senderHandler(request);
        if (request.operation == TransportServiceOperation::join_federation_execution &&
            response.status == TransportServiceStatus::ok) {
          auto const join = umbra::detail::decodeProcessFederationJoinResult(
              response.payload);
          expectedSenderFederate.store(join.federateId, std::memory_order_release);
        }
        if (request.operation == TransportServiceOperation::register_object_instance_with_regions &&
            response.status == TransportServiceStatus::ok) {
          auto const registration =
              umbra::detail::decodeProcessFederationRegisterObjectInstanceResult(
                  response.payload);
          expectedObjectInstance.store(
              registration.objectInstanceHandle, std::memory_order_release);
        }
        if (request.operation == TransportServiceOperation::update_attribute_values &&
            response.status == TransportServiceStatus::ok) {
          recipientCount.store(
              umbra::detail::decodeProcessFederationUpdateAttributeValuesResult(
                  response.payload)
                  .recipientCount,
              std::memory_order_release);
        }
        return response;
      };

      serveExpected(
          sender,
          senderRecordingHandler,
          TransportServiceOperation::create_federation_execution,
          "The public regional-unsubscribe server lost Create.");
      auto const objectClass = registry.objectClassHandleFor(
          federationName, objectClassName);
      auto const attribute = registry.attributeHandleFor(
          federationName, objectClassName, attributeName);
      auto const dimension = registry.dimensionHandleFor(
          federationName, dimensionName);
      if (!objectClass || !attribute || !dimension) {
        throw std::runtime_error(
            "The public regional-unsubscribe server could not resolve its FOM handles.");
      }
      expectedObjectClass.store(*objectClass, std::memory_order_release);
      expectedAttribute.store(*attribute, std::memory_order_release);
      expectedDimension.store(*dimension, std::memory_order_release);
      serveExpected(
          sender,
          senderRecordingHandler,
          TransportServiceOperation::join_federation_execution,
          "The public regional-unsubscribe server lost sender Join.");

      receiverConnection = listener->accept(
          nullptr,
          {"public-process-regional-unsubscribe-server", 0x9E02U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession receiver(receiverConnection);
      auto receiverHandler = service.handlerFor(receiver);
      auto serveReceiverEvent = [&](char const* description) {
        if (callbackModel == HLA_EVOKED) {
          serveExpected(
              receiver,
              receiverHandler,
              TransportServiceOperation::receive_interaction,
              description);
        }
      };
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::join_federation_execution,
          "The public regional-unsubscribe server lost receiver Join.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::set_attribute_scope_advisory_switch,
          "The public regional-unsubscribe server lost scope-switch Set.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::get_attribute_scope_advisory_switch,
          "The public regional-unsubscribe server lost scope-switch Get.");

      for (auto const operation : {
               TransportServiceOperation::get_object_class_handle,
               TransportServiceOperation::get_attribute_handle,
               TransportServiceOperation::get_dimension_handle,
               TransportServiceOperation::create_region,
               TransportServiceOperation::set_range_bounds,
               TransportServiceOperation::commit_region_modifications,
               TransportServiceOperation::create_region,
               TransportServiceOperation::set_range_bounds,
               TransportServiceOperation::commit_region_modifications,
           }) {
        serveExpected(
            sender,
            senderRecordingHandler,
            operation,
            "The public regional-unsubscribe server lost sender DDM setup.");
      }
      for (auto const operation : {
               TransportServiceOperation::get_object_class_handle,
               TransportServiceOperation::get_attribute_handle,
               TransportServiceOperation::get_dimension_handle,
               TransportServiceOperation::create_region,
               TransportServiceOperation::set_range_bounds,
               TransportServiceOperation::commit_region_modifications,
               TransportServiceOperation::subscribe_object_class_attributes_with_regions,
           }) {
        serveExpected(
            receiver,
            receiverHandler,
            operation,
            "The public regional-unsubscribe server lost receiver DDM setup.");
      }
      serveExpected(
          sender,
          senderRecordingHandler,
          TransportServiceOperation::publish_object_class_attributes,
          "The public regional-unsubscribe server lost Publish.");
      serveExpected(
          sender,
          senderRecordingHandler,
          TransportServiceOperation::register_object_instance_with_regions,
          "The public regional-unsubscribe server lost regional Register.");
      serveReceiverEvent(
          "The public regional-unsubscribe server lost discovery Receive.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::unsubscribe_object_class_attributes_with_regions,
          "The public regional-unsubscribe server lost regional Unsubscribe.");
      serveReceiverEvent(
          "The public regional-unsubscribe server lost scope Receive.");
      serveExpected(
          sender,
          senderRecordingHandler,
          TransportServiceOperation::update_attribute_values,
          "The public regional-unsubscribe server lost regional Update.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::subscribe_object_class_attributes_with_regions,
          "The public regional-unsubscribe server lost regional re-subscribe.");
      serveReceiverEvent(
          "The public regional-unsubscribe server lost in-scope Receive.");
      serveExpected(
          sender,
          senderRecordingHandler,
          TransportServiceOperation::update_attribute_values,
          "The public regional-unsubscribe server lost re-enabled regional Update.");
      if (callbackModel == HLA_IMMEDIATE) {
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::claim_deferred_attribute_update,
            "The public regional-unsubscribe server lost the regional Update claim.");
      } else {
        serveReceiverEvent(
            "The public regional-unsubscribe server lost reflected Update Receive.");
      }
      serveExpected(
          sender,
          senderRecordingHandler,
          TransportServiceOperation::associate_regions_for_updates,
          "The public regional-unsubscribe server lost disjoint-region Associate.");
      serveExpected(
          sender,
          senderRecordingHandler,
          TransportServiceOperation::unassociate_regions_for_updates,
          "The public regional-unsubscribe server lost source-region Unassociate.");
      serveReceiverEvent(
          "The public regional-unsubscribe server lost association out-of-scope Receive.");
      serveExpected(
          sender,
          senderRecordingHandler,
          TransportServiceOperation::associate_regions_for_updates,
          "The public regional-unsubscribe server lost source-region Associate.");
      serveReceiverEvent(
          "The public regional-unsubscribe server lost association in-scope Receive.");
      serveExpected(
          sender,
          senderRecordingHandler,
          TransportServiceOperation::resign_federation_execution,
          "The public regional-unsubscribe server lost sender Resign.");
      serveExpected(
          receiver,
          receiverHandler,
          TransportServiceOperation::resign_federation_execution,
          "The public regional-unsubscribe server lost receiver Resign.");
      umbra::test::serveProcessSessionTermination(
          sender,
          senderRecordingHandler,
          "The public regional-unsubscribe server lost sender termination.");
      umbra::test::serveProcessSessionTermination(
          receiver,
          receiverHandler,
          "The public regional-unsubscribe server lost receiver termination.");
      service.detach(sender);
      service.detach(receiver);
      senderConnection->close();
      receiverConnection->close();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  TestFederateAmbassador senderFederate;
  auto senderRti = makeRti();
  auto receiverRti = makeRti();
  auto configuration = RtiConfiguration::createConfiguration()
                           .withConfigurationName(
                               L"public-process-regional-unsubscribe-client")
                           .withRtiAddress(
                               L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto awaitReceiverCallback = [&](
      std::function<bool(RecordingRegionalFederateAmbassador::State const&)>
          predicate) {
    if (callbackModel == HLA_IMMEDIATE) {
      receiverFederate.waitFor(std::move(predicate), std::chrono::seconds(2));
    } else {
      static_cast<void>(receiverRti->evokeCallback(2.0));
    }
  };
  auto probeNoOwnUnsubscribeScopeCallback = [&] {
    if (callbackModel == HLA_IMMEDIATE) {
      receiverFederate.waitFor(
          [](auto const& state) { return state.outOfScope; },
          std::chrono::milliseconds(100));
    } else {
      static_cast<void>(receiverRti->evokeCallback(0.1));
    }
  };
  std::exception_ptr clientError;
  bool senderJoined = false;
  bool receiverJoined = false;
  try {
    REQUIRE(senderRti->connect(senderFederate, callbackModel, configuration).addressUsed);
    senderRti->createFederationExecution(federationName, L"server-owned-fom.xml");
    senderRti->joinFederationExecution(
        L"public-process-regional-unsubscribe-sender",
        L"public-process-regional-unsubscribe-type",
        federationName);
    senderJoined = true;

    REQUIRE(receiverRti->connect(receiverFederate, callbackModel, configuration).addressUsed);
    receiverRti->joinFederationExecution(
        L"public-process-regional-unsubscribe-receiver",
        L"public-process-regional-unsubscribe-type",
        federationName);
    receiverJoined = true;
    REQUIRE_NOTHROW(receiverRti->setAttributeScopeAdvisorySwitch(true));
    REQUIRE(receiverRti->getAttributeScopeAdvisorySwitch());

    auto const senderObjectClass = senderRti->getObjectClassHandle(objectClassNameWide);
    auto const senderAttribute = senderRti->getAttributeHandle(
        senderObjectClass, attributeNameWide);
    auto const senderDimension = senderRti->getDimensionHandle(dimensionNameWide);
    REQUIRE(senderObjectClass.toString() ==
            L"ObjectClassHandle(" +
                std::to_wstring(expectedObjectClass.load(std::memory_order_acquire)) +
                L")");
    REQUIRE(senderAttribute == rti1516_2025::umbra_binding_detail::makeAttributeHandle(
                                  expectedAttribute.load(std::memory_order_acquire)));
    REQUIRE(senderDimension.toString() ==
            L"DimensionHandle(" +
                std::to_wstring(expectedDimension.load(std::memory_order_acquire)) +
                L")");
    auto const senderRegion = senderRti->createRegion(
        rti1516_2025::DimensionHandleSet{senderDimension});
    REQUIRE(senderRegion.isValid());
    REQUIRE_NOTHROW(senderRti->setRangeBounds(
        senderRegion, senderDimension, rti1516_2025::RangeBounds(0UL, 1UL)));
    REQUIRE_NOTHROW(senderRti->commitRegionModifications(
        rti1516_2025::RegionHandleSet{senderRegion}));

    auto const senderDisjointRegion = senderRti->createRegion(
        rti1516_2025::DimensionHandleSet{senderDimension});
    REQUIRE(senderDisjointRegion.isValid());
    REQUIRE_NOTHROW(senderRti->setRangeBounds(
        senderDisjointRegion,
        senderDimension,
        rti1516_2025::RangeBounds(2UL, 3UL)));
    REQUIRE_NOTHROW(senderRti->commitRegionModifications(
        rti1516_2025::RegionHandleSet{senderDisjointRegion}));

    auto const receiverObjectClass = receiverRti->getObjectClassHandle(objectClassNameWide);
    auto const receiverAttribute = receiverRti->getAttributeHandle(
        receiverObjectClass, attributeNameWide);
    auto const receiverDimension = receiverRti->getDimensionHandle(dimensionNameWide);
    auto const receiverRegion = receiverRti->createRegion(
        rti1516_2025::DimensionHandleSet{receiverDimension});
    REQUIRE(receiverRegion.isValid());
    REQUIRE_NOTHROW(receiverRti->setRangeBounds(
        receiverRegion, receiverDimension, rti1516_2025::RangeBounds(0UL, 1UL)));
    REQUIRE_NOTHROW(receiverRti->commitRegionModifications(
        rti1516_2025::RegionHandleSet{receiverRegion}));
    rti1516_2025::AttributeHandleSet const receiverAttributes{receiverAttribute};
    rti1516_2025::AttributeHandleSetRegionHandleSetPairVector const receiverPairs{{
        receiverAttributes,
        rti1516_2025::RegionHandleSet{receiverRegion},
    }};
    REQUIRE_NOTHROW(receiverRti->subscribeObjectClassAttributesWithRegions(
        receiverObjectClass,
        receiverPairs));

    rti1516_2025::AttributeHandleSet const senderAttributes{senderAttribute};
    REQUIRE_NOTHROW(senderRti->publishObjectClassAttributes(
        senderObjectClass, senderAttributes));
    auto const objectInstance = senderRti->registerObjectInstanceWithRegions(
        senderObjectClass,
        rti1516_2025::AttributeHandleSetRegionHandleSetPairVector{{
            senderAttributes,
            rti1516_2025::RegionHandleSet{senderRegion},
        }});
    REQUIRE(objectInstance.isValid());
    awaitReceiverCallback([](auto const& state) { return state.discovered; });
    auto receiverState = receiverFederate.snapshot();
    REQUIRE(receiverState.discovered);
    REQUIRE(receiverState.discoveredObjectInstance == objectInstance);

    REQUIRE_NOTHROW(receiverRti->unsubscribeObjectClassAttributesWithRegions(
        receiverObjectClass,
        receiverPairs));
    probeNoOwnUnsubscribeScopeCallback();
    // Clause 10.1.3 suppresses the advisory for a scope loss caused by this
    // federate's own unsubscribe. Owner-side region changes below still cover
    // the Attributes Out Of Scope callback path.
    receiverState = receiverFederate.snapshot();
    REQUIRE_FALSE(receiverState.outOfScope);
    REQUIRE(receiverState.outOfScopeCount == 0U);

    std::array<std::uint8_t, 3U> encodedValue{0x55U, 0x4EU, 0x53U};
    std::array<std::uint8_t, 3U> encodedTag{0x55U, 0x4EU, 0x53U};
    rti1516_2025::AttributeHandleValueMap attributeValues;
    attributeValues.emplace(
        senderAttribute,
        rti1516_2025::VariableLengthData(encodedValue.data(), encodedValue.size()));
    rti1516_2025::VariableLengthData userSuppliedTag(
        encodedTag.data(), encodedTag.size());
    REQUIRE_NOTHROW(senderRti->updateAttributeValues(
        objectInstance, attributeValues, userSuppliedTag));
    receiverState = receiverFederate.snapshot();
    REQUIRE_FALSE(receiverState.reflected);
    REQUIRE(recipientCount.load(std::memory_order_acquire) == 0U);
    REQUIRE(expectedObjectInstance.load(std::memory_order_acquire) != 0U);
    REQUIRE(expectedSenderFederate.load(std::memory_order_acquire) != 0U);

    REQUIRE_FALSE(receiverState.inScope);
    REQUIRE_NOTHROW(receiverRti->subscribeObjectClassAttributesWithRegions(
        receiverObjectClass,
        receiverPairs));
    awaitReceiverCallback([](auto const& state) {
      return state.inScopeCount == 1U;
    });
    receiverState = receiverFederate.snapshot();
    REQUIRE(receiverState.inScope);
    REQUIRE(receiverState.inScopeCount == 1U);
    REQUIRE(receiverState.inScopeObjectInstance == objectInstance);
    REQUIRE(receiverState.inScopeAttributeCount == 1U);

    std::array<std::uint8_t, 3U> reenabledValue{0x52U, 0x45U, 0x45U};
    rti1516_2025::AttributeHandleValueMap reenabledValues;
    reenabledValues.emplace(
        senderAttribute,
        rti1516_2025::VariableLengthData(
            reenabledValue.data(), reenabledValue.size()));
    REQUIRE_NOTHROW(senderRti->updateAttributeValues(
        objectInstance, reenabledValues, userSuppliedTag));
    INFO("Re-enabled regional update recipient count: "
         << recipientCount.load(std::memory_order_acquire));
    awaitReceiverCallback([](auto const& state) { return state.reflected; });
    receiverState = receiverFederate.snapshot();
    REQUIRE(receiverState.reflected);
    REQUIRE(receiverState.reflectedObjectInstance == objectInstance);
    REQUIRE(receiverState.reflectedAttributeCount == 1U);
    REQUIRE(recipientCount.load(std::memory_order_acquire) == 1U);

    REQUIRE_NOTHROW(senderRti->associateRegionsForUpdates(
        objectInstance,
        rti1516_2025::AttributeHandleSetRegionHandleSetPairVector{{
            rti1516_2025::AttributeHandleSet{senderAttribute},
            rti1516_2025::RegionHandleSet{senderDisjointRegion},
        }}));

    REQUIRE_NOTHROW(senderRti->unassociateRegionsForUpdates(
        objectInstance,
        rti1516_2025::AttributeHandleSetRegionHandleSetPairVector{{
            rti1516_2025::AttributeHandleSet{senderAttribute},
            rti1516_2025::RegionHandleSet{senderRegion},
        }}));
    awaitReceiverCallback([](auto const& state) {
      return state.outOfScopeCount == 1U;
    });
    receiverState = receiverFederate.snapshot();
    REQUIRE(receiverState.outOfScopeCount == 1U);
    REQUIRE(receiverState.outOfScopeObjectInstance == objectInstance);
    REQUIRE(receiverState.outOfScopeAttributeCount == 1U);

    REQUIRE_NOTHROW(senderRti->associateRegionsForUpdates(
        objectInstance,
        rti1516_2025::AttributeHandleSetRegionHandleSetPairVector{{
            rti1516_2025::AttributeHandleSet{senderAttribute},
            rti1516_2025::RegionHandleSet{senderRegion},
        }}));
    awaitReceiverCallback([](auto const& state) {
      return state.inScopeCount == 2U;
    });
    receiverState = receiverFederate.snapshot();
    REQUIRE(receiverState.inScopeCount == 2U);
    REQUIRE(receiverState.inScopeObjectInstance == objectInstance);
    REQUIRE(receiverState.inScopeAttributeCount == 1U);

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

  SECTION("HLA_EVOKED") {
    runScenario(HLA_EVOKED);
  }
  SECTION("HLA_IMMEDIATE") {
    runScenario(HLA_IMMEDIATE);
  }
}

#endif
#endif
