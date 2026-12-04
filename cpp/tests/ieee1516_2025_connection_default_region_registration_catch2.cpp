#include <catch2/catch_test_macros.hpp>
#include "hla_test_names.hpp"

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
#include "restaurant_fom_test_fixture.hpp"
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
    "RTIambassador registers available-dimensional attributes on the default region and exposes generated names through a configured process endpoint",
    "[integration][foundation][data-distribution-management][object-management][ddm][default-region][object-instance-name][transport][process-boundary][public-endpoint][rti.service.register-object-instance-with-regions][rti.service.get-object-instance-name]") {
  auto runScenario = [](CallbackModel callbackModel) {
    auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
    REQUIRE(listener);
    auto const port = listener->address().port;
    REQUIRE(port != 0U);

    constexpr wchar_t const* federationName =
        L"public-process-default-region-registration-execution";
    constexpr char const* objectClassName =
        "HLAobjectRoot.Food.Drink.Soda";
    constexpr wchar_t const* objectClassNameWide =
        umbra::test::hla::wide::fom::food_drink_soda;
    constexpr char const* attributeName = "Flavor";
    constexpr wchar_t const* attributeNameWide = umbra::test::hla::wide::fixture::flavor;
    std::atomic_uint64_t expectedObjectClass{0U};
    std::atomic_uint64_t expectedAttribute{0U};
    std::atomic_uint64_t firstObjectInstance{0U};
    std::atomic_uint64_t secondObjectInstance{0U};
    std::atomic_uint64_t registrationCount{0U};
    std::exception_ptr serverError;
    std::thread server([&] {
      try {
        EmbeddedFederationRegistry registry;
        auto definition = composedProcessDefinition();
        ProcessFederationServiceOptions serviceOptions{
            callbackModel == HLA_IMMEDIATE};
        umbra::test::configureProcessFomPreparation(serviceOptions, definition);
        ProcessFederationService service(registry, definition, serviceOptions);
        auto connection = listener->accept(
            nullptr,
            {"public-process-default-region-registration-server", 0x9D01U},
            [](std::wstring) {},
            [](std::wstring) { return false; });
        ProcessTransportSession session(connection);
        auto baseHandler = service.handlerFor(session);
        auto recordingHandler = [&](TransportServiceMessage const& request) {
          auto response = baseHandler(request);
          if (request.operation ==
                  TransportServiceOperation::register_object_instance_with_regions &&
              response.status == TransportServiceStatus::ok) {
            auto const result =
                umbra::detail::decodeProcessFederationRegisterObjectInstanceResult(
                    response.payload);
            if (result.status !=
                    umbra::detail::ObjectInstanceRegistrationStatus::applied ||
                result.objectInstanceHandle == 0U ||
                result.objectInstanceName.empty()) {
              throw std::runtime_error(
                  "The public process default-region server returned an invalid registration.");
            }
            auto const ordinal = registrationCount.fetch_add(
                                     1U, std::memory_order_acq_rel);
            if (ordinal == 0U) {
              firstObjectInstance.store(
                  result.objectInstanceHandle, std::memory_order_release);
            } else if (ordinal == 1U) {
              secondObjectInstance.store(
                  result.objectInstanceHandle, std::memory_order_release);
            } else {
              throw std::runtime_error(
                  "The public process default-region server received an unexpected third registration.");
            }
          }
          return response;
        };
        auto serveExpected = [&](TransportServiceOperation operation,
                                 char const* description) {
          if (!umbra::test::servePrimaryProcessRequestWithSuccessfulInvocationReports(
                  session, baseHandler,
                  [&](TransportServiceMessage const& request) {
                    if (request.operation != operation) {
                      throw std::runtime_error(description);
                    }
                    return recordingHandler(request);
                  },
                  operation)) {
            throw std::runtime_error(description);
          }
        };

        serveExpected(
            TransportServiceOperation::create_federation_execution,
            "The public process default-region server lost Create.");
        auto const objectClass = registry.objectClassHandleFor(
            federationName, objectClassName);
        auto const attribute = registry.attributeHandleFor(
            federationName, objectClassName, attributeName);
        if (!objectClass || !attribute) {
          throw std::runtime_error(
              "The public process default-region server could not resolve its FOM handles.");
        }
        expectedObjectClass.store(*objectClass, std::memory_order_release);
        expectedAttribute.store(*attribute, std::memory_order_release);

        serveExpected(
            TransportServiceOperation::join_federation_execution,
            "The public process default-region server lost Join.");
        serveExpected(
            TransportServiceOperation::get_object_class_handle,
            "The public process default-region server lost object-class lookup.");
        serveExpected(
            TransportServiceOperation::get_attribute_handle,
            "The public process default-region server lost attribute lookup.");
        serveExpected(
            TransportServiceOperation::publish_object_class_attributes,
            "The public process default-region server lost Publish.");
        serveExpected(
            TransportServiceOperation::register_object_instance_with_regions,
            "The public process default-region server lost first default-region Register.");
        serveExpected(
            TransportServiceOperation::get_object_instance_name,
            "The public process default-region server lost first name lookup.");
        serveExpected(
            TransportServiceOperation::register_object_instance_with_regions,
            "The public process default-region server lost second default-region Register.");
        serveExpected(
            TransportServiceOperation::get_object_instance_name,
            "The public process default-region server lost second name lookup.");
        if (registrationCount.load(std::memory_order_acquire) != 2U ||
            firstObjectInstance.load(std::memory_order_acquire) == 0U ||
            secondObjectInstance.load(std::memory_order_acquire) == 0U ||
            firstObjectInstance.load(std::memory_order_acquire) ==
                secondObjectInstance.load(std::memory_order_acquire)) {
          throw std::runtime_error(
              "The public process default-region server did not retain two unique registrations.");
        }
        auto const member = registry.memberByName(
            federationName,
            L"public-process-default-region-registration-federate");
        if (!member) {
          throw std::runtime_error(
              "The public process default-region server could not resolve its federate.");
        }
        auto const published = registry.publishedObjectClassAttributeHandles(
            federationName, member->id, *objectClass);
        if (!published || !published->contains(*attribute)) {
          throw std::runtime_error(
              "The public process default-region publication did not reach the registry.");
        }
        serveExpected(
            TransportServiceOperation::resign_federation_execution,
            "The public process default-region server lost Resign.");
        umbra::test::serveProcessSessionTermination(
            session, baseHandler,
            "The public process default-region server did not acknowledge Terminate Session.");
        service.detach(session);
        connection->close();
      } catch (...) {
        serverError = std::current_exception();
      }
    });

    TestFederateAmbassador federate;
    auto rti = makeRti();
    auto configuration = RtiConfiguration::createConfiguration()
                             .withConfigurationName(
                                 L"public-process-default-region-registration-client")
                             .withRtiAddress(
                                 L"tcp://127.0.0.1:" + std::to_wstring(port));
    std::exception_ptr clientError;
    bool joined = false;
    try {
      REQUIRE(rti->connect(federate, callbackModel, configuration).addressUsed);
      REQUIRE_NOTHROW(rti->createFederationExecution(
          federationName, L"server-owned-fom.xml"));
      REQUIRE_NOTHROW(rti->joinFederationExecution(
          L"public-process-default-region-registration-federate",
          L"public-process-default-region-registration-type",
          federationName));
      joined = true;

      auto const objectClass = rti->getObjectClassHandle(objectClassNameWide);
      auto const attribute = rti->getAttributeHandle(
          objectClass, attributeNameWide);
      REQUIRE(objectClass.toString() ==
              L"ObjectClassHandle(" +
                  std::to_wstring(
                      expectedObjectClass.load(std::memory_order_acquire)) +
                  L")");
      REQUIRE(attribute ==
              rti1516_2025::umbra_binding_detail::makeAttributeHandle(
                  expectedAttribute.load(std::memory_order_acquire)));
      REQUIRE(objectClass.isValid());
      REQUIRE(attribute.isValid());
      rti1516_2025::AttributeHandleSet const flavorOnly{attribute};
      REQUIRE_NOTHROW(rti->publishObjectClassAttributes(objectClass, flavorOnly));

      // An empty RegionHandleSet is the standards-facing default-region form
      // for the available SodaFlavor dimension; the public process endpoint
      // must preserve it without inventing a caller-visible region handle.
      rti1516_2025::AttributeHandleSetRegionHandleSetPairVector const pair{{
          flavorOnly,
          rti1516_2025::RegionHandleSet{},
      }};
      auto const first = rti->registerObjectInstanceWithRegions(objectClass, pair);
      REQUIRE(first.isValid());
      REQUIRE(first.toString() ==
              L"ObjectInstanceHandle(" +
                  std::to_wstring(
                      firstObjectInstance.load(std::memory_order_acquire)) +
                  L")");
      auto const firstName = rti->getObjectInstanceName(first);
      REQUIRE_FALSE(firstName.empty());
      REQUIRE(firstName.starts_with(L"UmbraObjectInstance-"));

      auto const second = rti->registerObjectInstanceWithRegions(objectClass, pair);
      REQUIRE(second.isValid());
      REQUIRE(second != first);
      REQUIRE(second.toString() ==
              L"ObjectInstanceHandle(" +
                  std::to_wstring(
                      secondObjectInstance.load(std::memory_order_acquire)) +
                  L")");
      auto const secondName = rti->getObjectInstanceName(second);
      REQUIRE_FALSE(secondName.empty());
      REQUIRE(secondName.starts_with(L"UmbraObjectInstance-"));
      REQUIRE(secondName != firstName);
      REQUIRE_NOTHROW(rti->resignFederationExecution(NO_ACTION));
      joined = false;
      REQUIRE_NOTHROW(rti->disconnect());
    } catch (...) {
      clientError = std::current_exception();
      if (joined) {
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
    REQUIRE_FALSE(joined);
  };

  SECTION("HLA_EVOKED") {
    runScenario(HLA_EVOKED);
  }
  SECTION("HLA_IMMEDIATE") {
    runScenario(HLA_IMMEDIATE);
  }
}

TEST_CASE(
    "RTIambassador rejects a stale region during 2025 object registration without partial registration",
    "[integration][foundation][data-distribution-management][object-management]"
    "[ddm-register-regions-invalid-region-2025][invalid-region][stale-region]"
    "[rti.service.register-object-instance-with-regions]") {
  static std::atomic_uint64_t nextFederation{0U};
  auto const federationName = L"stale-region-object-registration-" +
      std::to_wstring(nextFederation.fetch_add(1U, std::memory_order_relaxed));
  constexpr wchar_t const* federateName = L"stale-region-registration-owner";
  constexpr wchar_t const* objectName = L"Stale-Region-Registration-Object";

  TestFederateAmbassador federate;
  auto rti = makeRti();
  REQUIRE_NOTHROW(rti->connect(federate, HLA_EVOKED));
  REQUIRE_NOTHROW(rti->createFederationExecution(
      federationName,
      processResourcePath("examples/RestaurantFOMmodule-2025.xml").wstring(),
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(
      rti->joinFederationExecution(federateName, L"owner", federationName));

  auto const objectClass =
      rti->getObjectClassHandle(umbra::test::hla::wide::fom::food_drink_soda);
  auto const flavor = rti->getAttributeHandle(objectClass, umbra::test::hla::wide::fixture::flavor);
  auto const dimension = rti->getDimensionHandle(umbra::test::hla::wide::fixture::soda_flavor);
  REQUIRE(objectClass.isValid());
  REQUIRE(flavor.isValid());
  REQUIRE(dimension.isValid());
  REQUIRE_NOTHROW(rti->publishObjectClassAttributes(
      objectClass, rti1516_2025::AttributeHandleSet{flavor}));

  auto const staleRegion =
      rti->createRegion(rti1516_2025::DimensionHandleSet{dimension});
  REQUIRE(staleRegion.isValid());
  REQUIRE_NOTHROW(rti->deleteRegion(staleRegion));
  REQUIRE_NOTHROW(rti->reserveObjectInstanceName(objectName));

  rti1516_2025::AttributeHandleSetRegionHandleSetPairVector const invalidPair{{
      rti1516_2025::AttributeHandleSet{flavor},
      rti1516_2025::RegionHandleSet{staleRegion},
  }};
  REQUIRE_THROWS_AS(
      rti->registerObjectInstanceWithRegions(objectClass, invalidPair, objectName),
      rti1516_2025::InvalidRegion);
  REQUIRE_THROWS_AS(
      rti->getObjectInstanceHandle(objectName),
      rti1516_2025::ObjectInstanceNotKnown);

  // The failed registration must leave the reservation available and the
  // instance name reusable; a valid retry must register exactly once.
  REQUIRE_NOTHROW(rti->releaseObjectInstanceName(objectName));
  REQUIRE_NOTHROW(rti->reserveObjectInstanceName(objectName));
  rti1516_2025::AttributeHandleSetRegionHandleSetPairVector const defaultRegionPair{{
      rti1516_2025::AttributeHandleSet{flavor},
      rti1516_2025::RegionHandleSet{},
  }};
  auto const objectInstance = rti->registerObjectInstanceWithRegions(
      objectClass, defaultRegionPair, objectName);
  REQUIRE(objectInstance.isValid());
  REQUIRE(rti->getObjectInstanceHandle(objectName) == objectInstance);

  REQUIRE_NOTHROW(rti->resignFederationExecution(NO_ACTION));
  REQUIRE_NOTHROW(rti->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(rti->disconnect());
}

#endif
#endif
