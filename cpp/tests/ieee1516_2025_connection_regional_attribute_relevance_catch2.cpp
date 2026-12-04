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
    "RTIambassador preserves an explicit regional Attribute Relevance Advisory update-rate designator across configured process endpoint transitions",
    "[integration][foundation][data-distribution-management][object-management][callbacks][transport][process-boundary][public-endpoint][regional-attribute-relevance][regional-update-rate-designator][2025][rti.service.get-attribute-relevance-advisory-switch][rti.service.set-attribute-relevance-advisory-switch][rti.service.create-region][rti.service.commit-region-modifications][rti.service.subscribe-object-class-attributes-with-regions][rti.service.register-object-instance-with-regions][rti.service.associate-regions-for-updates][rti.service.unassociate-regions-for-updates][federate.callback.discover-object-instance][federate.callback.turn-updates-on-for-object-instance][federate.callback.turn-updates-off-for-object-instance]") {
  auto runScenario = [](CallbackModel callbackModel) {
    class RecordingOwnerAmbassador final : public NullFederateAmbassador {
     public:
      void turnUpdatesOnForObjectInstance(
          rti1516_2025::ObjectInstanceHandle const& objectInstance,
          rti1516_2025::AttributeHandleSet const& attributes) override {
        {
          std::scoped_lock lock(callbackMutex);
          ++turnedOnCount;
          turnedOnObjectInstance = objectInstance;
          turnedOnAttributes = attributes;
          turnedOnUpdateRateDesignator.reset();
        }
        callbackAvailable.notify_all();
      }

      void turnUpdatesOnForObjectInstance(
          rti1516_2025::ObjectInstanceHandle const& objectInstance,
          rti1516_2025::AttributeHandleSet const& attributes,
          std::wstring const& updateRateDesignator) override {
        {
          std::scoped_lock lock(callbackMutex);
          ++turnedOnCount;
          turnedOnObjectInstance = objectInstance;
          turnedOnAttributes = attributes;
          turnedOnUpdateRateDesignator = updateRateDesignator;
        }
        callbackAvailable.notify_all();
      }

      void turnUpdatesOffForObjectInstance(
          rti1516_2025::ObjectInstanceHandle const& objectInstance,
          rti1516_2025::AttributeHandleSet const& attributes) override {
        {
          std::scoped_lock lock(callbackMutex);
          ++turnedOffCount;
          turnedOffObjectInstance = objectInstance;
          turnedOffAttributes = attributes;
        }
        callbackAvailable.notify_all();
      }

      void clear() {
        std::scoped_lock lock(callbackMutex);
        turnedOnCount = 0U;
        turnedOnObjectInstance = {};
        turnedOnAttributes.clear();
        turnedOnUpdateRateDesignator.reset();
        turnedOffCount = 0U;
        turnedOffObjectInstance = {};
        turnedOffAttributes.clear();
      }

      bool hasTurnedOn(std::size_t count) {
        std::scoped_lock lock(callbackMutex);
        return turnedOnCount >= count;
      }

      bool hasTurnedOff(std::size_t count) {
        std::scoped_lock lock(callbackMutex);
        return turnedOffCount >= count;
      }

      bool waitForTurnedOn(std::size_t count) {
        std::unique_lock lock(callbackMutex);
        return callbackAvailable.wait_for(lock, std::chrono::seconds(2), [&] {
          return turnedOnCount >= count;
        });
      }

      bool waitForTurnedOff(std::size_t count) {
        std::unique_lock lock(callbackMutex);
        return callbackAvailable.wait_for(lock, std::chrono::seconds(2), [&] {
          return turnedOffCount >= count;
        });
      }

      std::mutex callbackMutex;
      std::condition_variable callbackAvailable;
      std::size_t turnedOnCount = 0U;
      rti1516_2025::ObjectInstanceHandle turnedOnObjectInstance;
      rti1516_2025::AttributeHandleSet turnedOnAttributes;
      std::optional<std::wstring> turnedOnUpdateRateDesignator;
      std::size_t turnedOffCount = 0U;
      rti1516_2025::ObjectInstanceHandle turnedOffObjectInstance;
      rti1516_2025::AttributeHandleSet turnedOffAttributes;
    } ownerFederate;

    class RecordingReceiverAmbassador final : public NullFederateAmbassador {
     public:
      void discoverObjectInstance(
          rti1516_2025::ObjectInstanceHandle const& objectInstance,
          rti1516_2025::ObjectClassHandle const& objectClass,
          std::wstring const& objectInstanceName,
          rti1516_2025::FederateHandle const& producingFederate) override {
        {
          std::scoped_lock lock(callbackMutex);
          discoveredObjectInstance = objectInstance;
          discoveredObjectClass = objectClass;
          discoveredObjectInstanceName = objectInstanceName;
          discoveredProducingFederate = producingFederate;
          discovered = true;
        }
        callbackAvailable.notify_all();
      }

      bool waitForDiscovery() {
        std::unique_lock lock(callbackMutex);
        return callbackAvailable.wait_for(lock, std::chrono::seconds(2), [&] {
          return discovered;
        });
      }

      std::mutex callbackMutex;
      std::condition_variable callbackAvailable;
      bool discovered = false;
      rti1516_2025::ObjectInstanceHandle discoveredObjectInstance;
      rti1516_2025::ObjectClassHandle discoveredObjectClass;
      std::wstring discoveredObjectInstanceName;
      rti1516_2025::FederateHandle discoveredProducingFederate;
    } receiverFederate;

    auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
    REQUIRE(listener);
    auto const port = listener->address().port;
    REQUIRE(port != 0U);

    constexpr wchar_t const* federationName =
        L"public-process-regional-attribute-relevance-rate-designator-execution";
    constexpr wchar_t const* objectClassName =
        L"HLAobjectRoot.Food.Drink.Soda";
    constexpr wchar_t const* attributeName = L"Flavor";
    constexpr wchar_t const* dimensionName = L"SodaFlavor";
    std::exception_ptr serverError;
    std::thread server([&] {
      try {
        EmbeddedFederationRegistry registry;
        auto federationDefinition = composedProcessDefinition();
        ProcessFederationServiceOptions serviceOptions{true};
        umbra::test::configureProcessFomPreparation(
            serviceOptions, federationDefinition);
        ProcessFederationService service(
            registry,
            std::move(federationDefinition),
            std::move(serviceOptions));
        auto ownerConnection = listener->accept(
            nullptr,
            {"public-process-regional-attribute-relevance-rate-designator-owner", 0xAA01U},
            [](std::wstring) {},
            [](std::wstring) { return false; });
        ProcessTransportSession owner(ownerConnection);
        auto ownerHandler = service.handlerFor(owner);
        bool allowOwnerCallbackPolls = false;
        auto serveExpected = [&](ProcessTransportSession& session,
                                 auto const& handler,
                                 TransportServiceOperation operation,
                                 char const* description) {
          for (;;) {
            bool matched = false;
            if (!umbra::test::servePrimaryProcessRequest(
                    session, handler,
                    [&](TransportServiceMessage const& request) {
                      matched = request.operation == operation;
                      bool const ownerCallbackPoll = allowOwnerCallbackPolls &&
                          &session == &owner &&
                          request.operation ==
                              TransportServiceOperation::receive_interaction;
                      if (!matched && !ownerCallbackPoll) {
                        throw std::runtime_error(description);
                      }
                      auto response = handler(request);
                      if (response.status != TransportServiceStatus::ok) {
                        throw std::runtime_error(description);
                      }
                      if (ownerCallbackPoll &&
                          umbra::detail::decodeProcessFederationReceiveInteractionResult(
                              response.payload).attributeRelevanceAdvisoryEvent) {
                        throw std::runtime_error(
                            "Owner polling duplicated a pushed relevance advisory.");
                      }
                      return response;
                    })) {
              throw std::runtime_error(std::string(description) +
                                       " connection closed before request");
            }
            if (matched) {
              return;
            }
          }
        };

        serveExpected(
            owner,
            ownerHandler,
            TransportServiceOperation::create_federation_execution,
            "The regional rate-designator server lost Create.");
        serveExpected(
            owner,
            ownerHandler,
            TransportServiceOperation::join_federation_execution,
            "The regional rate-designator server lost owner Join.");
        auto receiverConnection = listener->accept(
            nullptr,
            {"public-process-regional-attribute-relevance-rate-designator-receiver", 0xAA02U},
            [](std::wstring) {},
            [](std::wstring) { return false; });
        ProcessTransportSession receiver(receiverConnection);
        auto receiverHandler = service.handlerFor(receiver);
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::join_federation_execution,
            "The regional rate-designator server lost receiver Join.");
        serveExpected(
            owner,
            ownerHandler,
            TransportServiceOperation::set_attribute_relevance_advisory_switch,
            "The regional rate-designator server lost advisory-switch Set.");
        serveExpected(
            owner,
            ownerHandler,
            TransportServiceOperation::get_attribute_relevance_advisory_switch,
            "The regional rate-designator server lost advisory-switch Get.");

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
              owner,
              ownerHandler,
              operation,
              "The regional rate-designator server lost owner DDM setup.");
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
              "The regional rate-designator server lost receiver DDM setup.");
        }
        serveExpected(
            owner,
            ownerHandler,
            TransportServiceOperation::publish_object_class_attributes,
            "The regional rate-designator server lost Publish.");
        serveExpected(
            owner,
            ownerHandler,
            TransportServiceOperation::register_object_instance_with_regions,
            "The regional rate-designator server lost regional Register.");
        allowOwnerCallbackPolls = true;
        // The receiver's pushed discovery frame precedes the next response
        // on that same connection. This lookup is a wire-order fence for the
        // test, not a requirement that discovery itself be polled.
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::get_object_class_handle,
            "The regional rate-designator server lost post-register receiver lookup.");
        serveExpected(
            owner,
            ownerHandler,
            TransportServiceOperation::associate_regions_for_updates,
            "The regional rate-designator server lost disjoint Associate.");
        serveExpected(
            owner,
            ownerHandler,
            TransportServiceOperation::unassociate_regions_for_updates,
            "The regional rate-designator server lost source Unassociate.");
        serveExpected(
            owner,
            ownerHandler,
            TransportServiceOperation::associate_regions_for_updates,
            "The regional rate-designator server lost source Associate.");
        serveExpected(
            owner,
            ownerHandler,
            TransportServiceOperation::resign_federation_execution,
            "The regional rate-designator server lost owner Resign.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::resign_federation_execution,
            "The regional rate-designator server lost receiver Resign.");
        umbra::test::serveProcessSessionTermination(
            owner,
            ownerHandler,
            "The regional rate-designator server lost owner session termination.");
        umbra::test::serveProcessSessionTermination(
            receiver,
            receiverHandler,
            "The regional rate-designator server lost receiver session termination.");
        service.detach(owner);
        service.detach(receiver);
        ownerConnection->close();
        receiverConnection->close();
      } catch (...) {
        serverError = std::current_exception();
      }
    });

    auto ownerRti = makeRti();
    auto receiverRti = makeRti();
    auto awaitOwnerAdvisory = [&](bool turnOn) {
      if (callbackModel == HLA_EVOKED) {
        auto const deadline = std::chrono::steady_clock::now() +
            std::chrono::seconds(2);
        while (!(turnOn ? ownerFederate.hasTurnedOn(1U)
                        : ownerFederate.hasTurnedOff(1U)) &&
               std::chrono::steady_clock::now() < deadline) {
          static_cast<void>(ownerRti->evokeCallback(0.2));
        }
      }
      REQUIRE((turnOn ? ownerFederate.waitForTurnedOn(1U)
                      : ownerFederate.waitForTurnedOff(1U)));
    };
    auto configuration = RtiConfiguration::createConfiguration()
                             .withConfigurationName(
                                 L"public-process-regional-attribute-relevance-rate-designator-client")
                             .withRtiAddress(
                                 L"tcp://127.0.0.1:" + std::to_wstring(port));
    std::exception_ptr clientError;
    bool ownerJoined = false;
    bool receiverJoined = false;
    try {
      REQUIRE(ownerRti->connect(ownerFederate, callbackModel, configuration).addressUsed);
      ownerRti->createFederationExecution(federationName, L"server-owned-fom.xml");
      ownerRti->joinFederationExecution(
          L"public-process-regional-attribute-relevance-rate-designator-owner",
          L"public-process-regional-attribute-relevance-rate-designator-type",
          federationName);
      ownerJoined = true;

      REQUIRE(receiverRti->connect(receiverFederate, callbackModel, configuration).addressUsed);
      receiverRti->joinFederationExecution(
          L"public-process-regional-attribute-relevance-rate-designator-receiver",
          L"public-process-regional-attribute-relevance-rate-designator-type",
          federationName);
      receiverJoined = true;
      REQUIRE_NOTHROW(ownerRti->setAttributeRelevanceAdvisorySwitch(true));
      REQUIRE(ownerRti->getAttributeRelevanceAdvisorySwitch());

      auto const ownerObjectClass = ownerRti->getObjectClassHandle(objectClassName);
      auto const ownerAttribute = ownerRti->getAttributeHandle(
          ownerObjectClass, attributeName);
      auto const ownerDimension = ownerRti->getDimensionHandle(dimensionName);
      REQUIRE(ownerObjectClass.isValid());
      REQUIRE(ownerAttribute.isValid());
      REQUIRE(ownerDimension.isValid());
      auto const ownerRegion = ownerRti->createRegion(
          rti1516_2025::DimensionHandleSet{ownerDimension});
      REQUIRE(ownerRegion.isValid());
      REQUIRE_NOTHROW(ownerRti->setRangeBounds(
          ownerRegion, ownerDimension, rti1516_2025::RangeBounds(0UL, 1UL)));
      REQUIRE_NOTHROW(ownerRti->commitRegionModifications(
          rti1516_2025::RegionHandleSet{ownerRegion}));
      auto const disjointOwnerRegion = ownerRti->createRegion(
          rti1516_2025::DimensionHandleSet{ownerDimension});
      REQUIRE(disjointOwnerRegion.isValid());
      REQUIRE_NOTHROW(ownerRti->setRangeBounds(
          disjointOwnerRegion,
          ownerDimension,
          rti1516_2025::RangeBounds(2UL, 3UL)));
      REQUIRE_NOTHROW(ownerRti->commitRegionModifications(
          rti1516_2025::RegionHandleSet{disjointOwnerRegion}));

      auto const receiverObjectClass = receiverRti->getObjectClassHandle(objectClassName);
      auto const receiverAttribute = receiverRti->getAttributeHandle(
          receiverObjectClass, attributeName);
      auto const receiverDimension = receiverRti->getDimensionHandle(dimensionName);
      REQUIRE(receiverObjectClass == ownerObjectClass);
      REQUIRE(receiverAttribute == ownerAttribute);
      REQUIRE(receiverDimension == ownerDimension);
      auto const receiverRegion = receiverRti->createRegion(
          rti1516_2025::DimensionHandleSet{receiverDimension});
      REQUIRE(receiverRegion.isValid());
      REQUIRE_NOTHROW(receiverRti->setRangeBounds(
          receiverRegion, receiverDimension, rti1516_2025::RangeBounds(0UL, 1UL)));
      REQUIRE_NOTHROW(receiverRti->commitRegionModifications(
          rti1516_2025::RegionHandleSet{receiverRegion}));

      rti1516_2025::AttributeHandleSet const ownerAttributes{ownerAttribute};
      rti1516_2025::AttributeHandleSetRegionHandleSetPairVector const ownerPair{{
          ownerAttributes,
          rti1516_2025::RegionHandleSet{ownerRegion},
      }};
      rti1516_2025::AttributeHandleSetRegionHandleSetPairVector const disjointOwnerPair{{
          ownerAttributes,
          rti1516_2025::RegionHandleSet{disjointOwnerRegion},
      }};
      rti1516_2025::AttributeHandleSetRegionHandleSetPairVector const receiverPair{{
          rti1516_2025::AttributeHandleSet{receiverAttribute},
          rti1516_2025::RegionHandleSet{receiverRegion},
      }};
      REQUIRE_NOTHROW(receiverRti->subscribeObjectClassAttributesWithRegions(
          receiverObjectClass, receiverPair, true, L"High"));
      REQUIRE_NOTHROW(ownerRti->publishObjectClassAttributes(
          ownerObjectClass, ownerAttributes));
      auto const objectInstance = ownerRti->registerObjectInstanceWithRegions(
          ownerObjectClass, ownerPair);
      REQUIRE(objectInstance.isValid());
      // The post-register lookup gives the receiver's pushed discovery frame
      // a deterministic process-wire boundary in both callback models.
      REQUIRE(receiverRti->getObjectClassHandle(objectClassName) ==
              receiverObjectClass);
      if (callbackModel == HLA_EVOKED) {
        static_cast<void>(receiverRti->evokeCallback(1.0));
      }
      REQUIRE(receiverFederate.waitForDiscovery());
      {
        std::scoped_lock lock(receiverFederate.callbackMutex);
        REQUIRE(receiverFederate.discovered);
        REQUIRE(receiverFederate.discoveredObjectInstance == objectInstance);
        REQUIRE(receiverFederate.discoveredObjectClass == receiverObjectClass);
      }
      awaitOwnerAdvisory(true);
      {
        std::scoped_lock lock(ownerFederate.callbackMutex);
        REQUIRE(ownerFederate.turnedOffCount == 0U);
        REQUIRE(ownerFederate.turnedOnCount == 1U);
        REQUIRE(ownerFederate.turnedOnObjectInstance == objectInstance);
        REQUIRE(ownerFederate.turnedOnAttributes == ownerAttributes);
        REQUIRE(ownerFederate.turnedOnUpdateRateDesignator ==
                std::optional<std::wstring>{L"High"});
      }
      ownerFederate.clear();

      REQUIRE_NOTHROW(ownerRti->associateRegionsForUpdates(
          objectInstance,
          rti1516_2025::AttributeHandleSetRegionHandleSetPairVector{{
              ownerAttributes,
              rti1516_2025::RegionHandleSet{disjointOwnerRegion},
          }}));
      {
        std::scoped_lock lock(ownerFederate.callbackMutex);
        REQUIRE(ownerFederate.turnedOnCount == 0U);
        REQUIRE(ownerFederate.turnedOffCount == 0U);
      }

      REQUIRE_NOTHROW(ownerRti->unassociateRegionsForUpdates(
          objectInstance,
          rti1516_2025::AttributeHandleSetRegionHandleSetPairVector{{
              ownerAttributes,
              rti1516_2025::RegionHandleSet{ownerRegion},
          }}));
      awaitOwnerAdvisory(false);
      {
        std::scoped_lock lock(ownerFederate.callbackMutex);
        REQUIRE(ownerFederate.turnedOnCount == 0U);
        REQUIRE(ownerFederate.turnedOffCount == 1U);
        REQUIRE(ownerFederate.turnedOffObjectInstance == objectInstance);
        REQUIRE(ownerFederate.turnedOffAttributes == ownerAttributes);
      }
      ownerFederate.clear();

      REQUIRE_NOTHROW(ownerRti->associateRegionsForUpdates(
          objectInstance,
          rti1516_2025::AttributeHandleSetRegionHandleSetPairVector{{
              ownerAttributes,
              rti1516_2025::RegionHandleSet{ownerRegion},
          }}));
      awaitOwnerAdvisory(true);
      {
        std::scoped_lock lock(ownerFederate.callbackMutex);
        REQUIRE(ownerFederate.turnedOffCount == 0U);
        REQUIRE(ownerFederate.turnedOnCount == 1U);
        REQUIRE(ownerFederate.turnedOnObjectInstance == objectInstance);
        REQUIRE(ownerFederate.turnedOnAttributes == ownerAttributes);
        REQUIRE(ownerFederate.turnedOnUpdateRateDesignator ==
                std::optional<std::wstring>{L"High"});
      }
      ownerFederate.clear();

      ownerRti->resignFederationExecution(DELETE_OBJECTS);
      ownerJoined = false;
      receiverRti->resignFederationExecution(NO_ACTION);
      receiverJoined = false;
      ownerRti->disconnect();
      receiverRti->disconnect();
    } catch (...) {
      clientError = std::current_exception();
      if (ownerJoined) {
        try {
          ownerRti->resignFederationExecution(DELETE_OBJECTS);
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
        ownerRti->disconnect();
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
    REQUIRE_FALSE(ownerJoined);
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
