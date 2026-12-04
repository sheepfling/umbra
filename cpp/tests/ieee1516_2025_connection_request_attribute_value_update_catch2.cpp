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
#include <catch2/internal/catch_test_failure_exception.hpp>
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
    "RTIambassador routes process Request Attribute Value Update through the official Provide callback",
    "[integration][foundation][object-management][callbacks][callback-controls][transport][process-boundary][public-endpoint][rti.service.request-attribute-value-update][federate.callback.provide-attribute-value-update]") {
  auto runScenario = [](CallbackModel callbackModel) {
    constexpr double callbackWaitSeconds = 2.0;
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

      void turnUpdatesOnForObjectInstance(
          rti1516_2025::ObjectInstanceHandle const&,
          rti1516_2025::AttributeHandleSet const&) override {
        ++turnUpdatesOnCount;
      }

      void turnUpdatesOnForObjectInstance(
          rti1516_2025::ObjectInstanceHandle const&,
          rti1516_2025::AttributeHandleSet const&,
          std::wstring const&) override {
        ++turnUpdatesOnCount;
      }

      void provideAttributeValueUpdate(
          rti1516_2025::ObjectInstanceHandle const& objectInstance,
          rti1516_2025::AttributeHandleSet const& attributes,
          rti1516_2025::VariableLengthData const& userSuppliedTag) override {
        provided = true;
        providedObjectInstance = objectInstance;
        providedAttributeCount = attributes.size();
        providedTag.clear();
        if (userSuppliedTag.size() != 0U) {
          auto const* first = static_cast<std::uint8_t const*>(
              userSuppliedTag.data());
          providedTag.assign(first, first + userSuppliedTag.size());
        }
      }

      void reflectAttributeValues(
          rti1516_2025::ObjectInstanceHandle const& objectInstance,
          rti1516_2025::AttributeHandleValueMap const& attributeValues,
          rti1516_2025::VariableLengthData const& userSuppliedTag,
          rti1516_2025::TransportationTypeHandle const&,
          rti1516_2025::FederateHandle const&,
          rti1516_2025::RegionHandleSet const*) override {
        reflected = true;
        reflectedObjectInstance = objectInstance;
        reflectedAttributeCount = attributeValues.size();
        reflectedValue.clear();
        reflectedTag.clear();
        if (userSuppliedTag.size() != 0U) {
          auto const* first = static_cast<std::uint8_t const*>(
              userSuppliedTag.data());
          reflectedTag.assign(first, first + userSuppliedTag.size());
        }
        if (!attributeValues.empty()) {
          auto const& value = attributeValues.begin()->second;
          if (value.size() != 0U) {
            auto const* first = static_cast<std::uint8_t const*>(value.data());
            reflectedValue.assign(first, first + value.size());
          }
        }
      }

      bool discovered = false;
      rti1516_2025::ObjectInstanceHandle discoveredObjectInstance;
      rti1516_2025::ObjectClassHandle discoveredObjectClass;
      std::wstring discoveredObjectInstanceName;
      rti1516_2025::FederateHandle discoveredProducingFederate;
      std::size_t turnUpdatesOnCount = 0U;
      bool provided = false;
      rti1516_2025::ObjectInstanceHandle providedObjectInstance;
      std::size_t providedAttributeCount = 0U;
      std::vector<std::uint8_t> providedTag;
      bool reflected = false;
      rti1516_2025::ObjectInstanceHandle reflectedObjectInstance;
      std::size_t reflectedAttributeCount = 0U;
      std::vector<std::uint8_t> reflectedValue;
      std::vector<std::uint8_t> reflectedTag;
    } providerFederate, requesterFederate;

    auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
    REQUIRE(listener);
    auto const port = listener->address().port;
    REQUIRE(port != 0U);

    constexpr wchar_t const* federationNameWide =
        L"public-process-attribute-provide-execution";
    constexpr wchar_t const* objectClassNameWide = L"HLAobjectRoot.Employee";
    constexpr char const* objectClassName = "HLAobjectRoot.Employee";
    constexpr wchar_t const* attributeNameWide = L"Name";
    constexpr char const* attributeName = "Name";
    std::atomic_uint64_t expectedObjectClass{0U};
    std::atomic_uint64_t expectedAttribute{0U};
    std::atomic_uint64_t expectedObjectInstance{0U};
    std::atomic_uint64_t expectedProviderFederate{0U};
    std::atomic_uint64_t expectedRequesterFederate{0U};
    std::atomic_uint64_t recipientCount{
        std::numeric_limits<std::uint32_t>::max()};
    std::atomic_uint64_t updateRecipientCount{
        std::numeric_limits<std::uint32_t>::max()};
    std::exception_ptr serverError;
    std::thread server([&] {
      try {
        EmbeddedFederationRegistry registry;
        auto service = umbra::test::makePreparedProcessFederationService<ProcessFederationService>(
            registry,
            composedProcessDefinition(),
            ProcessFederationServiceOptions{callbackModel == HLA_IMMEDIATE});
        auto providerConnection = listener->accept(
            nullptr,
            {"public-process-attribute-provide-server", 0x9911U},
            [](std::wstring) {},
            [](std::wstring) { return false; });
        ProcessTransportSession provider(providerConnection);
        auto providerBaseHandler = service.handlerFor(provider);
        auto providerHandler = [&](TransportServiceMessage const& request) {
          auto response = providerBaseHandler(request);
          if (request.operation ==
                  TransportServiceOperation::join_federation_execution &&
              response.status == TransportServiceStatus::ok) {
            auto const join = umbra::detail::decodeProcessFederationJoinResult(
                response.payload);
            expectedProviderFederate.store(
                join.federateId, std::memory_order_release);
          }
          if (request.operation ==
                  TransportServiceOperation::register_object_instance &&
              response.status == TransportServiceStatus::ok) {
            auto const registration =
                umbra::detail::decodeProcessFederationRegisterObjectInstanceResult(
                    response.payload);
            expectedObjectInstance.store(
                registration.objectInstanceHandle,
                std::memory_order_release);
          }
          if (request.operation ==
                  TransportServiceOperation::update_attribute_values &&
              response.status == TransportServiceStatus::ok) {
            updateRecipientCount.store(
                umbra::detail::decodeProcessFederationUpdateAttributeValuesResult(
                    response.payload)
                    .recipientCount,
                std::memory_order_release);
          }
          return response;
        };
        auto serveExpected = [&](ProcessTransportSession& session,
                                 auto const& handler,
                                 TransportServiceOperation operation,
                                 char const* description) {
          for (;;) {
            bool expectedOperationServed = false;
            if (!umbra::test::servePrimaryProcessRequest(
                    session, handler,
                    [&](TransportServiceMessage const& request) {
                      if (request.operation == TransportServiceOperation::
                                                   acknowledge_push_attribute_update) {
                        auto response = handler(request);
                        if (response.status != TransportServiceStatus::ok) {
                          throw std::runtime_error(
                              "The public process Provide server rejected a pushed attribute acknowledgement.");
                        }
                        expectedOperationServed =
                            operation == TransportServiceOperation::
                                             acknowledge_push_attribute_update;
                        return response;
                      }
                      // HLA_IMMEDIATE's periodic process pump may issue an
                      // empty receive-order poll between scripted services.
                      // Serve that sideband without consuming the next expected
                      // public operation; a returned callback is still routed
                      // through the real client and FederateAmbassador.
                      if (callbackModel == HLA_IMMEDIATE &&
                          operation !=
                              TransportServiceOperation::receive_interaction &&
                          request.operation ==
                              TransportServiceOperation::receive_interaction) {
                        auto response = handler(request);
                        if (response.status != TransportServiceStatus::ok) {
                          throw std::runtime_error(
                              "The public process Provide server rejected an immediate callback poll.");
                        }
                        return response;
                      }
                      if (request.operation != operation) {
                        throw std::runtime_error(
                            std::string(description) +
                            " Received process operation " +
                            std::to_string(static_cast<unsigned int>(
                                request.operation)) +
                            ".");
                      }
                      expectedOperationServed = true;
                      return handler(request);
                    })) {
              throw std::runtime_error(description);
            }
            if (expectedOperationServed) {
              return;
            }
          }
        };

        serveExpected(
            provider,
            providerHandler,
            TransportServiceOperation::create_federation_execution,
            "The public process Provide server lost Create.");
        auto const objectClass = registry.objectClassHandleFor(
            federationNameWide, objectClassName);
        auto const attribute = registry.attributeHandleFor(
            federationNameWide, objectClassName, attributeName);
        if (!objectClass || !attribute) {
          throw std::runtime_error(
              "The public process Provide server could not resolve its FOM handles.");
        }
        expectedObjectClass.store(*objectClass, std::memory_order_release);
        expectedAttribute.store(*attribute, std::memory_order_release);
        serveExpected(
            provider,
            providerHandler,
            TransportServiceOperation::join_federation_execution,
            "The public process Provide server lost provider Join.");

        auto requesterConnection = listener->accept(
            nullptr,
            {"public-process-attribute-provide-server", 0x9912U},
            [](std::wstring) {},
            [](std::wstring) { return false; });
        ProcessTransportSession requester(requesterConnection);
        auto requesterBaseHandler = service.handlerFor(requester);
        auto requesterHandler = [&](TransportServiceMessage const& request) {
          auto response = requesterBaseHandler(request);
          if (request.operation ==
                  TransportServiceOperation::join_federation_execution &&
              response.status == TransportServiceStatus::ok) {
            auto const join = umbra::detail::decodeProcessFederationJoinResult(
                response.payload);
            expectedRequesterFederate.store(
                join.federateId, std::memory_order_release);
          }
          if (request.operation ==
                  TransportServiceOperation::request_attribute_value_update &&
              response.status == TransportServiceStatus::ok) {
            recipientCount.store(
                umbra::detail::decodeProcessFederationRequestAttributeValueUpdateResult(
                    response.payload)
                    .recipientCount,
                std::memory_order_release);
          }
          return response;
        };
        serveExpected(
            requester,
            requesterHandler,
            TransportServiceOperation::join_federation_execution,
            "The public process Provide server lost requester Join.");

        auto const providerMember = registry.memberByName(
            federationNameWide, L"public-process-attribute-provide-provider");
        auto const requesterMember = registry.memberByName(
            federationNameWide, L"public-process-attribute-provide-requester");
        if (!providerMember || !requesterMember ||
            registry.setObjectClassAttributePublication(
                federationNameWide,
                providerMember->id,
                *objectClass,
                std::set<std::uint64_t>{*attribute},
                true) !=
                umbra::detail::ObjectClassAttributeDeclarationStatus::applied ||
            registry.setObjectClassAttributeSubscription(
                federationNameWide,
                requesterMember->id,
                *objectClass,
                std::set<std::uint64_t>{*attribute},
                true) !=
                umbra::detail::ObjectClassAttributeDeclarationStatus::applied) {
          throw std::runtime_error(
              "The public process Provide declarations were rejected.");
        }
        serveExpected(
            provider,
            providerHandler,
            TransportServiceOperation::get_object_class_handle,
            "The public process Provide server lost provider object-class lookup.");
        serveExpected(
            provider,
            providerHandler,
            TransportServiceOperation::get_attribute_handle,
            "The public process Provide server lost provider attribute lookup.");
        serveExpected(
            requester,
            requesterHandler,
            TransportServiceOperation::get_object_class_handle,
            "The public process Provide server lost requester object-class lookup.");
        serveExpected(
            requester,
            requesterHandler,
            TransportServiceOperation::get_attribute_handle,
            "The public process Provide server lost requester attribute lookup.");
        serveExpected(
            provider,
            providerHandler,
            TransportServiceOperation::publish_object_class_attributes,
            "The public process Provide server lost Publish.");
        serveExpected(
            provider,
            providerHandler,
            TransportServiceOperation::register_object_instance,
            "The public process Provide server lost Register.");
        // RestaurantFOM's default relevance-advisory switch queues one
        // owner-side advisory when discovery is planned.  Consume that
        // independent callback before the explicit AVU request so the
        // provider receive fence observes the Provide callback next.
        if (callbackModel == HLA_IMMEDIATE) {
          serveExpected(
              provider,
              providerHandler,
              TransportServiceOperation::get_object_class_handle,
              "The public process Provide server lost its initial advisory flush.");
        } else {
          serveExpected(
              provider,
              providerHandler,
              TransportServiceOperation::receive_interaction,
              "The public process Provide server lost its initial advisory Receive.");
        }
        if (callbackModel == HLA_IMMEDIATE) {
          serveExpected(
              requester,
              requesterHandler,
              TransportServiceOperation::get_object_class_handle,
              "The public process Provide server lost immediate discovery flush.");
        } else {
          serveExpected(
              requester,
              requesterHandler,
              TransportServiceOperation::receive_interaction,
              "The public process Provide server lost discovery Receive.");
        }
        serveExpected(
            requester,
            requesterHandler,
            TransportServiceOperation::request_attribute_value_update,
            "The public process Provide server lost Request Attribute Value Update.");
        if (callbackModel == HLA_IMMEDIATE) {
          serveExpected(
              provider,
              providerHandler,
              TransportServiceOperation::get_object_class_handle,
              "The public process Provide server lost immediate callback flush.");
        } else {
          serveExpected(
              provider,
              providerHandler,
              TransportServiceOperation::receive_interaction,
              "The public process Provide server lost Provide Receive.");
        }
        serveExpected(
            provider,
            providerHandler,
            TransportServiceOperation::update_attribute_values,
            "The public process Provide server lost provider Update.");
        if (callbackModel == HLA_IMMEDIATE) {
          serveExpected(
              requester,
              requesterHandler,
              TransportServiceOperation::get_object_class_handle,
              "The public process Provide server lost immediate reflection flush.");
        } else {
          serveExpected(
              requester,
              requesterHandler,
              TransportServiceOperation::receive_interaction,
              "The public process Provide server lost reflection Receive.");
        }
        // Each session must make independent progress during teardown. An
        // immediate reflection can complete with or without a pushed-update
        // acknowledgement, and that acknowledgement can arrive before or
        // after the lookup fence. Waiting for one unconditionally blocks the
        // provider's resignation when there is no such message.
        std::exception_ptr requesterServerError;
        std::thread requesterServer([&] {
          try {
            serveExpected(
                requester, requesterHandler,
                TransportServiceOperation::resign_federation_execution,
                "The public process Provide server lost requester Resign.");
          } catch (...) {
            requesterServerError = std::current_exception();
            providerConnection->close();
          }
        });
        try {
          serveExpected(
              provider, providerHandler,
              TransportServiceOperation::resign_federation_execution,
              "The public process Provide server lost provider Resign.");
        } catch (...) {
          requesterConnection->close();
          requesterServer.join();
          throw;
        }
        requesterServer.join();
        if (requesterServerError) {
          std::rethrow_exception(requesterServerError);
        }
        umbra::test::serveProcessSessionTermination(
            provider, providerBaseHandler,
            "The ieee1516-2025-connection-request-attribute-value-update-catch2 test lost session termination.");
        umbra::test::serveProcessSessionTermination(
            requester, requesterBaseHandler,
            "The ieee1516-2025-connection-request-attribute-value-update-catch2 test lost session termination.");
        service.detach(provider);
        service.detach(requester);
        providerConnection->close();
        requesterConnection->close();
      } catch (...) {
        serverError = std::current_exception();
      }
    });

    auto providerRti = makeRti();
    auto requesterRti = makeRti();
    auto configuration = RtiConfiguration::createConfiguration()
                             .withConfigurationName(
                                 L"public-process-attribute-provide-client")
                             .withRtiAddress(
                                 L"tcp://127.0.0.1:" + std::to_wstring(port));
    std::exception_ptr clientError;
    std::string clientStage = "connect and request lifecycle";
    bool providerJoined = false;
    bool requesterJoined = false;
    try {
      auto const providerConnectionResult =
          providerRti->connect(providerFederate, callbackModel, configuration);
      REQUIRE(providerConnectionResult.addressUsed);
      clientStage = "provider Create";
      providerRti->createFederationExecution(
          federationNameWide, L"server-owned-fom.xml");
      clientStage = "provider Join";
      providerRti->joinFederationExecution(
          L"public-process-attribute-provide-provider",
          L"public-process-attribute-provide-type",
          federationNameWide);
      providerJoined = true;

      clientStage = "requester Connect";
      auto const requesterConnectionResult =
          requesterRti->connect(requesterFederate, callbackModel, configuration);
      REQUIRE(requesterConnectionResult.addressUsed);
      clientStage = "requester Join";
      requesterRti->joinFederationExecution(
          L"public-process-attribute-provide-requester",
          L"public-process-attribute-provide-type",
          federationNameWide);
      requesterJoined = true;

      auto const providerObjectClass =
          providerRti->getObjectClassHandle(objectClassNameWide);
      auto const providerAttribute =
          providerRti->getAttributeHandle(providerObjectClass, attributeNameWide);
      auto const requesterObjectClass =
          requesterRti->getObjectClassHandle(objectClassNameWide);
      auto const requesterAttribute =
          requesterRti->getAttributeHandle(requesterObjectClass, attributeNameWide);
      REQUIRE(providerObjectClass.toString() ==
              L"ObjectClassHandle(" +
                  std::to_wstring(expectedObjectClass.load(
                      std::memory_order_acquire)) +
                  L")");
      REQUIRE(providerAttribute ==
              rti1516_2025::umbra_binding_detail::makeAttributeHandle(
                  expectedAttribute.load(std::memory_order_acquire)));
      REQUIRE(requesterObjectClass == providerObjectClass);
      REQUIRE(requesterAttribute == providerAttribute);

      rti1516_2025::AttributeHandleSet publishedAttributes;
      publishedAttributes.insert(providerAttribute);
      providerRti->publishObjectClassAttributes(
          providerObjectClass, publishedAttributes);
      auto const objectInstance =
          providerRti->registerObjectInstance(providerObjectClass);
      REQUIRE(objectInstance.isValid());

      // Drain the owner-side initial Attribute Relevance Advisory generated
      // by the RestaurantFOM subscription before requesting the provider's
      // current attribute values.
      if (callbackModel == HLA_IMMEDIATE) {
        static_cast<void>(
            providerRti->getObjectClassHandle(objectClassNameWide));
      } else {
        static_cast<void>(providerRti->evokeCallback(callbackWaitSeconds));
        REQUIRE(providerFederate.turnUpdatesOnCount == 1U);
      }
      if (callbackModel == HLA_IMMEDIATE) {
        static_cast<void>(
            requesterRti->getObjectClassHandle(objectClassNameWide));
      } else {
        static_cast<void>(requesterRti->evokeCallback(callbackWaitSeconds));
      }
      REQUIRE(requesterFederate.discovered);
      REQUIRE(requesterFederate.discoveredObjectInstance == objectInstance);
      REQUIRE(requesterFederate.discoveredObjectClass == requesterObjectClass);

      rti1516_2025::AttributeHandleSet requestedAttributes;
      requestedAttributes.insert(requesterAttribute);
      std::array<std::uint8_t, 3U> encodedTag{0x41U, 0x56U, 0x55U};
      VariableLengthData userSuppliedTag(encodedTag.data(), encodedTag.size());
      REQUIRE_NOTHROW(requesterRti->requestAttributeValueUpdate(
          objectInstance, requestedAttributes, userSuppliedTag));

      if (callbackModel == HLA_IMMEDIATE) {
        static_cast<void>(
            providerRti->getObjectClassHandle(objectClassNameWide));
      } else {
        static_cast<void>(providerRti->evokeCallback(callbackWaitSeconds));
      }
      REQUIRE(providerFederate.provided);
      REQUIRE(providerFederate.providedObjectInstance == objectInstance);
      REQUIRE(providerFederate.providedAttributeCount == 1U);
      REQUIRE(providerFederate.providedTag ==
              std::vector<std::uint8_t>{0x41U, 0x56U, 0x55U});

      std::array<std::uint8_t, 3U> encodedValue{0x52U, 0x45U, 0x53U};
      std::array<std::uint8_t, 3U> responseTag{0x52U, 0x53U, 0x50U};
      rti1516_2025::AttributeHandleValueMap responseValues;
      responseValues.emplace(
          providerAttribute,
          VariableLengthData(encodedValue.data(), encodedValue.size()));
      VariableLengthData responseUserTag(
          responseTag.data(), responseTag.size());
      REQUIRE_NOTHROW(providerRti->updateAttributeValues(
          objectInstance, responseValues, responseUserTag));
      if (callbackModel == HLA_IMMEDIATE) {
        static_cast<void>(
            requesterRti->getObjectClassHandle(objectClassNameWide));
      } else {
        static_cast<void>(requesterRti->evokeCallback(callbackWaitSeconds));
      }
      REQUIRE(requesterFederate.reflected);
      REQUIRE(requesterFederate.reflectedObjectInstance == objectInstance);
      REQUIRE(requesterFederate.reflectedAttributeCount == 1U);
      REQUIRE(requesterFederate.reflectedValue ==
              std::vector<std::uint8_t>{0x52U, 0x45U, 0x53U});
      auto const expectedReflectedTag =
          std::vector<std::uint8_t>{0x52U, 0x53U, 0x50U};
      if (requesterFederate.reflectedTag != expectedReflectedTag) {
        auto describeBytes = [](std::vector<std::uint8_t> const& bytes) {
          std::string description;
          for (std::size_t index = 0U; index < bytes.size(); ++index) {
            if (index != 0U) {
              description += ' ';
            }
            description += std::to_string(
                static_cast<unsigned int>(bytes[index]));
          }
          return description.empty() ? std::string("<empty>") : description;
        };
        throw std::runtime_error(
            "The process Provide reflection tag was [" +
            describeBytes(requesterFederate.reflectedTag) +
            "] instead of [" + describeBytes(expectedReflectedTag) + "].");
      }
      REQUIRE(requesterFederate.reflectedTag ==
              expectedReflectedTag);

      clientStage = "provider resignation";
      providerRti->resignFederationExecution(DELETE_OBJECTS);
      providerJoined = false;
      clientStage = "requester resignation";
      requesterRti->resignFederationExecution(NO_ACTION);
      requesterJoined = false;
      clientStage = "client disconnect";
      providerRti->disconnect();
      requesterRti->disconnect();
    } catch (Catch::TestFailureException const&) {
      clientError = std::current_exception();
    } catch (...) {
      clientError = std::current_exception();
    }
    if (clientError) {
      // No additional scripted service is legal after an assertion failure.
      providerRti.reset();
      requesterRti.reset();
    }
    listener->close();
    if (server.joinable()) {
      server.join();
    }
    if (clientError) {
      try {
        std::rethrow_exception(clientError);
      } catch (Catch::TestFailureException const&) {
        throw std::runtime_error(
            "A Catch assertion failed during " + clientStage + ".");
      } catch (rti1516_2025::Exception const& error) {
        auto describeException = [](std::wstring const& value) {
          std::string description;
          for (auto const character : value) {
            description.push_back(
                character < 128 ? static_cast<char>(character) : '?');
          }
          return description;
        };
        throw std::runtime_error(
            "The process Provide client threw " +
            describeException(error.name()) + " during " + clientStage +
            ": " + describeException(error.what()));
      } catch (std::exception const& error) {
        throw std::runtime_error(
            "The process Provide client failed during " + clientStage +
            ": " + error.what());
      } catch (...) {
        throw std::runtime_error(
            "The process Provide client failed with a non-standard exception during " +
            clientStage + ".");
      }
    }
    if (serverError) {
      try {
        std::rethrow_exception(serverError);
      } catch (std::exception const& error) {
        FAIL_CHECK("The public process Provide server failed: " << error.what());
      } catch (...) {
        FAIL_CHECK("The public process Provide server failed with a non-standard exception.");
      }
    }
    REQUIRE(recipientCount.load(std::memory_order_acquire) == 1U);
    REQUIRE(updateRecipientCount.load(std::memory_order_acquire) == 1U);
    REQUIRE(expectedObjectInstance.load(std::memory_order_acquire) != 0U);
    REQUIRE(expectedProviderFederate.load(std::memory_order_acquire) != 0U);
    REQUIRE(expectedRequesterFederate.load(std::memory_order_acquire) != 0U);
    REQUIRE_FALSE(providerJoined);
    REQUIRE_FALSE(requesterJoined);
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
