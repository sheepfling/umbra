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
#include "process_service_report_fixture.hpp"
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
          umbra::test::fom_fixture::restaurant2025ModuleWithNaCapabilities(),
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
    "RTIambassador routes public object-class attribute subscription through a configured process endpoint",
    "[integration][foundation][declaration-management][object-management][transport][process-boundary][public-endpoint][rti.service.subscribe-object-class-attributes]") {
  auto runScenario = [](CallbackModel callbackModel) {
    auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
    REQUIRE(listener);
    auto const port = listener->address().port;
    REQUIRE(port != 0U);

    constexpr wchar_t const* federationName =
        L"public-process-object-subscription-execution";
    constexpr char const* objectName = "HLAobjectRoot.Customer";
    constexpr char const* attributeName = "HLAprivilegeToDeleteObject";
    std::atomic_uint64_t expectedObjectClass{0U};
    std::atomic_uint64_t expectedAttribute{0U};
    std::exception_ptr serverError;
    std::thread server([&] {
      try {
        EmbeddedFederationRegistry registry;
        auto federationDefinition = composedProcessDefinition();
        ProcessFederationServiceOptions serviceOptions{
            callbackModel == HLA_IMMEDIATE};
        umbra::test::configureProcessFomPreparation(
            serviceOptions, federationDefinition);
        ProcessFederationService service(
            registry,
            std::move(federationDefinition),
            std::move(serviceOptions));
        auto connection = listener->accept(
            nullptr,
            {"public-process-object-subscription-server", 0x9A01U},
            [](std::wstring) {},
            [](std::wstring) { return false; });
        ProcessTransportSession session(connection);
        auto handler = service.handlerFor(session);
        auto serveExpected = [&](TransportServiceOperation operation) {
          umbra::test::serveExpectedPrimaryProcessRequest(
              session,
              handler,
              operation,
              "The public process object-subscription server received an unexpected operation.");
          return true;
        };

        if (!serveExpected(TransportServiceOperation::create_federation_execution)) {
          throw std::runtime_error(
              "The public process object-subscription server lost Create.");
        }
        auto const objectClass = registry.objectClassHandleFor(federationName, objectName);
        auto const attribute = registry.attributeHandleFor(
            federationName, objectName, attributeName);
        if (!objectClass || !attribute) {
          throw std::runtime_error(
              "The public process object-subscription server could not resolve its FOM handles.");
        }
        expectedObjectClass.store(*objectClass, std::memory_order_release);
        expectedAttribute.store(*attribute, std::memory_order_release);

        if (!serveExpected(TransportServiceOperation::join_federation_execution) ||
            !serveExpected(TransportServiceOperation::get_object_class_handle) ||
            !serveExpected(TransportServiceOperation::get_attribute_handle)) {
          throw std::runtime_error(
              "The public process object-subscription server lost Join or lookup.");
        }
        auto const member = registry.memberByName(
            federationName, L"public-process-object-subscription-federate");
        if (!member) {
          throw std::runtime_error(
              "The public process object-subscription server could not resolve its federate.");
        }
        auto checkSubscription = [&](std::optional<bool> expectedActive,
                                      std::string const& expectedRate) {
          auto const snapshot = registry.objectClassAttributeDeclarationFor(
              federationName, member->id, *objectClass);
          if (!expectedActive.has_value()) {
            if (snapshot && !snapshot->subscribedAttributes.empty()) {
              throw std::runtime_error(
                  "The public process object-subscription server retained an unsubscribed attribute.");
            }
            return;
          }
          if (!snapshot) {
            throw std::runtime_error(
                "The public process object-subscription server lost its declaration snapshot.");
          }
          auto const active = snapshot->subscribedAttributes.find(*attribute);
          auto const rate = snapshot->subscribedUpdateRateDesignators.find(*attribute);
          if (active == snapshot->subscribedAttributes.end() ||
              active->second != *expectedActive ||
              rate == snapshot->subscribedUpdateRateDesignators.end() ||
              rate->second != expectedRate) {
            throw std::runtime_error(
                "The public process object-subscription declaration did not match the request.");
          }
        };

        if (!serveExpected(TransportServiceOperation::subscribe_object_class_attributes)) {
          throw std::runtime_error(
              "The public process object-subscription server lost active Subscribe.");
        }
        checkSubscription(true, "High");
        if (!serveExpected(TransportServiceOperation::subscribe_object_class_attributes)) {
          throw std::runtime_error(
              "The public process object-subscription server lost passive Subscribe.");
        }
        checkSubscription(false, "");
        if (!serveExpected(TransportServiceOperation::unsubscribe_object_class_attributes)) {
          throw std::runtime_error(
              "The public process object-subscription server lost Unsubscribe.");
        }
        checkSubscription(std::nullopt, "");
        if (!serveExpected(TransportServiceOperation::resign_federation_execution)) {
          throw std::runtime_error(
              "The public process object-subscription server lost Resign.");
        }
        umbra::test::serveProcessSessionTermination(
            session,
            handler,
            "The public process object-subscription server lost session termination.");
        service.detach(session);
        connection->close();
      } catch (...) {
        serverError = std::current_exception();
      }
    });

    TestFederateAmbassador federate;
    auto rti = makeRti();
    auto configuration = RtiConfiguration::createConfiguration()
                             .withConfigurationName(L"public-process-object-subscription-client")
                             .withRtiAddress(
                                 L"tcp://127.0.0.1:" + std::to_wstring(port));
    std::exception_ptr clientError;
    bool clientJoined = false;
    std::optional<rti1516_2025::FederateHandle> joinedHandle;
    try {
      auto const connectionResult = rti->connect(federate, callbackModel, configuration);
      REQUIRE(connectionResult.addressUsed);
      rti->createFederationExecution(federationName, L"server-owned-fom.xml");
      joinedHandle = rti->joinFederationExecution(
          L"public-process-object-subscription-federate",
          L"public-process-object-subscription-type",
          federationName);
      clientJoined = true;

      auto const objectClass = rti->getObjectClassHandle(L"HLAobjectRoot.Customer");
      REQUIRE(objectClass.toString() ==
              L"ObjectClassHandle(" +
                  std::to_wstring(
                      expectedObjectClass.load(std::memory_order_acquire)) +
                  L")");
      auto const attribute = rti->getAttributeHandle(
          objectClass, L"HLAprivilegeToDeleteObject");
      REQUIRE(attribute.isValid());
      REQUIRE(attribute == rti1516_2025::umbra_binding_detail::makeAttributeHandle(
                               expectedAttribute.load(std::memory_order_acquire)));
      rti1516_2025::AttributeHandleSet attributes;
      attributes.insert(attribute);
      REQUIRE_NOTHROW(rti->subscribeObjectClassAttributes(
          objectClass, attributes, true, L"High"));
      REQUIRE_NOTHROW(rti->subscribeObjectClassAttributes(
          objectClass, attributes, false, L""));
      REQUIRE_NOTHROW(rti->unsubscribeObjectClassAttributes(objectClass, attributes));
      rti->resignFederationExecution(NO_ACTION);
      rti->disconnect();
    } catch (...) {
      clientError = std::current_exception();
      if (clientJoined) {
        try {
          rti->resignFederationExecution(NO_ACTION);
        } catch (...) {
        }
      }
      try {
        rti->disconnect();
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
      if (serverError) {
        std::rethrow_exception(serverError);
      }
      std::rethrow_exception(clientError);
    }
    REQUIRE_FALSE(serverError);
    REQUIRE(joinedHandle.has_value());
    REQUIRE(joinedHandle->isValid());
  };

  SECTION("HLA_EVOKED") {
    runScenario(HLA_EVOKED);
  }
  SECTION("HLA_IMMEDIATE") {
    runScenario(HLA_IMMEDIATE);
  }
}

TEST_CASE(
    "RTIambassador reflects stored subscribed values for an object discovered by a configured-process subscription",
    "[integration][foundation][declaration-management][object-management][transport][process-boundary][public-endpoint][process-late-subscription-initial-reflection][2025][rti.service.subscribe-object-class-attributes][federate.callback.reflect-attribute-values]") {
  auto runScenario = [](CallbackModel callbackModel) {
    class RecordingFederateAmbassador final : public NullFederateAmbassador {
     public:
      void discoverObjectInstance(
          rti1516_2025::ObjectInstanceHandle const& objectInstance,
          rti1516_2025::ObjectClassHandle const& objectClass,
          std::wstring const&,
          rti1516_2025::FederateHandle const&) override {
        ++discoveryCount;
        discoveredObject = objectInstance;
        discoveredClass = objectClass;
      }

      void reflectAttributeValues(
          rti1516_2025::ObjectInstanceHandle const& objectInstance,
          rti1516_2025::AttributeHandleValueMap const& attributes,
          rti1516_2025::VariableLengthData const&,
          rti1516_2025::TransportationTypeHandle const& transportationType,
          rti1516_2025::FederateHandle const& producingFederate,
          rti1516_2025::RegionHandleSet const*) override {
        ++reflectionCount;
        reflectedObject = objectInstance;
        reflectedAttributeCount = attributes.size();
        reflectedTransportation = transportationType;
        reflectedProducer = producingFederate;
        reflectedValues.clear();
        for (auto const& [attribute, value] : attributes) {
          std::vector<std::uint8_t> bytes(value.size());
          if (!bytes.empty()) {
            auto const* data = static_cast<std::uint8_t const*>(value.data());
            if (data != nullptr) {
              std::copy(data, data + bytes.size(), bytes.begin());
            }
          }
          reflectedValues.emplace(attribute, std::move(bytes));
        }
      }

      std::size_t discoveryCount = 0U;
      std::size_t reflectionCount = 0U;
      std::size_t reflectedAttributeCount = 0U;
      rti1516_2025::ObjectInstanceHandle discoveredObject;
      rti1516_2025::ObjectClassHandle discoveredClass;
      rti1516_2025::ObjectInstanceHandle reflectedObject;
      rti1516_2025::TransportationTypeHandle reflectedTransportation;
      rti1516_2025::FederateHandle reflectedProducer;
      std::map<rti1516_2025::AttributeHandle, std::vector<std::uint8_t>>
          reflectedValues;
    } receiverFederate;

    auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
    REQUIRE(listener);
    auto const port = listener->address().port;
    REQUIRE(port != 0U);

    constexpr wchar_t const* federationName =
        L"public-process-late-subscription-reflection";
    constexpr char const* objectClassName = "HLAobjectRoot.Employee.Server";
    constexpr char const* nameAttributeName = "Name";
    constexpr char const* efficiencyAttributeName = "Efficiency";
    constexpr wchar_t const* objectClassNameWide =
        L"HLAobjectRoot.Employee.Server";
    constexpr wchar_t const* nameAttributeNameWide = L"Name";
    constexpr wchar_t const* efficiencyAttributeNameWide = L"Efficiency";
    std::exception_ptr serverError;
    std::thread server([&] {
      try {
        EmbeddedFederationRegistry registry;
        auto federationDefinition = composedProcessDefinition();
        ProcessFederationServiceOptions serviceOptions{
            callbackModel == HLA_IMMEDIATE};
        umbra::test::configureProcessFomPreparation(
            serviceOptions, federationDefinition);
        ProcessFederationService service(
            registry,
            std::move(federationDefinition),
            std::move(serviceOptions));
        auto senderConnection = listener->accept(
            nullptr,
            {"public-process-late-subscription-server", 0x9A11U},
            [](std::wstring) {},
            [](std::wstring) { return false; });
        ProcessTransportSession sender(senderConnection);
        auto senderHandler = service.handlerFor(sender);
        auto serveExpected = [&](ProcessTransportSession& session,
                                 auto const& handler,
                                 TransportServiceOperation operation,
                                 char const* message) {
          umbra::test::serveExpectedPrimaryProcessRequest(
              session, handler, operation, message);
        };

        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::create_federation_execution,
            "The late-subscription process server lost Create.");
        auto const objectClass = registry.objectClassHandleFor(
            federationName, objectClassName);
        auto const nameAttribute = registry.attributeHandleFor(
            federationName, objectClassName, nameAttributeName);
        auto const efficiencyAttribute = registry.attributeHandleFor(
            federationName, objectClassName, efficiencyAttributeName);
        if (!objectClass || !nameAttribute || !efficiencyAttribute) {
          throw std::runtime_error(
              "The late-subscription process server could not resolve its FOM handles.");
        }
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::join_federation_execution,
            "The late-subscription process server lost sender Join.");

        auto receiverConnection = listener->accept(
            nullptr,
            {"public-process-late-subscription-server", 0x9A12U},
            [](std::wstring) {},
            [](std::wstring) { return false; });
        ProcessTransportSession receiver(receiverConnection);
        auto receiverHandler = service.handlerFor(receiver);
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::join_federation_execution,
            "The late-subscription process server lost receiver Join.");

        for (auto const operation : {
                 TransportServiceOperation::get_object_class_handle,
                 TransportServiceOperation::get_attribute_handle,
                 TransportServiceOperation::get_attribute_handle,
                 TransportServiceOperation::publish_object_class_attributes,
                 TransportServiceOperation::register_object_instance,
                 TransportServiceOperation::update_attribute_values}) {
          serveExpected(
              sender,
              senderHandler,
              operation,
              "The late-subscription process server lost a sender service.");
        }
        for (auto const operation : {
                 TransportServiceOperation::get_object_class_handle,
                 TransportServiceOperation::get_attribute_handle,
                 TransportServiceOperation::get_attribute_handle,
                 TransportServiceOperation::subscribe_object_class_attributes}) {
          serveExpected(
              receiver,
              receiverHandler,
              operation,
              "The late-subscription process server lost a receiver service.");
        }
        if (callbackModel == HLA_IMMEDIATE) {
          serveExpected(
              receiver,
              receiverHandler,
              TransportServiceOperation::get_object_class_handle,
              "The late-subscription process server lost immediate callback polling.");
        } else {
          // The discovery and initial reflection are separate receive-order
          // events after this late subscription.
          serveExpected(
              receiver,
              receiverHandler,
              TransportServiceOperation::receive_interaction,
              "The late-subscription process server lost the discovery receive.");
          serveExpected(
              receiver,
              receiverHandler,
              TransportServiceOperation::receive_interaction,
              "The late-subscription process server lost the initial-reflection receive.");
        }
        serveExpected(
            sender,
            senderHandler,
            TransportServiceOperation::resign_federation_execution,
            "The late-subscription process server lost sender Resign.");
        serveExpected(
            receiver,
            receiverHandler,
            TransportServiceOperation::resign_federation_execution,
            "The late-subscription process server lost receiver Resign.");
        umbra::test::serveProcessSessionTermination(
            sender,
            senderHandler,
            "The late-subscription process server lost sender session termination.");
        umbra::test::serveProcessSessionTermination(
            receiver,
            receiverHandler,
            "The late-subscription process server lost receiver session termination.");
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
                                 L"public-process-late-subscription-client")
                             .withRtiAddress(
                                 L"tcp://127.0.0.1:" + std::to_wstring(port));
    auto narrowExceptionText = [](std::wstring const& text) {
      return std::string(text.begin(), text.end());
    };
    std::exception_ptr clientError;
    bool senderJoined = false;
    bool receiverJoined = false;
    try {
      try {
        auto const connection = senderRti->connect(
            senderFederate, callbackModel, configuration);
        if (!connection.addressUsed) {
          throw std::runtime_error(
              "The sender process connection did not use its configured address.");
        }
      } catch (rti1516_2025::Exception const& exception) {
        throw std::runtime_error(
            narrowExceptionText(exception.name()) + ": " +
            narrowExceptionText(exception.what()));
      }
      senderRti->createFederationExecution(federationName, L"server-owned-fom.xml");
      auto const senderHandle = senderRti->joinFederationExecution(
          L"public-process-late-subscription-sender",
          L"public-process-late-subscription-type",
          federationName);
      senderJoined = true;
      try {
        auto const connection = receiverRti->connect(
            receiverFederate, callbackModel, configuration);
        if (!connection.addressUsed) {
          throw std::runtime_error(
              "The receiver process connection did not use its configured address.");
        }
      } catch (rti1516_2025::Exception const& exception) {
        throw std::runtime_error(
            narrowExceptionText(exception.name()) + ": " +
            narrowExceptionText(exception.what()));
      }
      receiverRti->joinFederationExecution(
          L"public-process-late-subscription-receiver",
          L"public-process-late-subscription-type",
          federationName);
      receiverJoined = true;

      auto const senderClass = senderRti->getObjectClassHandle(objectClassNameWide);
      auto const senderName = senderRti->getAttributeHandle(
          senderClass, nameAttributeNameWide);
      auto const senderEfficiency = senderRti->getAttributeHandle(
          senderClass, efficiencyAttributeNameWide);
      REQUIRE(senderClass.isValid());
      REQUIRE(senderName.isValid());
      REQUIRE(senderEfficiency.isValid());
      senderRti->publishObjectClassAttributes(
          senderClass, rti1516_2025::AttributeHandleSet{senderName, senderEfficiency});
      auto const objectInstance = senderRti->registerObjectInstance(senderClass);
      REQUIRE(objectInstance.isValid());
      std::array<std::uint8_t, 4U> const nameValue{0x4E, 0x41, 0x4D, 0x45};
      std::array<std::uint8_t, 4U> const efficiencyValue{0x45, 0x46, 0x46, 0x59};
      REQUIRE_NOTHROW(senderRti->updateAttributeValues(
          objectInstance,
          AttributeHandleValueMap{
              {senderName, VariableLengthData(nameValue.data(), nameValue.size())},
              {senderEfficiency,
               VariableLengthData(efficiencyValue.data(), efficiencyValue.size())}},
          VariableLengthData{}));

      auto const receiverClass = receiverRti->getObjectClassHandle(objectClassNameWide);
      auto const receiverName = receiverRti->getAttributeHandle(
          receiverClass, nameAttributeNameWide);
      auto const receiverEfficiency = receiverRti->getAttributeHandle(
          receiverClass, efficiencyAttributeNameWide);
      REQUIRE(receiverClass.isValid());
      REQUIRE(receiverName.isValid());
      REQUIRE(receiverEfficiency.isValid());
      REQUIRE_NOTHROW(receiverRti->subscribeObjectClassAttributes(
          receiverClass, rti1516_2025::AttributeHandleSet{receiverName}));
      if (callbackModel == HLA_IMMEDIATE) {
        static_cast<void>(receiverRti->getObjectClassHandle(objectClassNameWide));
      } else {
        auto evokeUntil = [&](auto const& observed, char const* message) {
          constexpr unsigned int maximumAttempts = 100U;
          for (unsigned int attempt = 0U;
               attempt < maximumAttempts && !observed(); ++attempt) {
            static_cast<void>(receiverRti->evokeCallback(0.02));
          }
          if (!observed()) {
            throw std::runtime_error(message);
          }
        };
        evokeUntil(
            [&] { return receiverFederate.discoveryCount == 1U; },
            "The configured-process subscription did not discover the stored object.");
        evokeUntil(
            [&] { return receiverFederate.reflectionCount == 1U; },
            "The configured-process subscription did not reflect the stored value.");
      }

      REQUIRE(receiverFederate.discoveryCount == 1U);
      REQUIRE(receiverFederate.reflectionCount == 1U);
      REQUIRE(receiverFederate.discoveredObject == objectInstance);
      REQUIRE(receiverFederate.discoveredClass == receiverClass);
      REQUIRE(receiverFederate.reflectedObject == objectInstance);
      REQUIRE(receiverFederate.reflectedProducer == senderHandle);
      REQUIRE(receiverFederate.reflectedTransportation.isValid());
      REQUIRE(receiverFederate.reflectedAttributeCount == 1U);
      REQUIRE(receiverFederate.reflectedValues.size() == 1U);
      REQUIRE(receiverFederate.reflectedValues.contains(receiverName));
      REQUIRE_FALSE(receiverFederate.reflectedValues.contains(receiverEfficiency));
      REQUIRE(receiverFederate.reflectedValues.at(receiverName) ==
              std::vector<std::uint8_t>{0x4E, 0x41, 0x4D, 0x45});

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
    listener->close();
    if (server.joinable()) {
      server.join();
    }
    if (clientError) {
      std::rethrow_exception(clientError);
    }
    if (serverError) {
      std::rethrow_exception(serverError);
    }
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
