#include "internal/federation/federation_registry.hpp"
#include "internal/federation/federation_registry_mom_report_types.hpp"
#include "internal/federation/federation_management_coordinator.hpp"
#include "internal/federation/process_federation_callback_bridge.hpp"
#include "internal/federation/process_federation_client.hpp"
#include "internal/federation/process_federation_service.hpp"
#include "internal/federation/process_federation_service_host.hpp"
#include "internal/federation/transport_protocol.hpp"
#include "process_federation_service_probe_time_management.hpp"
#include "process_federation_service_client_probe.hpp"
#include "process_federation_service_runtime_probe.hpp"
#include "process_tls_encryption_only_fixture.hpp"
#include "process_public_service_fixture.hpp"
#include "support/private_rid_test_files.hpp"
#include "internal/fom/libxml2_fom_composer.hpp"
#include "internal/fom/libxml2_fom_validator.hpp"
#include "internal/handles/federate_handle.hpp"
#include "internal/handles/interaction_class_handle.hpp"
#include "internal/handles/transportation_type_handle.hpp"
#include "internal/time/reference_time_selection.hpp"

#include <RTI/RTI1516.h>
#include <RTI/NullFederateAmbassador.h>
#include <RTI/time/HLAinteger64Interval.h>
#include <RTI/time/HLAinteger64Time.h>

#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <fstream>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace {

using umbra::detail::EmbeddedFederationRegistry;
using umbra::detail::FederationDefinition;
using umbra::detail::FederationManagementCoordinator;
using umbra::detail::FederationManagementResources;
using umbra::detail::FederationRegistryStatus;
using umbra::detail::FederateLostReportStatus;
using umbra::detail::FomCompositionStatus;
using umbra::detail::FomModuleKind;
using umbra::detail::FomValidationStatus;
using umbra::detail::InteractionClassDeclarationStatus;
using umbra::detail::LibXml2FomModuleComposer;
using umbra::detail::LibXml2FomValidator;
using umbra::detail::PrevalidatedFomModule;
using umbra::detail::ProcessFederationClient;
using umbra::detail::ProcessFederationService;
using umbra::detail::ProcessFederationServiceHost;
using umbra::detail::ProcessFederationServiceOptions;
using umbra::detail::ProcessTransportAddress;
using umbra::detail::ProcessTransportConnection;
using umbra::detail::ProcessTransportListener;
using umbra::detail::ProcessTransportServiceDispatcher;
using umbra::detail::ProcessTransportSession;
using umbra::detail::ReferenceLogicalTimeSelector;
using umbra::detail::TransportServiceMessage;
using umbra::detail::TransportServiceMessageKind;
using umbra::detail::TransportServiceOperation;
using umbra::detail::TransportServiceStatus;
using umbra::detail::decodeProcessFederationRegisterObjectInstanceResult;

void sendResponseForReceivedRequest(
    ProcessTransportSession& session,
    TransportServiceMessage const& request,
    ProcessTransportServiceDispatcher::Handler const& handler) {
  if (request.kind != TransportServiceMessageKind::request ||
      request.requestId == 0U || !handler) {
    throw std::runtime_error(
        "The process probe received an invalid initial service request.");
  }
  auto const response = handler(request);
  if (response.kind != TransportServiceMessageKind::response ||
      response.requestId != request.requestId ||
      response.operation != request.operation || !session.send(response)) {
    throw std::runtime_error(
        "The process probe could not answer its initial service request.");
  }
}

class ProbeFederateAmbassador final : public rti1516_2025::NullFederateAmbassador {
 public:
  void receiveInteraction(
      rti1516_2025::InteractionClassHandle const& interactionClass,
      rti1516_2025::ParameterHandleValueMap const& parameterValues,
      rti1516_2025::VariableLengthData const& userSuppliedTag,
      rti1516_2025::TransportationTypeHandle const& transportationType,
      rti1516_2025::FederateHandle const& producingFederate,
      rti1516_2025::RegionHandleSet const* optionalSentRegions) override {
    received = true;
    interactionClassHandle = interactionClass;
    transportationTypeHandle = transportationType;
    producingFederateHandle = producingFederate;
    parameterCount = parameterValues.size();
    hasOptionalSentRegions = optionalSentRegions != nullptr;
    tag.clear();
    if (userSuppliedTag.size() != 0U) {
      auto const* first = static_cast<std::uint8_t const*>(userSuppliedTag.data());
      tag.assign(first, first + userSuppliedTag.size());
    }
  }

  bool received = false;
  rti1516_2025::InteractionClassHandle interactionClassHandle;
  rti1516_2025::TransportationTypeHandle transportationTypeHandle;
  rti1516_2025::FederateHandle producingFederateHandle;
  std::size_t parameterCount = 0U;
  bool hasOptionalSentRegions = false;
  std::vector<std::uint8_t> tag;
};

std::filesystem::path resourcePath(std::filesystem::path const& relative) {
  return std::filesystem::path(UMBRA_SOURCE_DIRECTORY) /
      "third_party" / "ieee1516.2-2025" / "resources" / relative;
}

PrevalidatedFomModule validatedModule(
    std::filesystem::path const& source,
    FomModuleKind kind,
    std::wstring designator) {
  LibXml2FomValidator validator;
  auto result = validator.validate({
      source,
      resourcePath("schemas/IEEE1516-DIF-2025.xsd"),
      kind,
      std::move(designator),
      L"IEEE1516-DIF-2025.xsd",
  });
  if (result.status != FomValidationStatus::valid || !result.module) {
    throw std::runtime_error("The process probe FOM did not validate.");
  }
  return *result.module;
}

std::filesystem::path restaurantFomForProcessTest(
    std::filesystem::path const& directory) {
  // IEEE 1516.2-2025 §4.11 requires NA for the Capability column in a FOM.
  // Keep the bundled example byte-for-byte intact and adapt only its legacy
  // synchronization-point values in a per-process test copy.
  std::ifstream input(
      resourcePath("examples/RestaurantFOMmodule-2025.xml"),
      std::ios::binary);
  if (!input) {
    throw std::runtime_error(
        "The process probe could not open its Restaurant FOM source.");
  }
  std::ostringstream contents;
  contents << input.rdbuf();
  std::string xml = contents.str();
  for (std::string const capability : {"Achieve", "RegisterAchieve"}) {
    std::string const source = "<capability>" + capability + "</capability>";
    std::size_t position = xml.find(source);
    while (position != std::string::npos) {
      xml.replace(position, source.size(), "<capability>NA</capability>");
      position = xml.find(source, position + 1U);
    }
  }
  auto const uniqueSuffix = std::to_string(
      std::chrono::steady_clock::now().time_since_epoch().count());
  auto const path = directory /
      ("RestaurantFOMmodule-2025-capability-na-" + uniqueSuffix + ".xml");
  std::ofstream output(path, std::ios::binary | std::ios::trunc);
  if (!output || !(output << xml)) {
    throw std::runtime_error(
        "The process probe could not write its conformant Restaurant FOM copy.");
  }
  return path;
}

FederationDefinition composedRestaurantDefinition(
    std::filesystem::path const& directory) {
  std::vector<PrevalidatedFomModule> modules{
      validatedModule(
          resourcePath("mim/HLAstandardMIM-2025.xml"),
          FomModuleKind::mim,
          L"urn:umbra:test:process-probe-mim"),
      validatedModule(
          restaurantFomForProcessTest(directory),
          FomModuleKind::fom,
          L"urn:umbra:test:process-probe-restaurant"),
  };
  LibXml2FomModuleComposer composer(
      resourcePath("schemas/IEEE1516-FDD-2025.xsd"));
  auto result = composer.compose(modules);
  if (result.status != FomCompositionStatus::valid ||
      !result.catalog || !result.fdd) {
    throw std::runtime_error(
        "The process probe FOM did not compose: " + result.diagnostics);
  }
  return {
      std::move(result.modules),
      L"HLAinteger64Time",
      std::move(result.catalog),
      std::move(result.fdd),
  };
}

FederationDefinition composedPortableTckDefinition() {
  auto const tckFom = std::filesystem::path(UMBRA_SOURCE_DIRECTORY) /
      "packages" / "hla-rti-cpp-tck" / "fom" / "p0-tck.xml";
  std::vector<PrevalidatedFomModule> modules{
      validatedModule(
          resourcePath("mim/HLAstandardMIM-2025.xml"),
          FomModuleKind::mim,
          L"urn:umbra:test:portable-tck-mim"),
      validatedModule(
          tckFom,
          FomModuleKind::fom,
          L"urn:umbra:test:portable-tck-fom"),
  };
  LibXml2FomModuleComposer composer(
      resourcePath("schemas/IEEE1516-FDD-2025.xsd"));
  auto result = composer.compose(modules);
  if (result.status != FomCompositionStatus::valid ||
      !result.catalog || !result.fdd) {
    throw std::runtime_error(
        "The portable TCK FOM did not compose: " + result.diagnostics);
  }
  return {
      std::move(result.modules),
      L"HLAinteger64Time",
      std::move(result.catalog),
      std::move(result.fdd),
  };
}

// The process endpoint owns the registry, but FOM validation/composition
// remains a standards-derived service rather than transport behavior. Keep
// the coordinator's dependencies alive alongside the service so an
// additional-FOM Join follows the same 2025 path as the embedded profile.
struct ProcessFomPreparationContext final {
  LibXml2FomValidator validator;
  LibXml2FomModuleComposer composer;
  ReferenceLogicalTimeSelector timeSelector;
  FederationManagementCoordinator coordinator;

  ProcessFomPreparationContext()
      : composer(resourcePath("schemas/IEEE1516-FDD-2025.xsd")),
        coordinator(
            validator,
            composer,
            timeSelector,
            FederationManagementResources{
                resourcePath("mim/HLAstandardMIM-2025.xml"),
                resourcePath("schemas/IEEE1516-DIF-2025.xsd"),
                std::nullopt}) {}
};

ProcessFederationServiceOptions makeProcessServiceOptions(
    ProcessFomPreparationContext& fomContext) {
  ProcessFederationServiceOptions options;
  options.pushReceiveOrderEvents = true;
  options.createFomPreparation =
      [&fomContext](std::vector<std::wstring> const& fomModules,
                    std::optional<std::wstring> const& mimModule,
                    std::wstring const& logicalTimeImplementationName)
      -> std::optional<FederationDefinition> {
    auto prepared = fomContext.coordinator.prepareCreate(
        fomModules,
        mimModule,
        logicalTimeImplementationName);
    if (!prepared.accepted()) {
      std::fprintf(
          stderr,
          "Umbra process test coordinator rejected FOM creation (status=%u): %s\n",
          static_cast<unsigned int>(prepared.status),
          prepared.diagnostics.c_str());
      return std::nullopt;
    }
    return std::move(prepared.definition);
  };
  options.additionalFomPreparation =
      [&fomContext](FederationDefinition const& existing,
                    std::vector<std::wstring> const& additionalModules)
      -> std::optional<FederationDefinition> {
    auto prepared = fomContext.coordinator.prepareAdditionalModules(
        existing,
        additionalModules);
    if (!prepared.accepted()) {
      return std::nullopt;
    }
    return std::move(prepared.definition);
  };
  return options;
}

void writeText(std::filesystem::path const& path, std::string const& text) {
  std::ofstream output(path, std::ios::binary | std::ios::trunc);
  if (!output) {
    throw std::runtime_error("The process probe could not write its status file.");
  }
  output << text;
  if (!output) {
    throw std::runtime_error("The process probe could not flush its status file.");
  }
}

template <typename Reader>
auto waitForFile(
    std::filesystem::path const& path,
    Reader&& reader) {
  auto const deadline = std::chrono::steady_clock::now() +
      std::chrono::seconds(30);
  while (std::chrono::steady_clock::now() < deadline) {
    if (std::filesystem::exists(path)) {
      try {
        return reader(path);
      } catch (std::exception const&) {
        // The writer may still be flushing a newly-created marker. Retry until
        // the bounded startup deadline rather than accepting a partial value.
      }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
  throw std::runtime_error("The process probe timed out waiting for a marker file.");
}

std::uint16_t readPort(std::filesystem::path const& path) {
  return waitForFile(path, [](std::filesystem::path const& marker) {
    std::ifstream input(marker, std::ios::binary);
    unsigned int port = 0U;
    input >> port;
    if (!input || port == 0U || port > 65535U) {
      throw std::runtime_error("The process probe port marker is invalid.");
    }
    return static_cast<std::uint16_t>(port);
  });
}

std::uint64_t readHandle(std::filesystem::path const& path) {
  return waitForFile(path, [](std::filesystem::path const& marker) {
    std::ifstream input(marker, std::ios::binary);
    std::uint64_t handle = 0U;
    input >> handle;
    if (!input || handle == 0U) {
      throw std::runtime_error("The process probe handle marker is invalid.");
    }
    return handle;
  });
}

void publishPortMarker(
    std::filesystem::path const& path,
    std::uint16_t port) {
  auto temporary = path;
  temporary += ".tmp";
  writeText(temporary, std::to_string(port));
  std::filesystem::rename(temporary, path);
}

std::string awaitProcessMarker(
    std::filesystem::path const& directory,
    std::string const& markerName,
    std::string const& errorRole,
    std::chrono::seconds timeout = std::chrono::seconds(15)) {
  auto const marker = directory / markerName;
  auto const errorMarker = directory / (errorRole + ".error");
  auto const deadline = std::chrono::steady_clock::now() + timeout;
  while (std::chrono::steady_clock::now() < deadline) {
    if (std::filesystem::exists(errorMarker)) {
      std::ifstream errorInput(errorMarker, std::ios::binary);
      std::string message{
          std::istreambuf_iterator<char>(errorInput),
          std::istreambuf_iterator<char>()};
      throw std::runtime_error(errorRole + " process failed: " + message);
    }
    if (std::filesystem::exists(marker)) {
      std::ifstream input(marker, std::ios::binary);
      std::string value{
          std::istreambuf_iterator<char>(input),
          std::istreambuf_iterator<char>()};
      if (!value.empty()) {
        return value;
      }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
  throw std::runtime_error("The process probe timed out waiting for " + markerName);
}

class AuthoritativeTsoArrivalAmbassador final
    : public rti1516_2025::NullFederateAmbassador {
 public:
  void timeRegulationEnabled(
      rti1516_2025::LogicalTime const&) override {
    regulationEnabled = true;
  }

  void timeConstrainedEnabled(
      rti1516_2025::LogicalTime const&) override {
    constrainedEnabled = true;
  }

  void discoverObjectInstance(
      rti1516_2025::ObjectInstanceHandle const& instance,
      rti1516_2025::ObjectClassHandle const& objectClass,
      std::wstring const&,
      rti1516_2025::FederateHandle const&) override {
    ++discoveries;
    discoveredInstance = instance;
    discoveredClass = objectClass;
    callbackOrder.push_back('D');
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
      rti1516_2025::MessageRetractionHandle const* retraction) override {
    ++interactions;
    timestampedInteractionClass = interactionClass;
    timestampedProducer = producingFederate;
    timestampedParameterCount = parameterValues.size();
    timestampedSentOrder = sentOrder;
    timestampedReceivedOrder = receivedOrder;
    timestampedRetractionIsValid =
        retraction != nullptr && retraction->isValid();
    if (parameterValues.size() == 1U) {
      auto const& parameterValue = parameterValues.begin()->second;
      auto const* parameterBytes =
          static_cast<unsigned char const*>(parameterValue.data());
      if (parameterBytes != nullptr) {
        timestampedParameterValue.assign(
            parameterBytes, parameterBytes + parameterValue.size());
      }
    }
    auto const* tagBytes =
        static_cast<unsigned char const*>(userSuppliedTag.data());
    if (tagBytes != nullptr) {
      timestampedTag.assign(tagBytes, tagBytes + userSuppliedTag.size());
    }
    callbackOrder.push_back('I');
    if (auto const* integerTime =
            dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
      interactionTime = integerTime->getTime();
      interactionTimes.push_back(integerTime->getTime());
    }
  }

  void receiveDirectedInteraction(
      rti1516_2025::InteractionClassHandle const& interactionClass,
      rti1516_2025::ObjectInstanceHandle const& objectInstance,
      rti1516_2025::ParameterHandleValueMap const& parameterValues,
      rti1516_2025::VariableLengthData const& userSuppliedTag,
      rti1516_2025::TransportationTypeHandle const&,
      rti1516_2025::FederateHandle const& producingFederate,
      rti1516_2025::LogicalTime const& time,
      rti1516_2025::OrderType sentOrder,
      rti1516_2025::OrderType receivedOrder,
      rti1516_2025::MessageRetractionHandle const* optionalRetraction) override {
    ++directedInteractions;
    directedInteractionClass = interactionClass;
    directedObjectInstance = objectInstance;
    directedParameterCount = parameterValues.size();
    directedProducer = producingFederate;
    directedSentOrderIsTimestamp = sentOrder == rti1516_2025::TIMESTAMP;
    directedReceivedOrderIsTimestamp = receivedOrder == rti1516_2025::TIMESTAMP;
    directedRetractionIsValid = optionalRetraction != nullptr &&
        optionalRetraction->isValid();
    if (auto const* integerTime =
            dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
      directedInteractionTime = integerTime->getTime();
    }
    auto const* tagBytes =
        static_cast<unsigned char const*>(userSuppliedTag.data());
    if (tagBytes != nullptr) {
      directedTag.assign(tagBytes, tagBytes + userSuppliedTag.size());
    }
    callbackOrder.push_back('I');
  }

  void receiveInteraction(
      rti1516_2025::InteractionClassHandle const& interactionClass,
      rti1516_2025::ParameterHandleValueMap const& parameterValues,
      rti1516_2025::VariableLengthData const& userSuppliedTag,
      rti1516_2025::TransportationTypeHandle const&,
      rti1516_2025::FederateHandle const& producingFederate,
      rti1516_2025::RegionHandleSet const*) override {
    ++receiveOrderInteractions;
    receiveOrderClass = interactionClass;
    receiveOrderProducer = producingFederate;
    if (parameterValues.size() == 1U) {
      auto const& parameterValue = parameterValues.begin()->second;
      auto const* parameterBytes =
          static_cast<unsigned char const*>(parameterValue.data());
      if (parameterBytes != nullptr) {
        receiveOrderParameterValue.assign(
            parameterBytes, parameterBytes + parameterValue.size());
      }
    }
    auto const* bytes = static_cast<unsigned char const*>(userSuppliedTag.data());
    if (bytes != nullptr) {
      receiveOrderTag.assign(bytes, bytes + userSuppliedTag.size());
    }
    callbackOrder.push_back('R');
  }

  void timeAdvanceGrant(rti1516_2025::LogicalTime const& time) override {
    ++grants;
    callbackOrder.push_back('G');
    if (auto const* integerTime =
            dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
      grantTime = integerTime->getTime();
    }
  }

  bool regulationEnabled = false;
  bool constrainedEnabled = false;
  std::size_t discoveries = 0U;
  rti1516_2025::ObjectInstanceHandle discoveredInstance;
  rti1516_2025::ObjectClassHandle discoveredClass;
  std::size_t interactions = 0U;
  rti1516_2025::InteractionClassHandle timestampedInteractionClass;
  rti1516_2025::FederateHandle timestampedProducer;
  std::size_t timestampedParameterCount = 0U;
  rti1516_2025::OrderType timestampedSentOrder = rti1516_2025::RECEIVE;
  rti1516_2025::OrderType timestampedReceivedOrder = rti1516_2025::RECEIVE;
  bool timestampedRetractionIsValid = false;
  std::vector<unsigned char> timestampedParameterValue;
  std::vector<unsigned char> timestampedTag;
  std::size_t receiveOrderInteractions = 0U;
  std::size_t grants = 0U;
  std::size_t directedInteractions = 0U;
  rti1516_2025::InteractionClassHandle directedInteractionClass;
  rti1516_2025::ObjectInstanceHandle directedObjectInstance;
  std::size_t directedParameterCount = 0U;
  rti1516_2025::FederateHandle directedProducer;
  bool directedSentOrderIsTimestamp = false;
  bool directedReceivedOrderIsTimestamp = false;
  bool directedRetractionIsValid = false;
  std::vector<unsigned char> directedTag;
  rti1516_2025::InteractionClassHandle receiveOrderClass;
  rti1516_2025::FederateHandle receiveOrderProducer;
  std::vector<unsigned char> receiveOrderParameterValue;
  std::vector<unsigned char> receiveOrderTag;
  std::int64_t interactionTime = -1;
  std::vector<std::int64_t> interactionTimes;
  std::int64_t directedInteractionTime = -1;
  std::int64_t grantTime = -1;
  std::vector<char> callbackOrder;
};

class AuthoritativeTsoAttributeArrivalAmbassador final
    : public rti1516_2025::NullFederateAmbassador {
 public:
  void timeRegulationEnabled(rti1516_2025::LogicalTime const&) override {
    regulationEnabled = true;
  }

  void timeConstrainedEnabled(rti1516_2025::LogicalTime const&) override {
    constrainedEnabled = true;
  }

  void discoverObjectInstance(
      rti1516_2025::ObjectInstanceHandle const& instance,
      rti1516_2025::ObjectClassHandle const& objectClass,
      std::wstring const&,
      rti1516_2025::FederateHandle const&) override {
    ++discoveries;
    discoveredInstance = instance;
    discoveredInstances.push_back(instance);
    discoveredClass = objectClass;
    callbackOrder.push_back('D');
  }

  void reflectAttributeValues(
      rti1516_2025::ObjectInstanceHandle const& instance,
      rti1516_2025::AttributeHandleValueMap const& values,
      rti1516_2025::VariableLengthData const& userSuppliedTag,
      rti1516_2025::TransportationTypeHandle const&,
      rti1516_2025::FederateHandle const& producingFederate,
      rti1516_2025::RegionHandleSet const*,
      rti1516_2025::LogicalTime const& time,
      rti1516_2025::OrderType sentOrderType,
      rti1516_2025::OrderType receivedOrderType,
      rti1516_2025::MessageRetractionHandle const* optionalRetraction) override {
    ++reflections;
    reflectedInstance = instance;
    reflectedProducer = producingFederate;
    reflectedSentOrder = sentOrderType;
    reflectedReceivedOrder = receivedOrderType;
    reflectedRetractionIsValid = optionalRetraction != nullptr &&
        optionalRetraction->isValid();
    if (values.size() == 1U) {
      reflectedAttribute = values.begin()->first;
      auto const& value = values.begin()->second;
      auto const* bytes = static_cast<unsigned char const*>(value.data());
      if (bytes != nullptr) {
        reflectedValue.assign(bytes, bytes + value.size());
      }
    }
    auto const* tagBytes =
        static_cast<unsigned char const*>(userSuppliedTag.data());
    if (tagBytes != nullptr) {
      reflectedTag.assign(tagBytes, tagBytes + userSuppliedTag.size());
    }
    if (auto const* integerTime =
            dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
      reflectedTime = integerTime->getTime();
    }
    callbackOrder.push_back('R');
  }

  void timeAdvanceGrant(rti1516_2025::LogicalTime const& time) override {
    ++grants;
    if (auto const* integerTime =
            dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
      grantTime = integerTime->getTime();
    }
    callbackOrder.push_back('G');
  }

  bool regulationEnabled = false;
  bool constrainedEnabled = false;
  std::size_t discoveries = 0U;
  std::size_t reflections = 0U;
  std::size_t grants = 0U;
  rti1516_2025::ObjectInstanceHandle discoveredInstance;
  std::vector<rti1516_2025::ObjectInstanceHandle> discoveredInstances;
  rti1516_2025::ObjectClassHandle discoveredClass;
  rti1516_2025::ObjectInstanceHandle reflectedInstance;
  rti1516_2025::AttributeHandle reflectedAttribute;
  rti1516_2025::FederateHandle reflectedProducer;
  rti1516_2025::OrderType reflectedSentOrder = rti1516_2025::RECEIVE;
  rti1516_2025::OrderType reflectedReceivedOrder = rti1516_2025::RECEIVE;
  bool reflectedRetractionIsValid = false;
  std::vector<unsigned char> reflectedValue;
  std::vector<unsigned char> reflectedTag;
  std::int64_t reflectedTime = -1;
  std::int64_t grantTime = -1;
  std::vector<char> callbackOrder;
};

class ClassAttributeResponseProviderAmbassador final
    : public rti1516_2025::NullFederateAmbassador {
 public:
  void timeRegulationEnabled(rti1516_2025::LogicalTime const&) override {
    regulationEnabled = true;
  }

  void provideAttributeValueUpdate(
      rti1516_2025::ObjectInstanceHandle const& instance,
      rti1516_2025::AttributeHandleSet const& attributes,
      rti1516_2025::VariableLengthData const& userSuppliedTag) override {
    providedInstances.push_back(instance);
    providedAttributeCounts.push_back(attributes.size());
    providedAttributes.push_back(
        attributes.empty() ? rti1516_2025::AttributeHandle{} : *attributes.begin());
    providedTags.emplace_back();
    auto const* tag = static_cast<std::uint8_t const*>(userSuppliedTag.data());
    if (tag != nullptr) {
      providedTags.back().assign(tag, tag + userSuppliedTag.size());
    }
  }

  void timeAdvanceGrant(rti1516_2025::LogicalTime const& time) override {
    ++grants;
    if (auto const* integerTime =
            dynamic_cast<rti1516_2025::HLAinteger64Time const*>(&time)) {
      grantTime = integerTime->getTime();
    }
  }

  bool regulationEnabled = false;
  std::size_t grants = 0U;
  std::int64_t grantTime = -1;
  std::vector<rti1516_2025::ObjectInstanceHandle> providedInstances;
  std::vector<std::size_t> providedAttributeCounts;
  std::vector<rti1516_2025::AttributeHandle> providedAttributes;
  std::vector<std::vector<std::uint8_t>> providedTags;
};

template <typename Ready>
void evokeUntil(
    rti1516_2025::RTIambassador& ambassador,
    Ready&& ready,
    char const* failureMessage) {
  auto const deadline = std::chrono::steady_clock::now() +
      std::chrono::seconds(10);
  while (!ready() && std::chrono::steady_clock::now() < deadline) {
    static_cast<void>(ambassador.evokeCallback(0.01));
  }
  if (!ready()) {
    throw std::runtime_error(failureMessage);
  }
}

rti1516_2025::RtiConfiguration publicProcessConfiguration(
    std::uint16_t port,
    wchar_t const* identity) {
  return rti1516_2025::RtiConfiguration::createConfiguration()
      .withConfigurationName(identity)
      .withRtiAddress(L"tcp://127.0.0.1:" + std::to_wstring(port));
}

int runAuthoritativeTsoService(
    std::filesystem::path const& directory,
    std::string const& role,
    bool pushReceiveOrderEvents = false,
    bool usePortableTckFom = false) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  serviceOptions.pushReceiveOrderEvents = pushReceiveOrderEvents;
  auto definition = usePortableTckFom
      ? composedPortableTckDefinition()
      : composedRestaurantDefinition(directory);
  ProcessFederationServiceHost authority(
      registry,
      std::move(definition),
      {"127.0.0.1", 0U},
      {"process-tso-authoritative-coordinator", 0xB880U},
      std::move(serviceOptions));
  authority.start();
  publishPortMarker(
      directory / (role + ".port"), authority.address().port);
  auto const stopMarker = role + ".stop";
  auto const deadline = std::chrono::steady_clock::now() +
      std::chrono::seconds(30);
  while (!std::filesystem::exists(directory / stopMarker) &&
         std::chrono::steady_clock::now() < deadline) {
    if (!authority.running()) {
      authority.rethrowIfFailed();
      throw std::runtime_error("The authoritative process service stopped early.");
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
  if (!std::filesystem::exists(directory / stopMarker)) {
    throw std::runtime_error("The authoritative process service timed out.");
  }
  authority.stop();
  authority.rethrowIfFailed();
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runAuthoritativeTsoSender(
    std::filesystem::path const& directory,
    std::string const& role,
    std::string const& receiverRole = "tso-receiver",
    std::int64_t senderAdvanceTime = 5,
    std::int64_t messageTimestamp = 5,
    bool awaitAdvanceGrantBeforeReportingSent = false,
    bool sendEqualTargetMessage = false) {
  auto const port = readPort(directory / "tso-authority.port");
  constexpr wchar_t const* federationName =
      L"process-tso-authoritative-coordinator";
  constexpr wchar_t const* federateName = L"authoritative-tso-sender";
  constexpr wchar_t const* federateType = L"authoritative-tso-type";
  constexpr wchar_t const* interactionName =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
  constexpr wchar_t const* parameterName = L"TimelinessOk";

  AuthoritativeTsoArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, L"authoritative-tso-sender"))
           .addressUsed) {
    throw std::runtime_error("The sender did not select the authority endpoint.");
  }
  rti->createFederationExecution(
      federationName,
      restaurantFomForProcessTest(directory).wstring(),
      L"HLAinteger64Time");
  auto const senderHandle = rti->joinFederationExecution(
      federateName, federateType, federationName);
  if (!senderHandle.isValid()) {
    throw std::runtime_error("The sender Join returned an invalid handle.");
  }
  auto const interactionClass =
      rti->getInteractionClassHandle(interactionName);
  auto const parameter = rti->getParameterHandle(
      interactionClass, parameterName);
  rti->publishInteractionClass(interactionClass);
  rti->enableTimeRegulation(rti1516_2025::HLAinteger64Interval(1));
  evokeUntil(
      *rti,
      [&] { return ambassador.regulationEnabled; },
      "The sender did not receive Time Regulation Enabled.");
  publishPortMarker(directory / (role + ".port"), 1U);

  static_cast<void>(awaitProcessMarker(
      directory,
      receiverRole + ".requested",
      receiverRole));
  std::uint8_t const payload = 0x61U;
  std::uint8_t const tag = 0x58U;
  rti1516_2025::ParameterHandleValueMap values;
  values.emplace(parameter, rti1516_2025::VariableLengthData(&payload, 1U));
  auto const retraction = rti->sendInteraction(
      interactionClass,
      values,
      rti1516_2025::VariableLengthData(&tag, 1U),
      rti1516_2025::HLAinteger64Time(messageTimestamp));
  if (!retraction.isValid()) {
    throw std::runtime_error("The timestamped Send Interaction was rejected.");
  }
  if (sendEqualTargetMessage) {
    auto const equalBoundaryRetraction = rti->sendInteraction(
        interactionClass,
        values,
        rti1516_2025::VariableLengthData(&tag, 1U),
        rti1516_2025::HLAinteger64Time(4));
    if (!equalBoundaryRetraction.isValid()) {
      throw std::runtime_error(
          "The equal-target timestamped Send Interaction was rejected.");
    }
  }
  rti->timeAdvanceRequest(
      rti1516_2025::HLAinteger64Time(senderAdvanceTime));
  if (awaitAdvanceGrantBeforeReportingSent) {
    evokeUntil(
        *rti,
        [&] { return ambassador.grants == 1U; },
        "The sender did not receive its TAR grant before publishing its send frontier.");
    if (ambassador.grantTime != senderAdvanceTime) {
      throw std::runtime_error(
          "The sender grant did not reach the requested logical time.");
    }
  }
  std::string const sentEvidence = sendEqualTargetMessage
      ? "sent-timestamps-3-and-4"
      : "sent-timestamp-" + std::to_string(messageTimestamp);
  writeText(directory / (role + ".sent"), sentEvidence);

  static_cast<void>(awaitProcessMarker(
      directory,
      receiverRole + ".completed",
      receiverRole));
  writeText(directory / (role + ".completed"), sentEvidence);
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory,
      role + ".stop",
      role,
      std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runAuthoritativeTsoReceiver(
    std::filesystem::path const& directory,
    std::string const& role) {
  auto const port = readPort(directory / "tso-authority.port");
  constexpr wchar_t const* federationName =
      L"process-tso-authoritative-coordinator";
  constexpr wchar_t const* federateName = L"authoritative-tso-receiver";
  constexpr wchar_t const* federateType = L"authoritative-tso-type";
  constexpr wchar_t const* interactionName =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";

  AuthoritativeTsoArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, L"authoritative-tso-receiver"))
           .addressUsed) {
    throw std::runtime_error("The receiver did not select the authority endpoint.");
  }
  auto const receiverHandle = rti->joinFederationExecution(
      federateName, federateType, federationName);
  if (!receiverHandle.isValid()) {
    throw std::runtime_error("The receiver Join returned an invalid handle.");
  }
  auto const interactionClass =
      rti->getInteractionClassHandle(interactionName);
  rti->subscribeInteractionClass(interactionClass, true);
  rti->enableTimeConstrained();
  evokeUntil(
      *rti,
      [&] { return ambassador.constrainedEnabled; },
      "The receiver did not receive Time Constrained Enabled.");
  rti->nextMessageRequestAvailable(rti1516_2025::HLAinteger64Time(10));
  writeText(directory / (role + ".requested"), "requested");
  publishPortMarker(directory / (role + ".port"), 1U);

  static_cast<void>(awaitProcessMarker(
      directory,
      "tso-sender.sent",
      "tso-sender"));
  evokeUntil(
      *rti,
      [&] { return ambassador.grants == 1U; },
      "The receiver did not receive its NMRA grant.");
  if (ambassador.interactions != 1U ||
      ambassador.callbackOrder != std::vector<char>{'I', 'G'} ||
      ambassador.interactionTime != 5 || ambassador.grantTime != 5) {
    throw std::runtime_error(
        "The authority process did not deliver the timestamped interaction before the NMRA grant.");
  }
  writeText(
      directory / (role + ".completed"),
      "interaction-before-grant-at-5");
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory,
      role + ".stop",
      role,
      std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runAuthoritativeTaraTsoReceiver(
    std::filesystem::path const& directory,
    std::string const& role) {
  auto const port = readPort(directory / "tso-authority.port");
  constexpr wchar_t const* federationName =
      L"process-tso-authoritative-coordinator";
  constexpr wchar_t const* federateName = L"authoritative-tara-tso-receiver";
  constexpr wchar_t const* federateType = L"authoritative-tso-type";
  constexpr wchar_t const* interactionName =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";

  AuthoritativeTsoArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, L"authoritative-tara-tso-receiver"))
           .addressUsed) {
    throw std::runtime_error("The TARA receiver did not select the authority endpoint.");
  }
  auto const receiverHandle = rti->joinFederationExecution(
      federateName, federateType, federationName);
  if (!receiverHandle.isValid()) {
    throw std::runtime_error("The TARA receiver Join returned an invalid handle.");
  }
  auto const interactionClass =
      rti->getInteractionClassHandle(interactionName);
  rti->subscribeInteractionClass(interactionClass, true);
  rti->enableTimeConstrained();
  evokeUntil(
      *rti,
      [&] { return ambassador.constrainedEnabled; },
      "The TARA receiver did not receive Time Constrained Enabled.");
  rti->timeAdvanceRequestAvailable(rti1516_2025::HLAinteger64Time(6));
  writeText(directory / (role + ".requested"), "TARA-6-requested");
  publishPortMarker(directory / (role + ".port"), 1U);

  static_cast<void>(awaitProcessMarker(
      directory,
      "tso-tara-sender.sent",
      "tso-tara-sender"));
  evokeUntil(
      *rti,
      [&] { return ambassador.grants == 1U; },
      "The TARA receiver did not receive its grant.");
  if (ambassador.interactions != 1U ||
      ambassador.callbackOrder != std::vector<char>{'I', 'G'} ||
      ambassador.timestampedInteractionClass != interactionClass ||
      ambassador.interactionTime != 5 || ambassador.grantTime != 6 ||
      ambassador.timestampedParameterCount != 1U ||
      ambassador.timestampedParameterValue != std::vector<unsigned char>{0x61U} ||
      ambassador.timestampedTag != std::vector<unsigned char>{0x58U} ||
      ambassador.timestampedSentOrder != rti1516_2025::TIMESTAMP ||
      ambassador.timestampedReceivedOrder != rti1516_2025::TIMESTAMP ||
      !ambassador.timestampedRetractionIsValid) {
    throw std::runtime_error(
        "The authoritative coordinator did not deliver the timestamp-5 interaction before the TARA-6 grant with its public metadata intact.");
  }
  writeText(
      directory / (role + ".completed"),
      "interaction-before-tara-grant-at-6");
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory,
      role + ".stop",
      role,
      std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runAcknowledgedTsoTarReceiver(
    std::filesystem::path const& directory,
    std::string const& role) {
  auto const port = readPort(directory / "tso-authority.port");
  constexpr wchar_t const* federationName =
      L"process-tso-authoritative-coordinator";
  constexpr wchar_t const* federateName =
      L"authoritative-acknowledged-tso-tar-receiver";
  constexpr wchar_t const* federateType = L"authoritative-tso-type";
  constexpr wchar_t const* interactionName =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";

  AuthoritativeTsoArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(
               port, L"authoritative-acknowledged-tso-tar-receiver"))
           .addressUsed) {
    throw std::runtime_error(
        "The acknowledged-TSO receiver did not select the authority endpoint.");
  }
  auto const receiverHandle = rti->joinFederationExecution(
      federateName, federateType, federationName);
  if (!receiverHandle.isValid()) {
    throw std::runtime_error(
        "The acknowledged-TSO receiver Join returned an invalid handle.");
  }
  auto const interactionClass =
      rti->getInteractionClassHandle(interactionName);
  rti->subscribeInteractionClass(interactionClass, true);
  rti->enableTimeConstrained();
  evokeUntil(
      *rti,
      [&] { return ambassador.constrainedEnabled; },
      "The acknowledged-TSO receiver did not receive Time Constrained Enabled.");

  // Tell the sender it can publish timestamps 3 and 4 and advance to 5. It
  // reports readiness only after TAG(5), making its lookahead-1 frontier 6
  // before this receiver requests TAR(4).
  writeText(directory / (role + ".requested"), "receiver-ready");
  publishPortMarker(directory / (role + ".port"), 1U);
  static_cast<void>(awaitProcessMarker(
      directory,
      "tso-galt-release-sender.sent",
      "tso-galt-release-sender"));
  rti->timeAdvanceRequest(rti1516_2025::HLAinteger64Time(4));
  evokeUntil(
      *rti,
      [&] { return ambassador.grants == 1U; },
      "The receiver did not receive TAR(4) after acknowledging timestamp 3.");
  if (ambassador.interactions != 2U ||
      ambassador.callbackOrder != std::vector<char>{'I', 'I', 'G'} ||
      ambassador.timestampedInteractionClass != interactionClass ||
      ambassador.interactionTimes != std::vector<std::int64_t>{3, 4} ||
      ambassador.interactionTime != 4 || ambassador.grantTime != 4 ||
      ambassador.timestampedParameterCount != 1U ||
      ambassador.timestampedParameterValue != std::vector<unsigned char>{0x61U} ||
      ambassador.timestampedTag != std::vector<unsigned char>{0x58U} ||
      ambassador.timestampedSentOrder != rti1516_2025::TIMESTAMP ||
      ambassador.timestampedReceivedOrder != rti1516_2025::TIMESTAMP ||
      !ambassador.timestampedProducer.isValid() ||
      !ambassador.timestampedRetractionIsValid) {
    throw std::runtime_error(
        "The authoritative coordinator did not deliver timestamp 3 before TAR(4) after regulator TAG(5).");
  }
  writeText(
      directory / (role + ".completed"),
      "timestamps-3-and-4-before-tar-grant-4");
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory,
      role + ".stop",
      role,
      std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runAuthoritativeDirectedTsoSender(
    std::filesystem::path const& directory,
    std::string const& role,
    bool const useNmr,
    bool const useTara = false) {
  std::string const rolePrefix = useTara
      ? "directed-tso-tara"
      : (useNmr ? "directed-tso-nmr" : "directed-tso-nmra");
  auto const port = readPort(directory / (rolePrefix + "-authority.port"));
  constexpr wchar_t const* federationName =
      L"process-directed-tso-authoritative-coordinator";
  constexpr wchar_t const* federateName = L"authoritative-directed-tso-sender";
  constexpr wchar_t const* federateType = L"authoritative-directed-tso-type";
  constexpr wchar_t const* objectClassName =
      L"HLAobjectRoot.Employee.Server";
  constexpr wchar_t const* interactionName =
      L"HLAinteractionRoot.ServerAction.TakeOrder";
  constexpr wchar_t const* privilegeName = L"HLAprivilegeToDeleteObject";

  AuthoritativeTsoArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, L"authoritative-directed-tso-sender"))
           .addressUsed) {
    throw std::runtime_error("The directed sender did not select the authority endpoint.");
  }
  rti->createFederationExecution(
      federationName,
      restaurantFomForProcessTest(directory).wstring(),
      L"HLAinteger64Time");
  auto const senderHandle = rti->joinFederationExecution(
      federateName, federateType, federationName);
  if (!senderHandle.isValid()) {
    throw std::runtime_error("The directed sender Join returned an invalid handle.");
  }

  auto const objectClass = rti->getObjectClassHandle(objectClassName);
  auto const privilege = rti->getAttributeHandle(objectClass, privilegeName);
  auto const interactionClass = rti->getInteractionClassHandle(interactionName);
  if (!objectClass.isValid() || !privilege.isValid() ||
      !interactionClass.isValid()) {
    throw std::runtime_error(
        "The directed sender could not resolve the Restaurant FOM target or interaction.");
  }
  rti1516_2025::AttributeHandleSet publishedAttributes;
  publishedAttributes.insert(privilege);
  rti1516_2025::InteractionClassHandleSet directedInteractions;
  directedInteractions.insert(interactionClass);
  rti->publishObjectClassAttributes(objectClass, publishedAttributes);
  rti->publishObjectClassDirectedInteractions(objectClass, directedInteractions);
  rti->enableTimeRegulation(rti1516_2025::HLAinteger64Interval(1));
  evokeUntil(
      *rti,
      [&] { return ambassador.regulationEnabled; },
      "The directed sender did not receive Time Regulation Enabled.");
  publishPortMarker(directory / (role + ".port"), 1U);

  static_cast<void>(awaitProcessMarker(
      directory,
      rolePrefix + "-receiver.ready",
      rolePrefix + "-receiver"));
  auto const target = rti->registerObjectInstance(objectClass);
  if (!target.isValid()) {
    throw std::runtime_error("The directed sender registered an invalid target instance.");
  }
  static_cast<void>(awaitProcessMarker(
      directory,
      rolePrefix + "-receiver.requested",
      rolePrefix + "-receiver"));

  std::uint8_t const tag = 0x3AU;
  rti1516_2025::ParameterHandleValueMap parameterValues;
  auto const retraction = rti->sendDirectedInteraction(
      interactionClass,
      target,
      parameterValues,
      rti1516_2025::VariableLengthData(&tag, 1U),
      rti1516_2025::HLAinteger64Time(5));
  if (!retraction.isValid()) {
    throw std::runtime_error("The timestamped Send Directed Interaction was rejected.");
  }
  rti->timeAdvanceRequest(
      rti1516_2025::HLAinteger64Time(useTara ? 6 : 5));
  writeText(directory / (role + ".sent"), "sent-directed-timestamp-5");

  static_cast<void>(awaitProcessMarker(
      directory,
      rolePrefix + "-receiver.completed",
      rolePrefix + "-receiver"));
  writeText(directory / (role + ".completed"), "sent-directed-timestamp-5");
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory,
      role + ".stop",
      role,
      std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runAuthoritativeDirectedTsoReceiver(
    std::filesystem::path const& directory,
    std::string const& role,
    bool const useNmr,
    bool const useTara = false) {
  std::string const rolePrefix = useTara
      ? "directed-tso-tara"
      : (useNmr ? "directed-tso-nmr" : "directed-tso-nmra");
  auto const port = readPort(directory / (rolePrefix + "-authority.port"));
  constexpr wchar_t const* federationName =
      L"process-directed-tso-authoritative-coordinator";
  constexpr wchar_t const* federateName = L"authoritative-directed-tso-receiver";
  constexpr wchar_t const* federateType = L"authoritative-directed-tso-type";
  constexpr wchar_t const* objectClassName =
      L"HLAobjectRoot.Employee.Server";
  constexpr wchar_t const* interactionName =
      L"HLAinteractionRoot.ServerAction.TakeOrder";
  constexpr wchar_t const* privilegeName = L"HLAprivilegeToDeleteObject";

  AuthoritativeTsoArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, L"authoritative-directed-tso-receiver"))
           .addressUsed) {
    throw std::runtime_error("The directed receiver did not select the authority endpoint.");
  }
  auto const receiverHandle = rti->joinFederationExecution(
      federateName, federateType, federationName);
  if (!receiverHandle.isValid()) {
    throw std::runtime_error("The directed receiver Join returned an invalid handle.");
  }

  auto const objectClass = rti->getObjectClassHandle(objectClassName);
  auto const privilege = rti->getAttributeHandle(objectClass, privilegeName);
  auto const interactionClass = rti->getInteractionClassHandle(interactionName);
  if (!objectClass.isValid() || !privilege.isValid() ||
      !interactionClass.isValid()) {
    throw std::runtime_error(
        "The directed receiver could not resolve the Restaurant FOM target or interaction.");
  }
  rti1516_2025::AttributeHandleSet subscribedAttributes;
  subscribedAttributes.insert(privilege);
  rti1516_2025::InteractionClassHandleSet directedInteractions;
  directedInteractions.insert(interactionClass);
  rti->subscribeObjectClassAttributes(objectClass, subscribedAttributes);
  rti->subscribeObjectClassDirectedInteractions(
      objectClass, directedInteractions, true);
  rti->enableTimeConstrained();
  evokeUntil(
      *rti,
      [&] { return ambassador.constrainedEnabled; },
      "The directed receiver did not receive Time Constrained Enabled.");
  writeText(directory / (role + ".ready"), "subscribed");
  publishPortMarker(directory / (role + ".port"), 1U);
  evokeUntil(
      *rti,
      [&] { return ambassador.discoveries == 1U; },
      "The directed receiver did not discover its target object.");
  if (useTara) {
    rti->timeAdvanceRequestAvailable(rti1516_2025::HLAinteger64Time(6));
    writeText(directory / (role + ".requested"), "tara-6-pending");
  } else if (useNmr) {
    rti->nextMessageRequest(rti1516_2025::HLAinteger64Time(10));
    writeText(directory / (role + ".requested"), "nmr-10-pending");
  } else {
    rti->nextMessageRequestAvailable(rti1516_2025::HLAinteger64Time(10));
    writeText(directory / (role + ".requested"), "nmra-10-pending");
  }

  static_cast<void>(awaitProcessMarker(
      directory,
      rolePrefix + "-sender.sent",
      rolePrefix + "-sender"));
  evokeUntil(
      *rti,
      [&] { return ambassador.grants == 1U; },
      useTara
          ? "The directed receiver did not receive its TARA grant."
          : (useNmr
                ? "The directed receiver did not receive its NMR grant."
                : "The directed receiver did not receive its NMRA grant."));
  if (ambassador.directedInteractions != 1U ||
      ambassador.callbackOrder != std::vector<char>{'D', 'I', 'G'} ||
      ambassador.discoveries != 1U ||
      ambassador.directedObjectInstance != ambassador.discoveredInstance ||
      ambassador.discoveredClass != objectClass ||
      ambassador.directedInteractionClass != interactionClass ||
      !ambassador.directedProducer.isValid() ||
      ambassador.directedParameterCount != 0U ||
      ambassador.directedTag != std::vector<unsigned char>{0x3AU} ||
      !ambassador.directedSentOrderIsTimestamp ||
      !ambassador.directedReceivedOrderIsTimestamp ||
      !ambassador.directedRetractionIsValid ||
      ambassador.directedInteractionTime != 5 ||
      ambassador.grantTime != (useTara ? 6 : 5)) {
    throw std::runtime_error(
        useTara
            ? "The coordinator did not deliver the timestamp-5 directed callback before grant 6 with its target and metadata intact."
            : "The coordinator did not deliver the timestamped directed callback before grant 5 with its target and metadata intact.");
  }
  writeText(
      directory / (role + ".completed"),
      useTara
          ? "directed-interaction-before-tara-grant-at-6"
          : "directed-interaction-before-grant-at-5");
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory,
      role + ".stop",
      role,
      std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runDisableTcdTsoAuthority(
    std::filesystem::path const& directory,
    std::string const& role) {
  return runAuthoritativeTsoService(directory, role);
}

int runDisableTcdTsoSender(
    std::filesystem::path const& directory,
    std::string const& role) {
  auto const port = readPort(directory / "tcd-authority.port");
  constexpr wchar_t const* federationName =
      L"process-tcd-tso-to-ro-authoritative-coordinator";
  constexpr wchar_t const* federateName = L"process-tcd-tso-sender";
  constexpr wchar_t const* federateType = L"process-tcd-tso-type";
  constexpr wchar_t const* interactionName =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
  constexpr wchar_t const* parameterName = L"TimelinessOk";

  AuthoritativeTsoArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, L"process-tcd-tso-sender"))
           .addressUsed) {
    throw std::runtime_error("The sender did not select the authority endpoint.");
  }
  rti->createFederationExecution(
      federationName,
      restaurantFomForProcessTest(directory).wstring(),
      L"HLAinteger64Time");
  auto const senderHandle = rti->joinFederationExecution(
      federateName, federateType, federationName);
  if (!senderHandle.isValid()) {
    throw std::runtime_error("The sender Join returned an invalid handle.");
  }
  auto const interactionClass =
      rti->getInteractionClassHandle(interactionName);
  auto const parameter = rti->getParameterHandle(interactionClass, parameterName);
  rti->publishInteractionClass(interactionClass);
  rti->enableTimeRegulation(rti1516_2025::HLAinteger64Interval(1));
  evokeUntil(
      *rti,
      [&] { return ambassador.regulationEnabled; },
      "The sender did not receive Time Regulation Enabled.");
  publishPortMarker(directory / (role + ".port"), 1U);

  static_cast<void>(awaitProcessMarker(
      directory, "tcd-receiver.ready", "tcd-receiver"));
  std::uint8_t const payload = 0x71U;
  std::uint8_t const tag = 0x72U;
  rti1516_2025::ParameterHandleValueMap values;
  values.emplace(parameter, rti1516_2025::VariableLengthData(&payload, 1U));
  auto const retraction = rti->sendInteraction(
      interactionClass,
      values,
      rti1516_2025::VariableLengthData(&tag, 1U),
      rti1516_2025::HLAinteger64Time(5));
  if (!retraction.isValid()) {
    throw std::runtime_error("The timestamped Send Interaction was rejected.");
  }
  writeText(directory / (role + ".sent"), "timestamp-5-queued");
  static_cast<void>(awaitProcessMarker(
      directory, "tcd-receiver.completed", "tcd-receiver"));
  writeText(directory / (role + ".completed"), "queued-tso-delivered-receive-order");
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory, role + ".stop", role, std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runDisableTcdTsoReceiver(
    std::filesystem::path const& directory,
    std::string const& role) {
  auto const port = readPort(directory / "tcd-authority.port");
  constexpr wchar_t const* federationName =
      L"process-tcd-tso-to-ro-authoritative-coordinator";
  constexpr wchar_t const* federateName = L"process-tcd-tso-receiver";
  constexpr wchar_t const* federateType = L"process-tcd-tso-type";
  constexpr wchar_t const* interactionName =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";

  AuthoritativeTsoArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, L"process-tcd-tso-receiver"))
           .addressUsed) {
    throw std::runtime_error("The receiver did not select the authority endpoint.");
  }
  auto const receiverHandle = rti->joinFederationExecution(
      federateName, federateType, federationName);
  if (!receiverHandle.isValid()) {
    throw std::runtime_error("The receiver Join returned an invalid handle.");
  }
  auto const interactionClass =
      rti->getInteractionClassHandle(interactionName);
  rti->subscribeInteractionClass(interactionClass, true);
  rti->enableTimeConstrained();
  evokeUntil(
      *rti,
      [&] { return ambassador.constrainedEnabled; },
      "The receiver did not receive Time Constrained Enabled.");
  publishPortMarker(directory / (role + ".port"), 1U);
  writeText(directory / (role + ".ready"), "time-constrained-enabled");
  static_cast<void>(awaitProcessMarker(
      directory, "tcd-sender.sent", "tcd-sender"));

  // The sender publishes this marker only after Send Interaction returns; the
  // service sends its TSO frame to this receiver before replying to the sender.
  // Query GALT then acts as an ordered stream barrier: its response follows
  // that already-sent frame on the same receiver session, so the process
  // client has buffered and submitted the interaction to the HLA_EVOKED
  // callback queue before this call returns. Do not evoke the callback or
  // assert any particular GALT value/formula here.
  rti1516_2025::HLAinteger64Time observedGalt;
  if (!rti->queryGALT(observedGalt)) {
    throw std::runtime_error(
        "The receiver could not complete the ordered Query GALT queue barrier.");
  }
  if (ambassador.interactions != 0U ||
      ambassador.receiveOrderInteractions != 0U ||
      !ambassador.callbackOrder.empty()) {
    throw std::runtime_error(
        "The receiver invoked a callback before Disable Time Constrained.");
  }

  rti->disableTimeConstrained();
  if (ambassador.interactions != 0U ||
      ambassador.receiveOrderInteractions != 0U ||
      !ambassador.callbackOrder.empty()) {
    throw std::runtime_error(
        "Disable Time Constrained invoked a queued callback eagerly.");
  }
  evokeUntil(
      *rti,
      [&] { return ambassador.receiveOrderInteractions == 1U; },
      "The queued TSO interaction was not delivered as receive order after disabling Time Constrained.");
  if (ambassador.interactions != 0U || ambassador.grants != 0U ||
      ambassador.callbackOrder != std::vector<char>{'R'} ||
      ambassador.receiveOrderClass != interactionClass ||
      !ambassador.receiveOrderProducer.isValid() ||
      ambassador.receiveOrderParameterValue !=
          std::vector<unsigned char>{0x71U} ||
      ambassador.receiveOrderTag != std::vector<unsigned char>{0x72U}) {
    throw std::runtime_error(
        "Disabling Time Constrained did not produce the expected receive-order-only callback.");
  }
  writeText(directory / (role + ".completed"), "queued-tso-delivered-receive-order");
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory, role + ".stop", role, std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runAuthoritativeAttributeTsoAuthority(
    std::filesystem::path const& directory,
    std::string const& role) {
  return runAuthoritativeTsoService(directory, role, true);
}

int runAuthoritativeAttributeTsoSender(
    std::filesystem::path const& directory,
    std::string const& role,
    bool useNmr,
    bool useTara = false) {
  std::string const processPrefix = useTara
      ? "attribute-tso-tara"
      : useNmr ? "attribute-tso-nmr" : "attribute-tso";
  auto const port = readPort(
      directory / (processPrefix + "-authority.port"));
  wchar_t const* const federationName = useTara
      ? L"process-tso-attribute-update-tara-authoritative-coordinator"
      : useNmr
      ? L"process-tso-attribute-update-nmr-authoritative-coordinator"
      : L"process-tso-attribute-update-authoritative-coordinator";
  wchar_t const* const federateName = useTara
      ? L"process-tso-attribute-tara-sender"
      : useNmr ? L"process-tso-attribute-nmr-sender"
               : L"process-tso-attribute-sender";
  wchar_t const* const federateType = useTara
      ? L"process-tso-attribute-tara-type"
      : useNmr ? L"process-tso-attribute-nmr-type"
               : L"process-tso-attribute-type";
  wchar_t const* const configurationName = useTara
      ? L"process-tso-attribute-tara-sender"
      : useNmr ? L"process-tso-attribute-nmr-sender"
               : L"process-tso-attribute-sender";
  constexpr wchar_t const* objectClassName =
      L"HLAobjectRoot.Food.Drink.Soda";
  constexpr wchar_t const* attributeName = L"Flavor";

  AuthoritativeTsoAttributeArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, configurationName))
           .addressUsed) {
    throw std::runtime_error("The attribute sender did not select the coordinator endpoint.");
  }
  rti->createFederationExecution(
      federationName,
      restaurantFomForProcessTest(directory).wstring(),
      L"HLAinteger64Time");
  auto const senderHandle = rti->joinFederationExecution(
      federateName, federateType, federationName);
  if (!senderHandle.isValid()) {
    throw std::runtime_error("The attribute sender Join returned an invalid handle.");
  }
  auto const objectClass = rti->getObjectClassHandle(objectClassName);
  auto const attribute = rti->getAttributeHandle(objectClass, attributeName);
  rti->publishObjectClassAttributes(objectClass, {attribute});
  rti->enableTimeRegulation(rti1516_2025::HLAinteger64Interval(1));
  evokeUntil(
      *rti,
      [&] { return ambassador.regulationEnabled; },
      "The attribute sender did not receive Time Regulation Enabled.");
  publishPortMarker(directory / (role + ".port"), 1U);
  writeText(directory / (role + ".ready"), "regulation-enabled");
  static_cast<void>(awaitProcessMarker(
      directory,
      processPrefix + "-receiver.ready",
      processPrefix + "-receiver"));

  auto const objectInstance = rti->registerObjectInstance(objectClass);
  if (!objectInstance.isValid()) {
    throw std::runtime_error("The attribute sender could not register the Soda object.");
  }
  std::array<unsigned char, 1U> valueBytes{0x61U};
  std::array<unsigned char, 1U> tagBytes{0x62U};
  rti1516_2025::AttributeHandleValueMap attributeValues;
  attributeValues.emplace(
      attribute,
      rti1516_2025::VariableLengthData(valueBytes.data(), valueBytes.size()));
  auto const retraction = rti->updateAttributeValues(
      objectInstance,
      attributeValues,
      rti1516_2025::VariableLengthData(tagBytes.data(), tagBytes.size()),
      rti1516_2025::HLAinteger64Time(5));
  if (!retraction.isValid()) {
    throw std::runtime_error("The timestamped Update Attribute Values call was rejected.");
  }
  rti->timeAdvanceRequest(rti1516_2025::HLAinteger64Time(useTara ? 6 : 5));
  writeText(directory / (role + ".sent"), "sent-timestamp-5");
  static_cast<void>(awaitProcessMarker(
      directory,
      processPrefix + "-receiver.completed",
      processPrefix + "-receiver"));
  writeText(directory / (role + ".completed"), "sent-timestamp-5");
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory, role + ".stop", role, std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runAuthoritativeAttributeTsoReceiver(
    std::filesystem::path const& directory,
    std::string const& role,
    bool useNmr,
    bool useTara = false) {
  std::string const processPrefix = useTara
      ? "attribute-tso-tara"
      : useNmr ? "attribute-tso-nmr" : "attribute-tso";
  auto const port = readPort(
      directory / (processPrefix + "-authority.port"));
  wchar_t const* const federationName = useTara
      ? L"process-tso-attribute-update-tara-authoritative-coordinator"
      : useNmr
      ? L"process-tso-attribute-update-nmr-authoritative-coordinator"
      : L"process-tso-attribute-update-authoritative-coordinator";
  wchar_t const* const federateName = useTara
      ? L"process-tso-attribute-tara-receiver"
      : useNmr ? L"process-tso-attribute-nmr-receiver"
               : L"process-tso-attribute-receiver";
  wchar_t const* const federateType = useTara
      ? L"process-tso-attribute-tara-type"
      : useNmr ? L"process-tso-attribute-nmr-type"
               : L"process-tso-attribute-type";
  wchar_t const* const configurationName = useTara
      ? L"process-tso-attribute-tara-receiver"
      : useNmr ? L"process-tso-attribute-nmr-receiver"
               : L"process-tso-attribute-receiver";
  constexpr wchar_t const* objectClassName =
      L"HLAobjectRoot.Food.Drink.Soda";
  constexpr wchar_t const* attributeName = L"Flavor";

  AuthoritativeTsoAttributeArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, configurationName))
           .addressUsed) {
    throw std::runtime_error("The attribute receiver did not select the coordinator endpoint.");
  }
  static_cast<void>(awaitProcessMarker(
      directory,
      processPrefix + "-sender.ready",
      processPrefix + "-sender"));
  auto const receiverHandle = rti->joinFederationExecution(
      federateName, federateType, federationName);
  if (!receiverHandle.isValid()) {
    throw std::runtime_error("The attribute receiver Join returned an invalid handle.");
  }
  auto const objectClass = rti->getObjectClassHandle(objectClassName);
  auto const attribute = rti->getAttributeHandle(objectClass, attributeName);
  rti->subscribeObjectClassAttributes(objectClass, {attribute}, true);
  rti->enableTimeConstrained();
  evokeUntil(
      *rti,
      [&] { return ambassador.constrainedEnabled; },
      "The attribute receiver did not receive Time Constrained Enabled.");
  if (useTara) {
    rti->timeAdvanceRequestAvailable(rti1516_2025::HLAinteger64Time(6));
  } else if (useNmr) {
    rti->nextMessageRequest(rti1516_2025::HLAinteger64Time(10));
  } else {
    rti->nextMessageRequestAvailable(rti1516_2025::HLAinteger64Time(10));
  }
  publishPortMarker(directory / (role + ".port"), 1U);
  writeText(
      directory / (role + ".ready"),
      useTara ? "tara-6-pending"
              : useNmr ? "nmr-10-pending" : "nmra-10-pending");
  static_cast<void>(awaitProcessMarker(
      directory,
      processPrefix + "-sender.sent",
      processPrefix + "-sender"));
  evokeUntil(
      *rti,
      [&] { return ambassador.grants == 1U; },
      useTara
          ? "The attribute receiver did not receive its TARA grant."
          : useNmr ? "The attribute receiver did not receive its NMR grant."
                   : "The attribute receiver did not receive its NMRA grant.");
  std::int64_t const expectedGrantTime = useTara ? 6 : 5;
  if (ambassador.discoveries != 1U || ambassador.reflections != 1U ||
      ambassador.callbackOrder != std::vector<char>{'D', 'R', 'G'} ||
      ambassador.discoveredClass != objectClass ||
      ambassador.discoveredInstance != ambassador.reflectedInstance ||
      ambassador.reflectedAttribute != attribute ||
      !ambassador.reflectedProducer.isValid() ||
      ambassador.reflectedValue != std::vector<unsigned char>{0x61U} ||
      ambassador.reflectedTag != std::vector<unsigned char>{0x62U} ||
      ambassador.reflectedSentOrder != rti1516_2025::TIMESTAMP ||
      ambassador.reflectedReceivedOrder != rti1516_2025::TIMESTAMP ||
      ambassador.reflectedTime != 5 ||
      ambassador.grantTime != expectedGrantTime ||
      (useTara && !ambassador.reflectedRetractionIsValid)) {
    std::ostringstream diagnostic;
    diagnostic << "The late timestamped attribute update did not precede the "
               << (useTara ? "TARA" : useNmr ? "NMR" : "NMRA")
               << " grant with its metadata intact. "
               << "discoveries=" << ambassador.discoveries
               << " reflections=" << ambassador.reflections
               << " grants=" << ambassador.grants
               << " callback-order=" << std::string(
                      ambassador.callbackOrder.begin(),
                      ambassador.callbackOrder.end())
               << " reflected-time=" << ambassador.reflectedTime
               << " grant-time=" << ambassador.grantTime
               << " retraction-valid="
               << ambassador.reflectedRetractionIsValid
               << " value="
               << (ambassador.reflectedValue.empty()
                       ? -1
                       : static_cast<int>(ambassador.reflectedValue.front()))
               << " tag="
               << (ambassador.reflectedTag.empty()
                       ? -1
                       : static_cast<int>(ambassador.reflectedTag.front()))
               << " sent-order="
               << static_cast<int>(ambassador.reflectedSentOrder)
               << " received-order="
               << static_cast<int>(ambassador.reflectedReceivedOrder)
               << " object-match="
               << (ambassador.discoveredInstance == ambassador.reflectedInstance)
               << " class-match=" << (ambassador.discoveredClass == objectClass)
               << " attribute-match=" << (ambassador.reflectedAttribute == attribute)
               << " producer-valid=" << ambassador.reflectedProducer.isValid();
    throw std::runtime_error(diagnostic.str());
  }
  writeText(
      directory / (role + ".completed"),
      useTara ? "attribute-before-tara-grant-at-6"
              : useNmr ? "attribute-before-nmr-grant-at-5"
                       : "attribute-before-grant-at-5");
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory, role + ".stop", role, std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runClassAttributeResponseProvider(
    std::filesystem::path const& directory,
    std::string const& role) {
  constexpr std::string_view processPrefix = "class-attribute-response";
  constexpr wchar_t const* federationName =
      L"process-class-attribute-response-authoritative-coordinator";
  constexpr wchar_t const* objectClassName =
      L"HLAobjectRoot.Food.Drink.Soda";
  constexpr wchar_t const* attributeName = L"NumberCups";
  auto const port = readPort(directory / (std::string(processPrefix) + "-authority.port"));

  ClassAttributeResponseProviderAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, L"class-attribute-response-provider"))
           .addressUsed) {
    throw std::runtime_error("The class-response provider did not select the coordinator endpoint.");
  }
  rti->createFederationExecution(
      federationName,
      restaurantFomForProcessTest(directory).wstring(),
      L"HLAinteger64Time");
  auto const providerHandle = rti->joinFederationExecution(
      L"process-class-attribute-response-provider",
      L"process-class-attribute-response-type",
      federationName);
  if (!providerHandle.isValid()) {
    throw std::runtime_error("The class-response provider Join returned an invalid handle.");
  }
  auto const objectClass = rti->getObjectClassHandle(objectClassName);
  auto const attribute = rti->getAttributeHandle(objectClass, attributeName);
  rti1516_2025::AttributeHandleSet attributes;
  attributes.insert(attribute);
  rti->publishObjectClassAttributes(objectClass, attributes);
  rti->changeDefaultAttributeOrderType(
      objectClass, attributes, rti1516_2025::TIMESTAMP);
  rti->enableTimeRegulation(rti1516_2025::HLAinteger64Interval(1));
  evokeUntil(
      *rti,
      [&] { return ambassador.regulationEnabled; },
      "The class-response provider did not receive Time Regulation Enabled.");
  publishPortMarker(directory / (role + ".port"), 1U);
  writeText(directory / (role + ".ready"), "time-regulation-enabled");
  static_cast<void>(awaitProcessMarker(
      directory,
      std::string(processPrefix) + "-requester.joined",
      std::string(processPrefix) + "-requester"));

  std::vector<rti1516_2025::ObjectInstanceHandle> instances;
  for (std::size_t index = 0U; index < 2U; ++index) {
    auto const instance = rti->registerObjectInstance(objectClass);
    if (!instance.isValid()) {
      throw std::runtime_error("The class-response provider registered an invalid object instance.");
    }
    instances.push_back(instance);
  }
  writeText(directory / (role + ".registered"), "two-instances");
  static_cast<void>(awaitProcessMarker(
      directory,
      std::string(processPrefix) + "-requester.requested",
      std::string(processPrefix) + "-requester"));
  evokeUntil(
      *rti,
      [&] { return ambassador.providedInstances.size() == instances.size(); },
      "The object-class Request Attribute Value Update did not reach both instances.");
  std::vector<std::uint8_t> const expectedRequestTag{0x43U, 0x4CU, 0x53U};
  if (ambassador.providedInstances != instances ||
      ambassador.providedAttributeCounts != std::vector<std::size_t>{1U, 1U} ||
      ambassador.providedAttributes != std::vector<rti1516_2025::AttributeHandle>{attribute, attribute} ||
      ambassador.providedTags !=
          std::vector<std::vector<std::uint8_t>>{expectedRequestTag, expectedRequestTag}) {
    throw std::runtime_error(
        "The class-response provider callbacks did not preserve both instances, requested attributes, and tags.");
  }

  std::array<std::uint8_t, 3U> valueBytes{0x6AU, 0x25U, 0x02U};
  std::array<std::uint8_t, 5U> responseTagBytes{
      0x43U, 0x4CU, 0x53U, 0x2DU, 0x52U};
  rti1516_2025::AttributeHandleValueMap values;
  values.emplace(
      attribute,
      rti1516_2025::VariableLengthData(valueBytes.data(), valueBytes.size()));
  auto const retraction = rti->updateAttributeValues(
      instances.front(),
      values,
      rti1516_2025::VariableLengthData(
          responseTagBytes.data(), responseTagBytes.size()),
      rti1516_2025::HLAinteger64Time(2));
  if (!retraction.isValid()) {
    throw std::runtime_error("The timestamped class-provider response was rejected.");
  }
  rti->timeAdvanceRequest(rti1516_2025::HLAinteger64Time(2));
  writeText(directory / (role + ".sent"), "sent-class-response-at-2");
  evokeUntil(
      *rti,
      [&] { return ambassador.grants == 1U; },
      "The class-response provider did not receive its TAR(2) grant.");
  if (ambassador.grantTime != 2) {
    throw std::runtime_error("The class-response provider did not advance to time 2.");
  }
  static_cast<void>(awaitProcessMarker(
      directory,
      std::string(processPrefix) + "-requester.completed",
      std::string(processPrefix) + "-requester"));
  bool retractionRejected = false;
  try {
    rti->retract(retraction);
  } catch (rti1516_2025::MessageCanNoLongerBeRetracted const&) {
    retractionRejected = true;
  }
  if (!retractionRejected) {
    throw std::runtime_error(
        "Retract did not reject the class response after its reflected callback.");
  }

  writeText(directory / (role + ".completed"), "two-provider-callbacks-response-before-grant-retract-rejected");
  rti->resignFederationExecution(rti1516_2025::DELETE_OBJECTS);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory, role + ".stop", role, std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runClassAttributeResponseRequester(
    std::filesystem::path const& directory,
    std::string const& role) {
  constexpr std::string_view processPrefix = "class-attribute-response";
  constexpr wchar_t const* federationName =
      L"process-class-attribute-response-authoritative-coordinator";
  constexpr wchar_t const* objectClassName =
      L"HLAobjectRoot.Food.Drink.Soda";
  constexpr wchar_t const* attributeName = L"NumberCups";
  auto const port = readPort(directory / (std::string(processPrefix) + "-authority.port"));

  static_cast<void>(awaitProcessMarker(
      directory,
      std::string(processPrefix) + "-provider.ready",
      std::string(processPrefix) + "-provider"));
  AuthoritativeTsoAttributeArrivalAmbassador ambassador;
  rti1516_2025::RTIambassadorFactory factory;
  auto rti = factory.createRTIambassador();
  if (!rti->connect(
           ambassador,
           rti1516_2025::HLA_EVOKED,
           publicProcessConfiguration(port, L"class-attribute-response-requester"))
           .addressUsed) {
    throw std::runtime_error("The class-response requester did not select the coordinator endpoint.");
  }
  auto const requesterHandle = rti->joinFederationExecution(
      L"process-class-attribute-response-requester",
      L"process-class-attribute-response-type",
      federationName);
  if (!requesterHandle.isValid()) {
    throw std::runtime_error("The class-response requester Join returned an invalid handle.");
  }
  auto const objectClass = rti->getObjectClassHandle(objectClassName);
  auto const attribute = rti->getAttributeHandle(objectClass, attributeName);
  rti1516_2025::AttributeHandleSet attributes;
  attributes.insert(attribute);
  // NumberCups is declared by Drink and inherited by Soda. The requester is a
  // separate OS process and sets a conflicting class default to prove that it
  // cannot replace the provider's timestamp order through the coordinator.
  rti->publishObjectClassAttributes(objectClass, attributes);
  rti->changeDefaultAttributeOrderType(
      objectClass, attributes, rti1516_2025::RECEIVE);
  rti->subscribeObjectClassAttributes(objectClass, attributes, true);
  rti->enableTimeConstrained();
  evokeUntil(
      *rti,
      [&] { return ambassador.constrainedEnabled; },
      "The class-response requester did not receive Time Constrained Enabled.");
  publishPortMarker(directory / (role + ".port"), 1U);
  writeText(directory / (role + ".joined"), "time-constrained-enabled");
  evokeUntil(
      *rti,
      [&] { return ambassador.discoveries == 2U; },
      "The class-response requester did not discover both registered instances.");

  std::array<std::uint8_t, 3U> requestTagBytes{0x43U, 0x4CU, 0x53U};
  rti->requestAttributeValueUpdate(
      objectClass,
      attributes,
      rti1516_2025::VariableLengthData(
          requestTagBytes.data(), requestTagBytes.size()));
  rti->timeAdvanceRequest(rti1516_2025::HLAinteger64Time(2));
  writeText(directory / (role + ".requested"), "class-request-and-tar-2-pending");
  evokeUntil(
      *rti,
      [&] { return ambassador.reflections == 1U && ambassador.grants == 1U; },
      "The timestamped class-provider response did not arrive before TAR(2) grant.");

  std::array<std::uint8_t, 3U> expectedValue{0x6AU, 0x25U, 0x02U};
  std::array<std::uint8_t, 5U> expectedTag{0x43U, 0x4CU, 0x53U, 0x2DU, 0x52U};
  bool reflectedInstanceWasDiscovered = false;
  for (auto const& instance : ambassador.discoveredInstances) {
    reflectedInstanceWasDiscovered =
        reflectedInstanceWasDiscovered || instance == ambassador.reflectedInstance;
  }
  if (ambassador.discoveries != 2U ||
      ambassador.callbackOrder != std::vector<char>{'D', 'D', 'R', 'G'} ||
      ambassador.discoveredClass != objectClass ||
      !reflectedInstanceWasDiscovered ||
      ambassador.reflectedAttribute != attribute ||
      !ambassador.reflectedProducer.isValid() ||
      ambassador.reflectedValue !=
          std::vector<std::uint8_t>{expectedValue.begin(), expectedValue.end()} ||
      ambassador.reflectedTag !=
          std::vector<std::uint8_t>{expectedTag.begin(), expectedTag.end()} ||
      ambassador.reflectedSentOrder != rti1516_2025::TIMESTAMP ||
      ambassador.reflectedReceivedOrder != rti1516_2025::TIMESTAMP ||
      ambassador.reflectedTime != 2 || ambassador.grantTime != 2 ||
      !ambassador.reflectedRetractionIsValid) {
    throw std::runtime_error(
        "The process class-provider response lost callback order or timestamped reflection metadata.");
  }

  writeText(directory / (role + ".completed"), "class-response-reflected-before-tar-grant-2");
  rti->resignFederationExecution(rti1516_2025::NO_ACTION);
  rti->disconnect();
  static_cast<void>(awaitProcessMarker(
      directory, role + ".stop", role, std::chrono::seconds(10)));
  writeText(directory / (role + ".ok"), "stopped");
  return 0;
}

int runServer(std::filesystem::path const& directory) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  ProcessFederationService service(
      registry, composedRestaurantDefinition(directory), serviceOptions);
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  if (!listener) {
    throw std::runtime_error("The process probe could not open its listener.");
  }
  writeText(directory / "port.txt", std::to_string(listener->address().port));

  std::unique_ptr<ProcessTransportSession> sender;
  std::unique_ptr<ProcessTransportSession> receiver;
  TransportServiceMessage senderInitialRequest;
  TransportServiceMessage receiverInitialRequest;
  for (int index = 0; index < 2; ++index) {
    auto connection = listener->accept(
        nullptr,
        {"process-probe-server", static_cast<std::uint64_t>(0x71U + index)},
        [](std::wstring) {},
        [](std::wstring) { return false; });
    if (!connection) {
      throw std::runtime_error("The process probe received no new session.");
    }
    auto session = std::make_unique<ProcessTransportSession>(connection);
    TransportServiceMessage firstRequest;
    if (!session->receive(firstRequest) ||
        firstRequest.kind != TransportServiceMessageKind::request) {
      throw std::runtime_error(
          "The process probe received no initial federation request.");
    }
    if (firstRequest.operation ==
            TransportServiceOperation::create_federation_execution &&
        !sender) {
      senderInitialRequest = std::move(firstRequest);
      sender = std::move(session);
    } else if (firstRequest.operation ==
                   TransportServiceOperation::join_federation_execution &&
               !receiver) {
      receiverInitialRequest = std::move(firstRequest);
      receiver = std::move(session);
    } else {
      throw std::runtime_error(
          "The process probe received an unexpected initial federation operation.");
    }
  }
  if (!sender || !receiver) {
    throw std::runtime_error("The process probe did not receive both endpoints.");
  }

  auto senderHandler = service.handlerFor(*sender);
  auto receiverHandler = service.handlerFor(*receiver);
  sendResponseForReceivedRequest(*sender, senderInitialRequest, senderHandler);
  if (!umbra::test::servePrimaryProcessRequest(*sender, senderHandler)) {
    throw std::runtime_error("The process probe lost a Create or Join request.");
  }
  sendResponseForReceivedRequest(*receiver, receiverInitialRequest, receiverHandler);

  auto const senderMember = registry.memberByName(
      L"process-execution", L"process-probe-sender");
  auto const receiverMember = registry.memberByName(
      L"process-execution", L"process-probe-receiver");
  auto const interactionClass = registry.interactionClassHandleFor(
      L"process-execution",
      "HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed");
  if (!senderMember || !receiverMember || !interactionClass) {
    throw std::runtime_error("The process probe registry state is incomplete.");
  }
  if (registry.setInteractionClassPublication(
          L"process-execution", senderMember->id, *interactionClass, true) !=
          InteractionClassDeclarationStatus::applied ||
      registry.setInteractionClassSubscription(
          L"process-execution", receiverMember->id, *interactionClass, true) !=
          InteractionClassDeclarationStatus::applied) {
    throw std::runtime_error("The process probe declarations were rejected.");
  }
  writeText(directory / "interaction-class.txt", std::to_string(*interactionClass));

  if (!umbra::test::servePrimaryProcessRequest(*sender, senderHandler)) {
    throw std::runtime_error("The process probe lost its interaction request.");
  }
  if (!serviceOptions.pushReceiveOrderEvents &&
      !umbra::test::servePrimaryProcessRequest(*receiver, receiverHandler)) {
    throw std::runtime_error("The process probe lost its interaction request.");
  }
  if (serviceOptions.pushReceiveOrderEvents) {
    // The receiver acknowledges the pushed callback on this session. Keep the
    // test server alive until the child has completed that one-way response;
    // otherwise a fast server shutdown can race the callback writer.
    static_cast<void>(waitForFile(
        directory / "receiver.ok",
        [](std::filesystem::path const& marker) {
          std::ifstream input(marker, std::ios::binary);
          std::string value;
          input >> value;
          if (!input || value != "callback-ok") {
            throw std::runtime_error(
                "The process probe receiver completion marker is invalid.");
          }
          return true;
        }));
  }
  service.detach(*sender);
  service.detach(*receiver);
  sender->connection()->close();
  receiver->connection()->close();
  writeText(directory / "server.ok", "ok\n");
  return 0;
}

int runPublicJoinResponseReplayServer(std::filesystem::path const& directory) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  std::atomic_uint32_t joinedSessions{0U};
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  serviceOptions.afterJoinedFederateSessionInstalledForRecoveryTesting =
      [&](umbra::detail::ProcessTransportSession& session) {
        auto const joinedCount =
            joinedSessions.fetch_add(1U, std::memory_order_relaxed) + 1U;
        if (joinedCount != 2U) {
          return;
        }
        writeText(directory / "join-response-ready.ok", "ready\n");
        waitForFile(
            directory / "drop-join-response.ok",
            [](std::filesystem::path const& marker) {
              std::ifstream input(marker, std::ios::binary);
              std::string value;
              input >> value;
              if (!input || value != "drop") {
                throw std::runtime_error(
                    "The Join-response fault command is invalid.");
              }
              return true;
            });
        session.connection()->close();
        writeText(directory / "join-response-socket-closed.ok", "closed\n");
      };

  ProcessFederationServiceHost host(
      registry,
      composedPortableTckDefinition(),
      {"127.0.0.1", 0U},
      {"portable-tck-join-response-replay", 0xD351U},
      std::move(serviceOptions));
  host.start();
  writeText(directory / "port.txt", std::to_string(host.address().port));
  waitForFile(
      directory / "message-history-recovery-complete.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || (value != "recovered" && value != "resume-failed")) {
          throw std::runtime_error(
              "The TCK message-history recovery completion marker is invalid.");
        }
        return true;
      });
  if (joinedSessions.load(std::memory_order_relaxed) != 2U) {
    throw std::runtime_error(
        "A resumed Join request was processed more than once by the RTI service.");
  }
  host.stop();
  host.rethrowIfFailed();
  return 0;
}

int runPublicMessageHistoryServer(
    std::filesystem::path const& directory,
    bool startNearSequenceWrap = false) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  umbra::detail::ProcessFederationServiceHostOptions hostOptions;
  if (startNearSequenceWrap) {
    hostOptions.firstOutgoingSequenceNumberForTesting =
        umbra::detail::kMaximumTransportSequenceNumber - 4U;
  }
  ProcessFederationServiceHost host(
      registry,
      composedPortableTckDefinition(),
      {"127.0.0.1", 0U},
      {"portable-tck-message-history", 0xD352U},
      std::move(serviceOptions),
      std::move(hostOptions));
  host.start();
  writeText(directory / "port.txt", std::to_string(host.address().port));
  waitForFile(
      directory / "message-history-recovery-complete.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "recovered") {
          throw std::runtime_error(
              "The TCK message-history recovery completion marker is invalid.");
        }
        return true;
      });
  host.stop();
  host.rethrowIfFailed();
  return 0;
}

int runPublicSessionPurgeServer(std::filesystem::path const& directory) {
  umbra::test::TemporaryRidFiles ridFiles;
  auto const ridFile = ridFiles.writePrivateFile(
      "rti-timeouts.ini",
      "[rti.default]\n"
      "RTI_TIMEOUT_HEART=0.04\n"
      "RTI_TIMEOUT_PURGE=0.16\n");
  umbra::test::ScopedRidFileEnvironment ridEnvironment(ridFile);
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  ProcessFederationServiceHost host(
      registry,
      composedPortableTckDefinition(),
      {"127.0.0.1", 0U},
      {"portable-tck-session-purge", 0xD353U},
      std::move(serviceOptions));
  host.start();
  writeText(directory / "port.txt", std::to_string(host.address().port));
  waitForFile(
      directory / "message-history-recovery-complete.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "recovered") {
          throw std::runtime_error(
              "The inactive-session purge completion marker is invalid.");
        }
        return true;
      });
  host.stop();
  host.rethrowIfFailed();
  return 0;
}

int runPublicFederateReconnectTimeoutServer(
    std::filesystem::path const& directory) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  umbra::detail::ProcessFederationServiceHostOptions hostOptions{
      std::chrono::seconds(30), std::chrono::seconds(60)};
  ProcessFederationServiceHost host(
      registry,
      composedPortableTckDefinition(),
      {"127.0.0.1", 0U},
      {"portable-tck-federate-reconnect-timeout", 0xD354U},
      std::move(serviceOptions),
      std::move(hostOptions));
  host.start();
  writeText(directory / "port.txt", std::to_string(host.address().port));
  waitForFile(
      directory / "federate-reconnect-outage-ready.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "ready") {
          throw std::runtime_error(
              "The federate-reconnect outage-ready marker is invalid.");
        }
        return true;
      });
  host.stop();
  host.rethrowIfFailed();
  writeText(directory / "federate-reconnect-server-stopped.ok", "stopped\n");
  waitForFile(
      directory / "federate-reconnect-complete.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "complete") {
          throw std::runtime_error(
              "The federate-reconnect completion marker is invalid.");
        }
        return true;
      });
  return 0;
}

int runPublicFederateHeartbeatTimeoutRecoveryServer(
    std::filesystem::path const& directory) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  auto quietPhaseStarted = std::make_shared<std::atomic_bool>(false);
  umbra::detail::ProcessFederationServiceHostOptions hostOptions{
      std::chrono::milliseconds(500), std::chrono::seconds(30)};
  hostOptions.onSessionInactivatedForTesting =
      [quietPhaseStarted, directory] {
        if (quietPhaseStarted->load(std::memory_order_acquire)) {
          writeText(directory / "federate-heartbeat-inactive.ok", "inactive\n");
        }
      };
  hostOptions.onSessionResumedForTesting =
      [quietPhaseStarted, directory] {
        if (!quietPhaseStarted->load(std::memory_order_acquire)) {
          return;
        }
        writeText(directory / "federate-heartbeat-resumed.ok", "resumed\n");
  };
  ProcessFederationServiceHost host(
      registry,
      composedPortableTckDefinition(),
      {"127.0.0.1", 0U},
      {"portable-tck-federate-heartbeat-timeout", 0xD355U},
      std::move(serviceOptions),
      std::move(hostOptions));
  host.start();
  writeText(directory / "port.txt", std::to_string(host.address().port));
  waitForFile(
      directory / "federate-heartbeat-timeout-ready.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "ready") {
          throw std::runtime_error(
              "The federate-heartbeat timeout readiness marker is invalid.");
        }
        return true;
      });
  quietPhaseStarted->store(true, std::memory_order_release);
  waitForFile(
      directory / "federate-heartbeat-recovery-complete.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "complete") {
          throw std::runtime_error(
              "The federate-heartbeat recovery completion marker is invalid.");
        }
        return true;
      });
  host.stop();
  host.rethrowIfFailed();
  return 0;
}

int runPublicFederateIdleHeartbeatServer(
    std::filesystem::path const& directory) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  auto observingIdlePhase = std::make_shared<std::atomic_bool>(false);
  auto observedHeartbeatCount = std::make_shared<std::atomic<std::size_t>>(0U);
  umbra::detail::ProcessFederationServiceHostOptions hostOptions{
      std::chrono::milliseconds(500), std::chrono::seconds(30)};
  hostOptions.replyToFederateHeartbeatsForTesting =
      [observingIdlePhase, observedHeartbeatCount, directory] {
        if (observingIdlePhase->load(std::memory_order_acquire)) {
          auto const priorCount = observedHeartbeatCount->fetch_add(
              1U,
              std::memory_order_acq_rel);
          if (priorCount == 0U) {
            writeText(
                directory / "federate-idle-heartbeat-observed.ok",
                "heartbeat\n");
          } else if (priorCount == 1U) {
            writeText(
                directory / "federate-idle-heartbeat-repeated.ok",
                "heartbeat\n");
          }
        }
        return true;
      };
  hostOptions.onSessionInactivatedForTesting =
      [observingIdlePhase, directory] {
        if (observingIdlePhase->load(std::memory_order_acquire)) {
          writeText(
              directory / "federate-idle-heartbeat-inactive.ok",
              "inactive\n");
        }
      };
  ProcessFederationServiceHost host(
      registry,
      FederationDefinition{},
      {"127.0.0.1", 0U},
      {"portable-tck-federate-idle-heartbeat", 0xD356U},
      std::move(serviceOptions),
      std::move(hostOptions));
  host.start();
  writeText(directory / "port.txt", std::to_string(host.address().port));
  waitForFile(
      directory / "federate-idle-heartbeat-ready.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "ready") {
          throw std::runtime_error(
              "The federate-idle-heartbeat readiness marker is invalid.");
        }
        return true;
      });
  observingIdlePhase->store(true, std::memory_order_release);
  waitForFile(
      directory / "federate-idle-heartbeat-complete.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "complete") {
          throw std::runtime_error(
              "The federate-idle-heartbeat completion marker is invalid.");
        }
        return true;
      });
  host.stop();
  host.rethrowIfFailed();
  return 0;
}

int runPublicWebSocketTransportServer(
    std::filesystem::path const& directory) {
  EmbeddedFederationRegistry registry;
  ProcessTransportAddress address;
  address.host = "127.0.0.1";
  address.framing = ProcessTransportAddress::Framing::websocket;
  address.websocketResource = "/hla";
  ProcessFederationServiceHost host(
      registry,
      FederationDefinition{},
      std::move(address),
      {"portable-tck-websocket-binary-frames", 0U});
  host.start();
  writeText(directory / "port.txt", std::to_string(host.address().port));
  waitForFile(
      directory / "websocket-tck-complete.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "complete") {
          throw std::runtime_error(
              "The WebSocket TCK completion marker is invalid.");
        }
        return true;
      });
  host.rethrowIfFailed();
  writeText(directory / "websocket-negative-ready.ok", "ready\n");
  waitForFile(
      directory / "websocket-transport-complete.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "complete") {
          throw std::runtime_error(
              "The WebSocket transport completion marker is invalid.");
        }
        return true;
      });
  host.stop();
  // The adapter has verified that its deliberately injected text frame
  // received the required protocol close. The resulting worker exception is
  // expected; the public TCK phase was checked above before injection.
  return 0;
}

int runPublicFederateMissingRtiMessageTimeoutServer(
    std::filesystem::path const& directory) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  auto suppressHeartbeatReplies = std::make_shared<std::atomic_bool>(false);
  auto heartbeatReplySuppressed = std::make_shared<std::atomic_bool>(false);
  umbra::detail::ProcessFederationServiceHostOptions hostOptions{
      std::chrono::milliseconds(500), std::chrono::seconds(30)};
  hostOptions.replyToFederateHeartbeatsForTesting =
      [suppressHeartbeatReplies, heartbeatReplySuppressed, directory] {
        if (!suppressHeartbeatReplies->load(std::memory_order_acquire)) {
          return true;
        }
        if (!heartbeatReplySuppressed->exchange(
                true, std::memory_order_acq_rel)) {
          writeText(
              directory /
                  "federate-missing-rti-message-timeout-reply-suppressed.ok",
              "suppressed\n");
        }
        return false;
      };
  hostOptions.onSessionResumedForTesting =
      [suppressHeartbeatReplies, directory] {
        if (suppressHeartbeatReplies->load(std::memory_order_acquire)) {
          writeText(
              directory / "federate-missing-rti-message-timeout-resumed.ok",
              "resumed\n");
        }
      };
  ProcessFederationServiceHost host(
      registry,
      composedPortableTckDefinition(),
      {"127.0.0.1", 0U},
      {"portable-tck-missing-rti-message-timeout", 0xD357U},
      std::move(serviceOptions),
      std::move(hostOptions));
  host.start();
  writeText(directory / "port.txt", std::to_string(host.address().port));
  waitForFile(
      directory / "federate-missing-rti-message-timeout-ready.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "ready") {
          throw std::runtime_error(
              "The missing-RTI-message timeout readiness marker is invalid.");
        }
        return true;
      });
  suppressHeartbeatReplies->store(true, std::memory_order_release);
  waitForFile(
      directory / "federate-missing-rti-message-timeout-complete.ok",
      [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "complete") {
          throw std::runtime_error(
              "The missing-RTI-message timeout completion marker is invalid.");
        }
        return true;
      });
  host.stop();
  host.rethrowIfFailed();
  return 0;
}

// This server role is deliberately kept as a test fixture: the installed
// package smoke owns both federate processes and uses only the official public
// RTIambassador on those client sides.  The fixture supplies the private
// process service that is not itself part of the public IEEE binding yet.
void acknowledgeProcessSessionTermination(
    ProcessTransportSession& session,
    ProcessTransportServiceDispatcher::Handler const& handler,
    char const* role) {
  bool terminateSessionReceived = false;
  while (ProcessTransportServiceDispatcher::serveOne(
      session, handler, &terminateSessionReceived)) {
  }
  if (!terminateSessionReceived || !session.sendCloseAcknowledgement()) {
    throw std::runtime_error(
        std::string("The installable process fixture could not complete the ") +
        role + " Disconnect handshake.");
  }
}

void waitForProcessSmokeMarker(
    std::filesystem::path const& directory,
    char const* markerName) {
  waitForFile(
      directory / markerName,
      [markerName](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "ok") {
          throw std::runtime_error(
              std::string("The process smoke marker is invalid: ") + markerName);
        }
        return true;
      });
}

int runPublicServer(
    std::filesystem::path const& directory,
    bool connectionLoss,
    bool parameterized,
    bool objectRegistration,
    bool namedRegistration,
  bool attributeUpdate,
    bool directedRetraction,
    bool forcedResignation = false) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  bool const federateLostMomReport = std::filesystem::exists(
      directory / "federate-lost-mom-report.mode");
  bool const saveFailureDuringConnectionLoss = std::filesystem::exists(
      directory / "save-failure-during-connection-loss.mode");
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  if (saveFailureDuringConnectionLoss || federateLostMomReport) {
    std::ifstream reportDirectoryInput(
        directory / "service-report-directory.txt",
        std::ios::binary);
    std::string reportDirectory;
    std::getline(reportDirectoryInput, reportDirectory);
    if (!reportDirectory.empty() && reportDirectory.back() == '\r') {
      reportDirectory.pop_back();
    }
    if (!reportDirectoryInput || reportDirectory.empty()) {
      throw std::runtime_error(
          "The save-failure connection-loss fixture has no service-report directory configuration.");
    }
    serviceOptions.serviceReportDirectory = reportDirectory;
  }
  if (saveFailureDuringConnectionLoss) {
    serviceOptions.afterServiceReportFileAllocatedForTesting =
        [&](std::filesystem::path const& reportFile) {
          std::ofstream allocatedFiles(
              directory / "service-report-files.txt",
              std::ios::binary | std::ios::app);
          allocatedFiles << reportFile.string() << '\n';
          if (!allocatedFiles) {
            throw std::runtime_error(
                "The save-failure connection-loss fixture could not record its service-report allocation.");
          }
        };
    serviceOptions.failureDiagnosticForTesting =
        [&](std::string const& detail) {
          writeText(directory / "service-failure.txt", detail + "\n");
        };
    writeText(
        directory / "service-report-directory-loaded.txt",
        serviceOptions.serviceReportDirectory.string() + "\n");
  }
  auto definition = federateLostMomReport || saveFailureDuringConnectionLoss ||
          forcedResignation
      ? composedPortableTckDefinition()
      : composedRestaurantDefinition(directory);
  ProcessFederationService service(
      registry, std::move(definition), serviceOptions);
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  if (!listener) {
    throw std::runtime_error(
        "The installable process profile server could not open its listener.");
  }
  writeText(directory / "port.txt", std::to_string(listener->address().port));

  bool const automaticCancelPendingAcquisition = std::filesystem::exists(
      directory / "automatic-cancel-pending-acquisition.mode");
  bool const timestamped =
      std::filesystem::exists(directory / "timestamped.mode");
  bool const automaticDeleteObjects = std::filesystem::exists(
      directory / "automatic-delete-objects.mode");
  bool const automaticDeleteThenDivest = std::filesystem::exists(
      directory / "automatic-delete-then-divest.mode");
  bool const verifyDeletedObjectNameAfterDeleteThenDivest = std::filesystem::exists(
      directory / "verify-deleted-object-name-after-delete-then-divest.mode");
  std::unique_ptr<ProcessTransportSession> sender;
  std::unique_ptr<ProcessTransportSession> receiver;
  std::unique_ptr<ProcessTransportSession> survivor;
  TransportServiceMessage senderInitialRequest;
  TransportServiceMessage receiverInitialRequest;
  std::vector<std::unique_ptr<ProcessTransportSession>> initialSessions;
  initialSessions.reserve(2U);
  for (int index = 0; index < 2; ++index) {
    auto connection = listener->accept(
        nullptr,
        {"package-process-server", static_cast<std::uint64_t>(0x91U + index)},
        [](std::wstring) {},
        [](std::wstring) { return false; });
    if (!connection) {
      throw std::runtime_error(
          "The installable process profile server received no new session.");
    }
    initialSessions.push_back(
        std::make_unique<ProcessTransportSession>(std::move(connection)));
  }
  // Public RTIambassador Connect establishes each process transport before
  // create/join is invoked. Accept every expected session before waiting for
  // service traffic, or the second Connect deadlocks against this first read.
  sender = std::move(initialSessions[0]);
  receiver = std::move(initialSessions[1]);
  if (!sender->receive(senderInitialRequest) ||
      senderInitialRequest.kind != TransportServiceMessageKind::request ||
      senderInitialRequest.operation !=
          TransportServiceOperation::create_federation_execution) {
    throw std::runtime_error(
        "The installable process profile server received no initial Create request.");
  }

  auto baseSenderHandler = service.handlerFor(*sender);
  auto senderHandler = [&](TransportServiceMessage const& request) {
    return baseSenderHandler(request);
  };
  auto receiverHandler = service.handlerFor(*receiver);
  std::optional<ProcessTransportServiceDispatcher::Handler> survivorHandler;
  sendResponseForReceivedRequest(*sender, senderInitialRequest, senderHandler);
  if (!umbra::test::servePrimaryProcessRequest(*sender, senderHandler)) {
    throw std::runtime_error(
        "The installable process profile server lost observer Join.");
  }
  // CreateFederationExecution is synchronous: the member cannot issue Join
  // until the Create response has been sent and the owner has joined.
  if (!receiver->receive(receiverInitialRequest) ||
      receiverInitialRequest.kind != TransportServiceMessageKind::request ||
      receiverInitialRequest.operation !=
          TransportServiceOperation::join_federation_execution) {
    throw std::runtime_error(
        "The installable process profile server received no initial member Join request.");
  }
  sendResponseForReceivedRequest(*receiver, receiverInitialRequest, receiverHandler);
  if (automaticCancelPendingAcquisition) {
    auto connection = listener->accept(
        nullptr,
        {"package-process-server", 0x93U},
        [](std::wstring) {},
        [](std::wstring) { return false; });
    if (!connection) {
      throw std::runtime_error(
          "The installable process profile pending-acquisition server received no survivor session.");
    }
    survivor = std::make_unique<ProcessTransportSession>(std::move(connection));
    survivorHandler.emplace(service.handlerFor(*survivor));
    if (!umbra::test::servePrimaryProcessRequest(*survivor, *survivorHandler)) {
      throw std::runtime_error(
          "The installable process profile pending-acquisition server lost survivor Join.");
    }
  }

  auto const senderMember = registry.memberByName(
      L"process-execution", L"package-process-sender");
  auto const receiverMember = registry.memberByName(
      L"process-execution", L"package-process-receiver");
  auto const survivorMember = registry.memberByName(
      L"process-execution", L"package-process-receiver-survivor");
  if (forcedResignation) {
    waitForFile(
        directory / "federate-resigned-ready.ok",
        [](std::filesystem::path const& marker) {
          std::ifstream input(marker, std::ios::binary);
          std::string value;
          input >> value;
          if (!input || value != "ready") {
            throw std::runtime_error(
                "The forced-resignation fixture readiness marker is invalid.");
          }
          return true;
        });
    writeText(directory / "federate-resignation-trigger-started.ok", "started\n");
    if (!service.forceFederateResignationForTesting(
            *receiver, L"process-profile forced departure")) {
      throw std::runtime_error(
          "The process service could not apply the forced-resignation fixture control.");
    }
    writeText(directory / "federate-resignation-event-sent.ok", "sent\n");
    // Evoke may issue empty receive-order polls between the pushed event and
    // the later public Join. Keep servicing those polls until the fresh
    // joined-federate lifetime is actually established.
    bool rejoined = false;
    while (!rejoined) {
      if (!ProcessTransportServiceDispatcher::serveOne(
              *receiver,
              [&](TransportServiceMessage const& request) {
                auto const operation = request.operation;
                if (operation == TransportServiceOperation::receive_interaction ||
                    operation == TransportServiceOperation::report_service_exception ||
                    operation == TransportServiceOperation::report_failed_service_invocation ||
                    operation == TransportServiceOperation::report_successful_service_invocation ||
                    operation == TransportServiceOperation::report_successful_void_service_invocation) {
                  return receiverHandler(request);
                }
                if (operation !=
                    TransportServiceOperation::join_federation_execution) {
                  throw std::runtime_error(
                      "The forced-resignation fixture received an unexpected operation before the target's later Join.");
                }
                auto response = receiverHandler(request);
                rejoined = true;
                return response;
              })) {
        throw std::runtime_error(
            "The forced-resignation fixture lost the target's later Join.");
      }
    }
    if (!umbra::test::servePrimaryProcessRequest(*receiver, receiverHandler) ||
        !umbra::test::servePrimaryProcessRequest(*sender, senderHandler)) {
      throw std::runtime_error(
          "The forced-resignation fixture lost a later public Resign.");
    }
    acknowledgeProcessSessionTermination(
        *receiver, receiverHandler, "target");
    acknowledgeProcessSessionTermination(
        *sender, senderHandler, "survivor");
    service.detach(*sender);
    service.detach(*receiver);
    sender->connection()->close();
    receiver->connection()->close();
    writeText(directory / "server.ok", "ok\n");
    return 0;
  }
  auto serveExpectedSender = [&](TransportServiceOperation operation) {
    while (true) {
      bool expected = false;
      if (!umbra::test::servePrimaryProcessRequest(
              *sender, senderHandler,
              [&](TransportServiceMessage const& request) {
                if (request.operation ==
                        TransportServiceOperation::report_successful_service_invocation ||
                    request.operation ==
                        TransportServiceOperation::report_successful_void_service_invocation) {
                  return senderHandler(request);
                }
                if (request.operation != operation) {
                  throw std::runtime_error(
                      "The installable process profile server received an unexpected sender operation " +
                      std::to_string(static_cast<unsigned int>(request.operation)) +
                      " (expected " +
                      std::to_string(static_cast<unsigned int>(operation)) + ").");
                }
                expected = true;
                return senderHandler(request);
              })) {
        return false;
      }
      if (expected) {
        return true;
      }
    }
  };
  auto serveExpectedSenderServiceReport = [&] {
    return umbra::test::servePrimaryProcessRequest(
        *sender, senderHandler,
        [&](TransportServiceMessage const& request) {
          if (request.operation !=
                  TransportServiceOperation::report_successful_service_invocation &&
              request.operation !=
                  TransportServiceOperation::report_successful_void_service_invocation) {
            throw std::runtime_error(
                "The installable process profile server expected Send Interaction's service report.");
          }
          return senderHandler(request);
        });
  };
  auto serveExpectedReceiver = [&](TransportServiceOperation operation) {
    return umbra::test::servePrimaryProcessRequest(
        *receiver, receiverHandler,
        [&](TransportServiceMessage const& request) {
          if (request.operation != operation) {
            throw std::runtime_error(
                "The installable directed-retraction server received an unexpected receiver operation " +
                std::to_string(static_cast<unsigned int>(request.operation)) +
                " (expected " +
                std::to_string(static_cast<unsigned int>(operation)) + ").");
          }
          return receiverHandler(request);
        });
  };
  auto serveExpectedReceiverAfterEvokedPolls =
      [&](TransportServiceOperation operation) {
        while (true) {
          bool expected = false;
          if (!umbra::test::servePrimaryProcessRequest(
                  *receiver, receiverHandler,
                  [&](TransportServiceMessage const& request) {
                    if (request.operation ==
                            TransportServiceOperation::receive_interaction ||
                        request.operation ==
                            TransportServiceOperation::report_successful_service_invocation ||
                        request.operation ==
                            TransportServiceOperation::report_successful_void_service_invocation) {
                      return receiverHandler(request);
                    }
                    if (request.operation != operation) {
                      throw std::runtime_error(
                          "The installable process profile pending-acquisition server received an unexpected lost-member operation " +
                          std::to_string(static_cast<unsigned int>(request.operation)) +
                          " (expected " +
                          std::to_string(static_cast<unsigned int>(operation)) + ").");
                    }
                    expected = true;
                    return receiverHandler(request);
                  })) {
            return false;
          }
          if (expected) {
            return true;
          }
        }
      };
  auto serveExpectedSenderAfterEvokedPolls =
      [&](TransportServiceOperation operation) {
        while (true) {
          bool expected = false;
          if (!umbra::test::servePrimaryProcessRequest(
                  *sender, senderHandler,
                  [&](TransportServiceMessage const& request) {
                    if (request.operation ==
                            TransportServiceOperation::receive_interaction ||
                        request.operation ==
                            TransportServiceOperation::claim_attribute_ownership_release ||
                        request.operation ==
                            TransportServiceOperation::report_failed_service_invocation ||
                        request.operation ==
                            TransportServiceOperation::report_successful_service_invocation ||
                        request.operation ==
                            TransportServiceOperation::report_successful_void_service_invocation) {
                      return senderHandler(request);
                    }
                    if (request.operation != operation) {
                      throw std::runtime_error(
                          "The installable process profile server received unexpected sender operation " +
                          std::to_string(static_cast<unsigned int>(request.operation)) +
                          " while draining evoked callbacks.");
                    }
                    expected = true;
                    return senderHandler(request);
                  })) {
            return false;
          }
          if (expected) {
            return true;
          }
        }
      };
  // Callbacks are delivered to the public client's pushed-event queue. The
  // fixture cannot observe HLA_EVOKED callback servicing as a receive-order
  // service request, so the client writes a marker only after asserting the
  // callback (or its suppression) at the official API boundary.
  auto serveExpectedSurvivor = [&](TransportServiceOperation operation) {
    if (!survivor || !survivorHandler) {
      return false;
    }
    return umbra::test::servePrimaryProcessRequest(
        *survivor, *survivorHandler,
        [&](TransportServiceMessage const& request) {
          if (request.operation != operation) {
            throw std::runtime_error(
                "The installable process profile pending-acquisition server received an unexpected survivor operation.");
          }
          return (*survivorHandler)(request);
        });
  };
  auto serveExpectedSurvivorAfterEvokedPolls =
      [&](TransportServiceOperation operation) {
        if (!survivor || !survivorHandler) {
          return false;
        }
        while (true) {
          bool expected = false;
          if (!umbra::test::servePrimaryProcessRequest(
                  *survivor, *survivorHandler,
                  [&](TransportServiceMessage const& request) {
                    if (request.operation ==
                        TransportServiceOperation::receive_interaction) {
                      return (*survivorHandler)(request);
                    }
                    if (request.operation != operation) {
                      throw std::runtime_error(
                          "The installable process profile pending-acquisition server received an unexpected survivor operation " +
                          std::to_string(static_cast<unsigned int>(request.operation)) +
                          " (expected " +
                          std::to_string(static_cast<unsigned int>(operation)) + ").");
                    }
                    expected = true;
                    return (*survivorHandler)(request);
                  })) {
            return false;
          }
          if (expected) {
            return true;
          }
        }
      };

  auto const usesPortableTckDefinition =
      federateLostMomReport || saveFailureDuringConnectionLoss;
  auto const interactionClassName = usesPortableTckDefinition
      ? "HLAinteractionRoot.TckInteraction"
      : "HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
  auto const objectClassName = usesPortableTckDefinition
      ? "HLAobjectRoot.TckObject"
      : "HLAobjectRoot.Customer";
  auto const interactionClass = registry.interactionClassHandleFor(
      L"process-execution", interactionClassName);
  auto const objectClass = registry.objectClassHandleFor(
      L"process-execution", objectClassName);
  if (!senderMember || !receiverMember || !interactionClass || !objectClass) {
    throw std::runtime_error(
        "The installable process profile registry state is incomplete.");
  }
  if (registry.setInteractionClassPublication(
          L"process-execution", senderMember->id, *interactionClass, true) !=
          InteractionClassDeclarationStatus::applied ||
      registry.setInteractionClassSubscription(
          L"process-execution", receiverMember->id, *interactionClass, true) !=
          InteractionClassDeclarationStatus::applied) {
    throw std::runtime_error(
        "The installable process profile declarations were rejected.");
  }
  writeText(directory / "object-class.txt", std::to_string(*objectClass));
  writeText(directory / "interaction-class.txt", std::to_string(*interactionClass));

  if (automaticCancelPendingAcquisition) {
    if (!survivor || !survivorHandler || !receiverMember || !survivorMember) {
      throw std::runtime_error(
          "The installable process profile pending-acquisition member state is incomplete.");
    }
    auto const privilegeAttribute = registry.attributeHandleFor(
        L"process-execution",
        "HLAobjectRoot.Customer",
        "HLAprivilegeToDeleteObject");
    if (!privilegeAttribute) {
      throw std::runtime_error(
          "The installable process profile pending-acquisition server could not resolve the privilege attribute.");
    }
    if (!serveExpectedSender(TransportServiceOperation::get_object_class_handle) ||
        !serveExpectedReceiver(TransportServiceOperation::get_object_class_handle) ||
        !serveExpectedSurvivor(TransportServiceOperation::get_object_class_handle) ||
        !serveExpectedSender(TransportServiceOperation::get_attribute_handle) ||
        !serveExpectedReceiver(TransportServiceOperation::get_attribute_handle) ||
        !serveExpectedSurvivor(TransportServiceOperation::get_attribute_handle) ||
        !serveExpectedSender(TransportServiceOperation::publish_object_class_attributes) ||
        !serveExpectedReceiver(TransportServiceOperation::publish_object_class_attributes) ||
        !serveExpectedReceiver(TransportServiceOperation::subscribe_object_class_attributes) ||
        !serveExpectedSurvivor(TransportServiceOperation::publish_object_class_attributes) ||
        !serveExpectedSurvivor(TransportServiceOperation::subscribe_object_class_attributes) ||
        !serveExpectedSender(TransportServiceOperation::register_object_instance)) {
      throw std::runtime_error(
          "The installable process profile pending-acquisition server lost a pre-loss operation.");
    }
    // Discovery may be pushed before an evoked client needs to poll. The
    // public ownership queries delimit each recipient's callback drain.
    if (!serveExpectedReceiverAfterEvokedPolls(
            TransportServiceOperation::is_attribute_owned_by_federate) ||
        !serveExpectedSurvivorAfterEvokedPolls(
            TransportServiceOperation::is_attribute_owned_by_federate) ||
        !serveExpectedReceiver(TransportServiceOperation::attribute_ownership_acquisition) ||
        !serveExpectedReceiver(TransportServiceOperation::set_automatic_resign_directive) ||
        !serveExpectedReceiver(TransportServiceOperation::get_automatic_resign_directive)) {
      throw std::runtime_error(
          "The installable process profile pending-acquisition server lost the pending ownership setup.");
    }

    waitForFile(directory / "connection-loss-ready.ok", [](std::filesystem::path const& marker) {
      std::ifstream input(marker, std::ios::binary);
      std::string value;
      input >> value;
      if (!input || value != "ready") {
        throw std::runtime_error(
            "The installable process profile connection-loss readiness marker is invalid.");
      }
      return true;
    });
    auto const lost = registry.connectionLost(
        L"process-execution", receiverMember->id);
    if (lost.status != FederationRegistryStatus::applied) {
      throw std::runtime_error(
          "The installable process profile could not apply pending-acquisition Connection Lost.");
    }
    if (!service.dispatchConnectionLossResult(
            L"process-execution",
            std::move(lost),
            receiverMember->id)) {
      throw std::runtime_error(
          "The installable process profile could not project pending-acquisition Connection Lost callbacks.");
    }
    // Do not leave a listening socket for this intentionally lost session to
    // resume against.  The survivor and owner sessions remain established.
    listener->close();
    service.detach(*receiver);
    receiver->connection()->close();
    writeText(directory / "receiver-closed.ok", "ok\n");
    waitForFile(directory / "receiver-loss.ok", [](std::filesystem::path const& marker) {
      std::ifstream input(marker, std::ios::binary);
      std::string value;
      input >> value;
      if (!input || value != "callback-ok") {
        throw std::runtime_error(
            "The installable process profile pending-acquisition loss marker is invalid.");
      }
      return true;
    });

    if (!serveExpectedSenderAfterEvokedPolls(
            TransportServiceOperation::is_attribute_owned_by_federate) ||
        !serveExpectedSenderAfterEvokedPolls(
            TransportServiceOperation::unconditional_attribute_ownership_divestiture) ||
        !serveExpectedSurvivorAfterEvokedPolls(
            TransportServiceOperation::is_attribute_owned_by_federate) ||
        !serveExpectedSurvivor(TransportServiceOperation::resign_federation_execution) ||
        !serveExpectedSender(TransportServiceOperation::resign_federation_execution)) {
      throw std::runtime_error(
          "The installable process profile pending-acquisition server lost post-loss ownership cleanup.");
    }
    service.detach(*survivor);
    service.detach(*sender);
    survivor->connection()->close();
    sender->connection()->close();
    writeText(directory / "server.ok", "ok\n");
    return 0;
  }

  if (directedRetraction) {
    auto const directedObjectClass = registry.objectClassHandleFor(
        L"process-execution", "HLAobjectRoot.Employee.Server");
    auto const directedInteractionClass = registry.interactionClassHandleFor(
        L"process-execution", "HLAinteractionRoot.ServerAction.TakeOrder");
    auto const attribute = registry.attributeHandleFor(
        L"process-execution",
        "HLAobjectRoot.Employee.Server",
        "HLAprivilegeToDeleteObject");
    if (!directedObjectClass || !directedInteractionClass || !attribute) {
      throw std::runtime_error(
          "The installable directed-retraction server could not resolve the directed object or attribute.");
    }
    // The consumer deliberately performs the public declaration and target
    // registration sequence.  Validate that each request crosses this
    // process service boundary before the timestamped send/retract pair.
    if (!serveExpectedSender(TransportServiceOperation::get_object_class_handle) ||
        !serveExpectedSender(TransportServiceOperation::get_interaction_class_handle) ||
        !serveExpectedSender(TransportServiceOperation::get_attribute_handle) ||
        !serveExpectedSender(TransportServiceOperation::publish_object_class_attributes) ||
        !serveExpectedSender(TransportServiceOperation::publish_object_class_directed_interactions) ||
        !serveExpectedSender(TransportServiceOperation::register_object_instance) ||
        !serveExpectedReceiver(TransportServiceOperation::get_object_class_handle) ||
        !serveExpectedReceiver(TransportServiceOperation::get_attribute_handle) ||
        !serveExpectedReceiver(TransportServiceOperation::get_interaction_class_handle) ||
        !serveExpectedReceiver(TransportServiceOperation::subscribe_object_class_attributes) ||
        !serveExpectedReceiver(TransportServiceOperation::subscribe_object_class_directed_interactions)) {
      throw std::runtime_error(
          "The installable directed-retraction server lost a lookup, declaration, or registration request.");
    }
    // The public package consumer drains any queued discovery callback before
    // enabling the sender's time-regulating role.  In push mode that callback
    // may already have been captured while the receiver's lookup/declaration
    // requests were in flight, so the server continues with the sender request
    // sequence here.
    if (!serveExpectedSender(TransportServiceOperation::enable_time_regulation)) {
      throw std::runtime_error(
          "The installable directed-retraction server lost Enable Time Regulation.");
    }
    auto const published = registry.publishedObjectClassAttributeHandles(
        L"process-execution", senderMember->id, *directedObjectClass);
    if (!published || !published->contains(*attribute)) {
      throw std::runtime_error(
          "The installable directed-retraction publication was rejected.");
    }
    char const* directedStage = "sender Send Directed Interaction (positive)";
    if (!serveExpectedSender(TransportServiceOperation::send_directed_interaction)) {
      throw std::runtime_error(
          std::string("The installable directed-retraction server lost ") + directedStage + ".");
    }
    directedStage = "receiver Evoke (positive directed callback)";
    waitForProcessSmokeMarker(
        directory, "directed-positive-callback.ok");
    directedStage = "sender Retract (post-delivery)";
    if (!serveExpectedSender(TransportServiceOperation::retract)) {
      throw std::runtime_error(
          std::string("The installable directed-retraction server lost ") + directedStage + ".");
    }
    directedStage = "receiver Evoke (Request Retraction callback)";
    waitForProcessSmokeMarker(
        directory, "directed-request-retraction-callback.ok");
    directedStage = "sender Send Directed Interaction (pre-delivery retraction)";
    if (!serveExpectedSender(TransportServiceOperation::send_directed_interaction)) {
      throw std::runtime_error(
          std::string("The installable directed-retraction server lost ") + directedStage + ".");
    }
    directedStage = "sender Retract (pre-delivery)";
    if (!serveExpectedSender(TransportServiceOperation::retract)) {
      throw std::runtime_error(
          std::string("The installable directed-retraction server lost ") + directedStage + ".");
    }
    directedStage = "receiver Evoke (suppressed callback)";
    waitForProcessSmokeMarker(
        directory, "directed-suppressed-callback.ok");
    writeText(directory / "send.ok", "ok\n");
    if (!umbra::test::servePrimaryProcessRequest(*sender, senderHandler) ||
        !umbra::test::servePrimaryProcessRequest(*receiver, receiverHandler)) {
      throw std::runtime_error(
          "The installable directed-retraction server lost a public Resign.");
    }
    acknowledgeProcessSessionTermination(*receiver, receiverHandler, "receiver");
    acknowledgeProcessSessionTermination(*sender, senderHandler, "sender");
    service.detach(*sender);
    service.detach(*receiver);
    sender->connection()->close();
    receiver->connection()->close();
    writeText(directory / "server.ok", "ok\n");
    return 0;
  }

  if (namedRegistration) {
    auto const attribute = registry.attributeHandleFor(
        L"process-execution",
        "HLAobjectRoot.Customer",
        "HLAprivilegeToDeleteObject");
    if (!attribute) {
      throw std::runtime_error(
          "The installable process profile named-registration server could not resolve the object attribute.");
    }
    std::size_t reservationCount = 0U;
    std::size_t registrationCount = 0U;
    auto serveNamedSender = [&](TransportServiceOperation operation) {
      return umbra::test::servePrimaryProcessRequest(
          *sender, senderHandler,
          [&](TransportServiceMessage const& request) {
            if (request.operation != operation) {
              throw std::runtime_error(
                  "The installable process profile named-registration server received an unexpected sender operation.");
            }
            auto response = senderHandler(request);
            if (operation == TransportServiceOperation::reserve_object_instance_name &&
                response.status == TransportServiceStatus::ok) {
              auto const result =
                  umbra::detail::decodeProcessFederationReserveObjectInstanceNameResult(
                      response.payload);
              ++reservationCount;
              if (reservationCount == 1U) {
                if (!result.succeeded ||
                    result.status !=
                        umbra::detail::ObjectInstanceNameReservationStatus::applied) {
                  throw std::runtime_error(
                      "The installable named-registration server rejected the reservation.");
                }
              } else if (
                  result.status !=
                  umbra::detail::ObjectInstanceNameReservationStatus::illegal_name) {
                throw std::runtime_error(
                    "The installable named-registration server did not preserve IllegalName.");
              }
            }
            if (operation == TransportServiceOperation::register_object_instance &&
                response.status == TransportServiceStatus::ok) {
              auto const result =
                  umbra::detail::decodeProcessFederationRegisterObjectInstanceResult(
                      response.payload);
              ++registrationCount;
              if (registrationCount == 1U) {
                if (result.status !=
                        umbra::detail::ObjectInstanceRegistrationStatus::applied ||
                    result.objectInstanceHandle == 0U ||
                    result.objectInstanceName != L"package-process-named-object") {
                  throw std::runtime_error(
                      "The installable named-registration server did not preserve the named registration.");
                }
              } else if (
                  result.status !=
                  umbra::detail::ObjectInstanceRegistrationStatus::object_instance_name_in_use) {
                throw std::runtime_error(
                    "The installable named-registration server did not preserve ObjectInstanceNameInUse.");
              }
            }
            return response;
          });
    };
    if (!serveNamedSender(TransportServiceOperation::get_object_class_handle) ||
        !serveNamedSender(TransportServiceOperation::get_attribute_handle) ||
        !serveNamedSender(TransportServiceOperation::publish_object_class_attributes) ||
        !serveNamedSender(TransportServiceOperation::reserve_object_instance_name) ||
        !serveNamedSender(TransportServiceOperation::register_object_instance) ||
        !serveNamedSender(TransportServiceOperation::register_object_instance) ||
        !serveNamedSender(
            TransportServiceOperation::report_failed_service_invocation) ||
        !serveNamedSender(TransportServiceOperation::reserve_object_instance_name) ||
        !serveNamedSender(
            TransportServiceOperation::report_failed_service_invocation)) {
      throw std::runtime_error(
          "The installable process profile named-registration server lost a public operation.");
    }
    writeText(directory / "send.ok", "ok\n");
    if (!umbra::test::servePrimaryProcessRequest(*sender, senderHandler) ||
        !umbra::test::servePrimaryProcessRequest(*receiver, receiverHandler)) {
      throw std::runtime_error(
          "The installable process profile named-registration server lost a public Resign.");
    }
    acknowledgeProcessSessionTermination(*receiver, receiverHandler, "receiver");
    acknowledgeProcessSessionTermination(*sender, senderHandler, "sender");
    service.detach(*sender);
    service.detach(*receiver);
    sender->connection()->close();
    receiver->connection()->close();
    writeText(directory / "server.ok", "ok\n");
    return 0;
  }

  if (objectRegistration) {
    auto const attribute = registry.attributeHandleFor(
        L"process-execution",
        "HLAobjectRoot.Customer",
        "HLAprivilegeToDeleteObject");
    if (!attribute) {
      throw std::runtime_error(
          "The installable process profile could not resolve the object attribute.");
    }
    if (!serveExpectedSender(TransportServiceOperation::get_object_class_handle) ||
        !serveExpectedSender(TransportServiceOperation::get_attribute_handle) ||
        !serveExpectedSender(TransportServiceOperation::publish_object_class_attributes)) {
      throw std::runtime_error(
          "The installable process profile object-registration server lost lookup or publication.");
    }
    auto const published = registry.publishedObjectClassAttributeHandles(
        L"process-execution", senderMember->id, *objectClass);
    if (!published || !published->contains(*attribute)) {
      throw std::runtime_error(
          "The installable process profile object-registration publication was rejected.");
    }
    if (!serveExpectedSender(TransportServiceOperation::register_object_instance)) {
      throw std::runtime_error(
          "The installable process profile object-registration server lost registration.");
    }
    writeText(directory / "send.ok", "ok\n");
    if (!umbra::test::servePrimaryProcessRequest(*sender, senderHandler) ||
        !umbra::test::servePrimaryProcessRequest(*receiver, receiverHandler)) {
      throw std::runtime_error(
          "The installable process profile object-registration server lost a public Resign.");
    }
    acknowledgeProcessSessionTermination(*receiver, receiverHandler, "receiver");
    acknowledgeProcessSessionTermination(*sender, senderHandler, "sender");
    service.detach(*sender);
    service.detach(*receiver);
    sender->connection()->close();
    receiver->connection()->close();
    writeText(directory / "server.ok", "ok\n");
    return 0;
  }

  if (attributeUpdate) {
    auto const attribute = registry.attributeHandleFor(
        L"process-execution",
        "HLAobjectRoot.Customer",
        "HLAprivilegeToDeleteObject");
    if (!attribute) {
      throw std::runtime_error(
          "The installable process profile attribute-update server could not resolve the object attribute.");
    }
    auto serveExpectedReceiver = [&](TransportServiceOperation operation) {
      return umbra::test::servePrimaryProcessRequest(
          *receiver, receiverHandler,
          [&](TransportServiceMessage const& request) {
            if (request.operation != operation) {
              throw std::runtime_error(
                  "The installable process profile attribute-update server received an unexpected receiver operation.");
            }
            return receiverHandler(request);
          });
    };
    if (!serveExpectedReceiver(TransportServiceOperation::get_object_class_handle) ||
        !serveExpectedReceiver(TransportServiceOperation::get_attribute_handle) ||
        !serveExpectedReceiver(TransportServiceOperation::subscribe_object_class_attributes) ||
        !serveExpectedSender(TransportServiceOperation::get_object_class_handle) ||
        !serveExpectedSender(TransportServiceOperation::get_attribute_handle) ||
        !serveExpectedSender(TransportServiceOperation::publish_object_class_attributes) ||
        !serveExpectedSender(TransportServiceOperation::register_object_instance) ||
        !serveExpectedSender(TransportServiceOperation::update_attribute_values) ||
        !umbra::test::servePrimaryProcessRequest(*receiver, receiverHandler)) {
      throw std::runtime_error(
          "The installable process profile attribute-update server lost a public operation.");
    }
    writeText(directory / "send.ok", "ok\n");
    if (!umbra::test::servePrimaryProcessRequest(*sender, senderHandler) ||
        !umbra::test::servePrimaryProcessRequest(*receiver, receiverHandler)) {
      throw std::runtime_error(
          "The installable process profile attribute-update server lost a public Resign.");
    }
    acknowledgeProcessSessionTermination(*receiver, receiverHandler, "receiver");
    acknowledgeProcessSessionTermination(*sender, senderHandler, "sender");
    service.detach(*sender);
    service.detach(*receiver);
    sender->connection()->close();
    receiver->connection()->close();
    writeText(directory / "server.ok", "ok\n");
    return 0;
  }

  if (automaticDeleteThenDivest) {
    // Each socket has exactly one reader.  Discovery and ownership callbacks
    // can make Evoke issue zero or more receive polls, so fixed cross-socket
    // request ordering would deadlock before the loss-readiness marker.
    std::thread senderReader;
    std::thread receiverReader;
    std::exception_ptr senderError;
    std::exception_ptr receiverError;
    std::atomic_bool lossStarted{false};
    auto serveScript = [&](ProcessTransportSession& session,
                           ProcessTransportServiceDispatcher::Handler const& handler,
                           auto const& expected,
                           std::size_t preLossCount,
                           std::exception_ptr& error,
                           char const* sessionRole) {
      try {
        std::size_t nextOperation = 0U;
        while (nextOperation < expected.size()) {
          if (!umbra::test::servePrimaryProcessRequest(
                  session, handler,
                  [&](TransportServiceMessage const& request) {
                    if (request.operation ==
                            TransportServiceOperation::receive_interaction ||
                        request.operation ==
                            TransportServiceOperation::report_failed_service_invocation ||
                        request.operation ==
                            TransportServiceOperation::report_service_exception ||
                        request.operation ==
                            TransportServiceOperation::report_successful_service_invocation ||
                        request.operation ==
                            TransportServiceOperation::report_successful_void_service_invocation) {
                      return handler(request);
                    }
                    if (request.operation != expected[nextOperation] ||
                        (nextOperation >= preLossCount &&
                         !lossStarted.load(std::memory_order_acquire))) {
                      throw std::runtime_error(
                          "The automatic delete-then-divest fixture received an unexpected or premature operation " +
                          std::to_string(static_cast<unsigned int>(request.operation)) +
                          " (expected " +
                          std::to_string(static_cast<unsigned int>(expected[nextOperation])) +
                          ").");
                    }
                    ++nextOperation;
                    return handler(request);
                  })) {
            throw std::runtime_error(
                std::string(
                    "The automatic delete-then-divest fixture lost a public request for ") +
                sessionRole + " after " + std::to_string(nextOperation) + " of " +
                std::to_string(expected.size()) +
                " expected operations (next operation " +
                std::to_string(static_cast<unsigned int>(expected[nextOperation])) +
                ").");
          }
        }
      } catch (std::exception const& failure) {
        writeText(
            directory /
                (std::string("automatic-delete-then-divest-") +
                 sessionRole + "-reader.error"),
            failure.what());
        error = std::current_exception();
      } catch (...) {
        writeText(
            directory /
                (std::string("automatic-delete-then-divest-") +
                 sessionRole + "-reader.error"),
            "non-standard exception\n");
        error = std::current_exception();
      }
    };
    std::vector<TransportServiceOperation> senderOperations{
        TransportServiceOperation::get_object_class_handle,
        TransportServiceOperation::get_attribute_handle,
        TransportServiceOperation::publish_object_class_attributes,
        TransportServiceOperation::subscribe_object_class_attributes,
        TransportServiceOperation::register_object_instance,
        TransportServiceOperation::get_object_instance_name,
        TransportServiceOperation::unconditional_attribute_ownership_divestiture,
        TransportServiceOperation::get_object_instance_handle,
        TransportServiceOperation::is_attribute_owned_by_federate,
        TransportServiceOperation::resign_federation_execution};
    if (verifyDeletedObjectNameAfterDeleteThenDivest) {
      senderOperations.insert(
          senderOperations.begin() + 8,
          TransportServiceOperation::get_object_instance_handle);
    }
    std::array const receiverOperations{
        TransportServiceOperation::get_object_class_handle,
        TransportServiceOperation::get_attribute_handle,
        TransportServiceOperation::publish_object_class_attributes,
        TransportServiceOperation::subscribe_object_class_attributes,
        TransportServiceOperation::attribute_ownership_acquisition_if_available,
        TransportServiceOperation::is_attribute_owned_by_federate,
        TransportServiceOperation::register_object_instance,
        TransportServiceOperation::get_object_instance_name,
        TransportServiceOperation::set_automatic_resign_directive,
        TransportServiceOperation::get_automatic_resign_directive};
    try {
      senderReader = std::thread([&] {
        serveScript(
            *sender,
            senderHandler,
            senderOperations,
            7U,
            senderError,
            "sender");
      });
      receiverReader = std::thread([&] {
        serveScript(
            *receiver, receiverHandler, receiverOperations,
            receiverOperations.size(), receiverError, "receiver");
      });
      waitForFile(directory / "connection-loss-ready.ok", [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "ready") {
          throw std::runtime_error(
              "The automatic delete-then-divest fixture readiness marker is invalid.");
        }
        return true;
      });
      receiverReader.join();
      if (receiverError) {
        std::rethrow_exception(receiverError);
      }
      lossStarted.store(true, std::memory_order_release);
      // No further clients are expected after readiness.  Closing the listener
      // makes the lost member's reconnect attempts fail promptly instead of
      // stalling in an accept backlog with no server thread to service them.
      listener->close();
      auto const lost = registry.connectionLost(
          L"process-execution", receiverMember->id);
      if (lost.status != FederationRegistryStatus::applied ||
          !service.dispatchConnectionLossResult(
              L"process-execution", std::move(lost), receiverMember->id)) {
        throw std::runtime_error(
            "The automatic delete-then-divest fixture could not apply Connection Lost.");
      }
      writeText(
          directory / "automatic-delete-then-divest-sender-open-after-dispatch.txt",
          sender->connection()->open() ? "open\n" : "closed\n");
      service.detach(*receiver);
      receiver->connection()->close();
      writeText(directory / "receiver-closed.ok", "ok\n");
      waitForFile(directory / "receiver-loss.ok", [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "callback-ok") {
          throw std::runtime_error(
              "The automatic delete-then-divest fixture loss marker is invalid.");
        }
        return true;
      });
      senderReader.join();
      if (senderError) {
        std::rethrow_exception(senderError);
      }
      bool terminateSessionReceived = false;
      while (ProcessTransportServiceDispatcher::serveOne(
          *sender, senderHandler, &terminateSessionReceived)) {
      }
      if (!terminateSessionReceived || !sender->sendCloseAcknowledgement()) {
        throw std::runtime_error(
            "The automatic delete-then-divest fixture could not complete the surviving sender session termination exchange.");
      }
      service.detach(*sender);
      sender->connection()->close();
      writeText(directory / "server.ok", "ok\n");
      return 0;
    } catch (...) {
      sender->connection()->close();
      receiver->connection()->close();
      if (senderReader.joinable()) {
        senderReader.join();
      }
      if (receiverReader.joinable()) {
        receiverReader.join();
      }
      throw;
    }
  }

  if (connectionLoss) {
    std::thread automaticUnconditionalSender;
    std::exception_ptr automaticUnconditionalSenderError;
    std::atomic_bool automaticUnconditionalLossStarted{false};
    std::thread federateLostSenderReader;
    std::thread federateLostReceiverReader;
    std::exception_ptr federateLostSenderReaderError;
    std::exception_ptr federateLostReceiverReaderError;
    std::atomic_bool stopFederateLostReceiverReader{false};
    // An exception on the receiver side must not leave a joinable reader or a
    // blocked socket behind.  Normal completion joins the reader explicitly.
    struct SenderReaderCleanup final {
      std::thread& reader;
      std::shared_ptr<ProcessTransportConnection> connection;

      ~SenderReaderCleanup() {
        if (reader.joinable()) {
          connection->close();
          reader.join();
        }
      }
    } automaticUnconditionalCleanup{
        automaticUnconditionalSender, sender->connection()};
    struct ConnectionReaderCleanup final {
      std::thread& reader;
      std::shared_ptr<ProcessTransportConnection> connection;
      std::atomic_bool* stop = nullptr;

      ~ConnectionReaderCleanup() {
        if (stop != nullptr) {
          stop->store(true, std::memory_order_release);
        }
        if (reader.joinable()) {
          connection->close();
          reader.join();
        }
      }
    } federateLostSenderCleanup{
        federateLostSenderReader, sender->connection(), nullptr},
        federateLostReceiverCleanup{
            federateLostReceiverReader,
            receiver->connection(),
            &stopFederateLostReceiverReader};
    bool const automaticUnconditional = std::filesystem::exists(
        directory / "automatic-unconditional.mode");
    bool const verifyLostFederateNameAfterConnectionLoss = std::filesystem::exists(
        directory / "verify-lost-federate-name-after-connection-loss.mode");
    if (federateLostMomReport) {
      if (!serveExpectedSender(
              TransportServiceOperation::get_object_class_handle) ||
          !serveExpectedSender(
              TransportServiceOperation::get_attribute_handle) ||
          !serveExpectedSender(
              TransportServiceOperation::subscribe_object_class_attributes)) {
        throw std::runtime_error(
            "The installable process profile federate-lost MOM server lost the Federation MOM membership subscription.");
      }
      auto const federationMomObject = registry.federationMomObjectFor(
          L"process-execution");
      if (!federationMomObject ||
          !federationMomObject->knownFederateIds.contains(senderMember->id)) {
        throw std::runtime_error(
            "The process service did not commit the observer's Federation MOM discovery before membership-change delivery.");
      }
      if (!serveExpectedSenderAfterEvokedPolls(
              TransportServiceOperation::get_interaction_class_handle)) {
        throw std::runtime_error(
            "The installable process profile federate-lost MOM server lost the report-class lookup after subscribing to Federation MOM.");
      }
      for (int index = 0; index < 4; ++index) {
        if (!serveExpectedSender(TransportServiceOperation::get_parameter_handle)) {
          throw std::runtime_error(
              "The installable process profile federate-lost MOM server lost report-parameter lookup.");
        }
      }
      if (!serveExpectedSender(TransportServiceOperation::subscribe_interaction_class)) {
        throw std::runtime_error(
            "The installable process profile federate-lost MOM server lost report subscription.");
      }

      auto serveLossSequence = [&](ProcessTransportSession& session,
                                    auto& handler,
                                    std::vector<TransportServiceOperation> expected,
                                    std::exception_ptr& error,
                                    std::atomic_bool const* stopAfterSequence) {
        try {
          std::size_t nextOperation = 0U;
          while (nextOperation < expected.size()) {
            bool receivedExpected = false;
            if (!umbra::test::servePrimaryProcessRequest(
                    session,
                    handler,
                    [&](TransportServiceMessage const& request) {
                      if (request.operation ==
                              TransportServiceOperation::receive_interaction ||
                          request.operation ==
                              TransportServiceOperation::acknowledge_tso_delivery ||
                          request.operation ==
                              TransportServiceOperation::report_successful_service_invocation ||
                          request.operation ==
                              TransportServiceOperation::report_successful_void_service_invocation) {
                        return handler(request);
                      }
                      if (request.operation != expected[nextOperation]) {
                        throw std::runtime_error(
                            "The process loss TCK received operation " +
                            std::to_string(static_cast<unsigned int>(request.operation)) +
                            " before expected operation " +
                            std::to_string(static_cast<unsigned int>(expected[nextOperation])) +
                            ".");
                      }
                      ++nextOperation;
                      receivedExpected = true;
                      return handler(request);
                    })) {
              if (nextOperation != expected.size()) {
                throw std::runtime_error(
                    "A process loss TCK client disconnected before its expected service sequence completed.");
              }
              return;
            }
            if (!receivedExpected && nextOperation < expected.size()) {
              continue;
            }
          }
          while (stopAfterSequence != nullptr &&
                 !stopAfterSequence->load(std::memory_order_acquire)) {
            if (!umbra::test::servePrimaryProcessRequest(
                    session,
                    handler,
                    [&](TransportServiceMessage const& request) {
                      if (request.operation ==
                              TransportServiceOperation::receive_interaction ||
                          request.operation ==
                              TransportServiceOperation::acknowledge_tso_delivery ||
                          request.operation ==
                              TransportServiceOperation::report_successful_service_invocation ||
                          request.operation ==
                              TransportServiceOperation::report_successful_void_service_invocation) {
                        return handler(request);
                      }
                      throw std::runtime_error(
                          "The lost federate issued an unexpected service after its time-advance request.");
                    })) {
              return;
            }
          }
        } catch (...) {
          error = std::current_exception();
        }
      };

      federateLostReceiverReader = std::thread([&] {
        serveLossSequence(
            *receiver,
            receiverHandler,
            {
                TransportServiceOperation::get_interaction_class_handle,
                TransportServiceOperation::publish_interaction_class,
                TransportServiceOperation::change_interaction_order_type,
                TransportServiceOperation::enable_time_regulation,
                TransportServiceOperation::set_automatic_resign_directive,
                TransportServiceOperation::send_interaction,
                TransportServiceOperation::time_advance_request,
            },
            federateLostReceiverReaderError,
            &stopFederateLostReceiverReader);
      });
      federateLostSenderReader = std::thread([&] {
        serveLossSequence(
            *sender,
            senderHandler,
            {
                TransportServiceOperation::subscribe_interaction_class,
                TransportServiceOperation::enable_time_constrained,
                TransportServiceOperation::time_advance_request,
                TransportServiceOperation::get_transportation_type_handle,
                TransportServiceOperation::list_federation_execution_members,
                TransportServiceOperation::register_federation_synchronization_point,
                TransportServiceOperation::synchronization_point_achieved,
                TransportServiceOperation::resign_federation_execution,
                TransportServiceOperation::destroy_federation_execution,
            },
            federateLostSenderReaderError,
            nullptr);
      });
    }
    if (saveFailureDuringConnectionLoss) {
      if (!serveExpectedReceiver(
              TransportServiceOperation::get_object_class_handle) ||
          !serveExpectedReceiver(
              TransportServiceOperation::get_attribute_handle) ||
          !serveExpectedReceiver(
              TransportServiceOperation::get_attribute_handle) ||
          !serveExpectedReceiver(
              TransportServiceOperation::subscribe_object_class_attributes) ||
          !serveExpectedReceiverAfterEvokedPolls(
              TransportServiceOperation::get_object_class_name)) {
        throw std::runtime_error(
            "The save-failure connection-loss fixture lost the HLAreportServiceFile MOM subscription setup.");
      }
      // The member dispatches its pushed MOM callbacks locally. The other
      // evoked session still issues bounded receive_interaction polls while
      // the TCK waits for that reflection, so drain those polls until the
      // sender begins the reporting-switch sequence.
      if (!serveExpectedSenderAfterEvokedPolls(
              TransportServiceOperation::set_service_reporting_switch)) {
        throw std::runtime_error(
            "The save-failure connection-loss fixture lost Set Service Reporting Switch.");
      }
      if (!serveExpectedSender(
              TransportServiceOperation::set_send_service_reports_to_file_switch)) {
        throw std::runtime_error(
            "The save-failure connection-loss fixture lost Set Send Service Reports To File Switch.");
      }
      if (!serveExpectedSender(
              TransportServiceOperation::request_federation_save)) {
        throw std::runtime_error(
            "The save-failure connection-loss fixture lost Request Federation Save.");
      }
      if (!serveExpectedSenderAfterEvokedPolls(
              TransportServiceOperation::federate_save_begun) ||
          !serveExpectedReceiver(
              TransportServiceOperation::federate_save_begun)) {
        throw std::runtime_error(
            "The save-failure connection-loss fixture lost Federate Save Begun.");
      }
    }
    if (automaticUnconditional) {
      if (!serveExpectedReceiver(TransportServiceOperation::get_object_class_handle) ||
          !serveExpectedSender(TransportServiceOperation::get_object_class_handle) ||
          !serveExpectedReceiver(TransportServiceOperation::get_attribute_handle) ||
          !serveExpectedSender(TransportServiceOperation::get_attribute_handle) ||
          !serveExpectedReceiver(TransportServiceOperation::get_attribute_handle) ||
          !serveExpectedSender(TransportServiceOperation::get_attribute_handle) ||
          !serveExpectedReceiver(TransportServiceOperation::publish_object_class_attributes) ||
          !serveExpectedSender(TransportServiceOperation::publish_object_class_attributes) ||
          !serveExpectedSender(TransportServiceOperation::subscribe_object_class_attributes) ||
          !serveExpectedReceiver(TransportServiceOperation::register_object_instance) ||
          !serveExpectedReceiver(TransportServiceOperation::get_object_instance_name)) {
        throw std::runtime_error(
            "The installable process profile automatic-divestiture server lost a pre-loss operation.");
      }
      // Push delivery can finish discovery either with or without an Evoke
      // receive poll.  One sender reader owns this socket from discovery through
      // resignation so an optional poll cannot race with post-loss lookups.
      automaticUnconditionalSender = std::thread([&] {
        try {
          std::vector<TransportServiceOperation> postLossOperations{
              TransportServiceOperation::get_object_instance_handle,
              TransportServiceOperation::is_attribute_owned_by_federate,
              TransportServiceOperation::is_attribute_owned_by_federate,
              TransportServiceOperation::resign_federation_execution};
          if (verifyLostFederateNameAfterConnectionLoss) {
            postLossOperations.insert(
                postLossOperations.begin(),
                TransportServiceOperation::get_federate_name);
          }
          std::size_t nextOperation = 0U;
          while (nextOperation < postLossOperations.size()) {
            if (!umbra::test::servePrimaryProcessRequest(
                    *sender, senderHandler,
                    [&](TransportServiceMessage const& request) {
                      if (request.operation ==
                              TransportServiceOperation::receive_interaction ||
                          request.operation ==
                              TransportServiceOperation::report_successful_service_invocation ||
                          request.operation ==
                              TransportServiceOperation::report_successful_void_service_invocation) {
                        return senderHandler(request);
                      }
                      if (!automaticUnconditionalLossStarted.load(
                              std::memory_order_acquire) ||
                          request.operation != postLossOperations[nextOperation]) {
                        throw std::runtime_error(
                            "The automatic-divestiture fixture received an unexpected survivor operation or a post-loss operation before loss started.");
                      }
                      ++nextOperation;
                      return senderHandler(request);
                    })) {
              throw std::runtime_error(
                  "The automatic-divestiture fixture lost a survivor operation.");
            }
          }
        } catch (...) {
          automaticUnconditionalSenderError = std::current_exception();
        }
      });
      if (!serveExpectedReceiver(TransportServiceOperation::set_automatic_resign_directive) ||
          !serveExpectedReceiver(TransportServiceOperation::get_automatic_resign_directive)) {
        throw std::runtime_error(
            "The automatic-divestiture fixture lost the receiver directive operations.");
      }
    }
    if (automaticDeleteObjects) {
      if (!serveExpectedReceiver(TransportServiceOperation::get_object_class_handle) ||
          !serveExpectedSender(TransportServiceOperation::get_object_class_handle) ||
          !serveExpectedReceiver(TransportServiceOperation::get_attribute_handle) ||
          !serveExpectedSender(TransportServiceOperation::get_attribute_handle) ||
          !serveExpectedReceiver(TransportServiceOperation::publish_object_class_attributes) ||
          !serveExpectedSender(TransportServiceOperation::subscribe_object_class_attributes) ||
          !serveExpectedReceiver(TransportServiceOperation::register_object_instance) ||
          !serveExpectedReceiver(TransportServiceOperation::get_object_instance_name)) {
        throw std::runtime_error(
            "The installable process profile automatic-delete-objects server lost a pre-loss operation.");
      }
      // A pushed discovery may be consumed directly by Evoke without a
      // separate receive poll.  Serve the sender's next request alongside the
      // receiver's directive calls so either valid ordering can make progress.
      std::optional<TransportServiceOperation> firstSenderOperation;
      std::exception_ptr senderError;
      std::thread senderRequest([&] {
        try {
          while (!firstSenderOperation) {
            if (!umbra::test::servePrimaryProcessRequest(
                    *sender, senderHandler,
                    [&](TransportServiceMessage const& request) {
                      if (request.operation ==
                              TransportServiceOperation::report_successful_service_invocation ||
                          request.operation ==
                              TransportServiceOperation::report_successful_void_service_invocation) {
                        return senderHandler(request);
                      }
                      if (request.operation != TransportServiceOperation::receive_interaction &&
                          request.operation !=
                              TransportServiceOperation::get_object_instance_handle) {
                        throw std::runtime_error(
                            "The automatic-delete fixture received an unexpected sender request during discovery.");
                      }
                      firstSenderOperation = request.operation;
                      return senderHandler(request);
                    })) {
              throw std::runtime_error(
                  "The automatic-delete fixture lost the sender discovery request.");
            }
          }
        } catch (...) {
          senderError = std::current_exception();
        }
      });
      try {
        if (!serveExpectedReceiver(TransportServiceOperation::set_automatic_resign_directive) ||
            !serveExpectedReceiver(TransportServiceOperation::get_automatic_resign_directive)) {
          throw std::runtime_error(
              "The automatic-delete fixture lost the receiver directive requests.");
        }
        senderRequest.join();
        if (senderError) {
          std::rethrow_exception(senderError);
        }
        if (firstSenderOperation == TransportServiceOperation::receive_interaction &&
            !serveExpectedSender(TransportServiceOperation::get_object_instance_handle)) {
          throw std::runtime_error(
              "The automatic-delete fixture lost the sender object-name lookup.");
        }
      } catch (...) {
        if (senderRequest.joinable()) {
          sender->connection()->close();
          senderRequest.join();
        }
        throw;
      }
    }
    waitForFile(directory / "connection-loss-ready.ok", [](std::filesystem::path const& marker) {
      std::ifstream input(marker, std::ios::binary);
      std::string value;
      input >> value;
      if (!input || value != "ready") {
        throw std::runtime_error(
            "The installable process profile connection-loss readiness marker is invalid.");
      }
      return true;
    });
    // No further clients are expected after readiness. Close the listener
    // before injecting the endpoint loss so the faulted client's transport
    // retry cannot block on a reconnect accepted into an unserviced backlog.
    listener->close();
    // Model a real process/socket loss on the receiver side.  Apply the
    // registry's automatic-resign policy before closing the transport so the
    // surviving sender cannot route a later interaction to a stale member.
    if (automaticUnconditional) {
      automaticUnconditionalLossStarted.store(true, std::memory_order_release);
    }
    if (federateLostMomReport) {
      auto const reportPlan = registry.planFederateLostReport(
          L"process-execution", receiverMember->id);
      if (reportPlan.status != FederateLostReportStatus::applied ||
          !reportPlan.lastKnownTime ||
          reportPlan.routing.interactionClassHandle == 0U ||
          reportPlan.routing.federateParameterHandle == 0U ||
          reportPlan.routing.federateNameParameterHandle == 0U ||
          reportPlan.routing.timestampParameterHandle == 0U ||
          reportPlan.routing.faultDescriptionParameterHandle == 0U ||
          reportPlan.recipients.size() != 1U ||
          reportPlan.recipients.front().federateId != senderMember->id ||
          reportPlan.recipients.front().receivedInteractionClassHandle == 0U ||
          reportPlan.recipients.front().receivedParameterHandles.size() != 4U) {
        throw std::runtime_error(
            "The installable process profile federate-lost MOM plan was incomplete or did not select the subscribed surviving observer.");
      }
    }
    bool lossApplied = false;
    if (federateLostMomReport) {
      auto const partition = service.reportFederationPartition(
          L"process-execution",
          {{senderMember->id}, {receiverMember->id}},
          L"Process endpoint segment partition");
      if (!partition.applied ||
          partition.continuingFederateIds !=
              std::vector<std::uint64_t>{senderMember->id} ||
          partition.lostFederateIds !=
              std::vector<std::uint64_t>{receiverMember->id}) {
        throw std::runtime_error(
            "The RTI did not select one segment and mark every other segment federate lost.");
      }
      stopFederateLostReceiverReader.store(true, std::memory_order_release);
      receiver->connection()->close();
      if (federateLostReceiverReader.joinable()) {
        federateLostReceiverReader.join();
      }
      if (federateLostReceiverReaderError) {
        std::rethrow_exception(federateLostReceiverReaderError);
      }
      lossApplied = true;
    } else {
      lossApplied = [&] {
            auto const lost = registry.connectionLost(
                L"process-execution", receiverMember->id);
            return lost.status == FederationRegistryStatus::applied &&
                service.dispatchConnectionLossResult(
                    L"process-execution", std::move(lost), receiverMember->id);
          }();
    }
    if (!lossApplied) {
      throw std::runtime_error(
          "The installable process profile could not project receiver Connection Lost callbacks.");
    }
    service.detach(*receiver);
    receiver->connection()->close();
    writeText(directory / "receiver-closed.ok", "ok\n");
    if (federateLostMomReport) {
      waitForFile(directory / "receiver-loss.ok", [](std::filesystem::path const& marker) {
        std::ifstream input(marker, std::ios::binary);
        std::string value;
        input >> value;
        if (!input || value != "callback-ok") {
          throw std::runtime_error(
              "The installable process profile federate-lost MOM callback marker is invalid.");
        }
        return true;
      });
      if (federateLostSenderReader.joinable()) {
        federateLostSenderReader.join();
      }
      if (federateLostSenderReaderError) {
        std::rethrow_exception(federateLostSenderReaderError);
      }
      bool terminateSessionReceived = false;
      while (ProcessTransportServiceDispatcher::serveOne(
          *sender, senderHandler, &terminateSessionReceived)) {
      }
      if (!terminateSessionReceived || !sender->sendCloseAcknowledgement()) {
        throw std::runtime_error(
            "The federate-lost MOM fixture could not complete the surviving federate session termination exchange.");
      }
      service.detach(*sender);
      sender->connection()->close();
      writeText(directory / "server.ok", "ok\n");
      return 0;
    }
    waitForFile(directory / "receiver-loss.ok", [](std::filesystem::path const& marker) {
      std::ifstream input(marker, std::ios::binary);
      std::string value;
      input >> value;
      if (!input || value != "callback-ok") {
        throw std::runtime_error(
            "The installable process profile receiver loss marker is invalid.");
      }
      return true;
    });

    if (automaticUnconditional) {
      automaticUnconditionalSender.join();
      if (automaticUnconditionalSenderError) {
        std::rethrow_exception(automaticUnconditionalSenderError);
      }
      bool terminateSessionReceived = false;
      while (ProcessTransportServiceDispatcher::serveOne(
          *sender, senderHandler, &terminateSessionReceived)) {
      }
      if (!terminateSessionReceived || !sender->sendCloseAcknowledgement()) {
        throw std::runtime_error(
            "The installable process profile automatic-divestiture fixture could not complete the surviving federate session termination exchange.");
      }
      service.detach(*sender);
      sender->connection()->close();
      writeText(directory / "server.ok", "ok\n");
      return 0;
    }
    if (automaticDeleteObjects) {
      if (!serveExpectedSenderAfterEvokedPolls(
              TransportServiceOperation::get_object_instance_handle) ||
          !serveExpectedSender(
              TransportServiceOperation::report_failed_service_invocation) ||
          !serveExpectedSender(TransportServiceOperation::resign_federation_execution)) {
        throw std::runtime_error(
            "The installable process profile automatic-delete-objects server lost a post-loss operation.");
      }
      service.detach(*sender);
      sender->connection()->close();
      writeText(directory / "server.ok", "ok\n");
      return 0;
    }
    // The surviving public sender remains usable after the peer disappears:
    // inspect the membership cleanup, resolve the class, send a no-recipient
    // interaction, then resign normally.
    if (!serveExpectedSenderAfterEvokedPolls(
            TransportServiceOperation::list_federation_execution_members)) {
      throw std::runtime_error(
          "The installable process profile loss server lost the survivor membership query.");
    }
    // The connection-loss TCK next proves that the sole survivor can complete
    // a federation-wide synchronized operation. Let those public requests
    // cross the same fixture boundary before the existing interaction check.
    if (!serveExpectedSenderAfterEvokedPolls(
            TransportServiceOperation::register_federation_synchronization_point) ||
        !serveExpectedSenderAfterEvokedPolls(
            TransportServiceOperation::synchronization_point_achieved)) {
      throw std::runtime_error(
          "The installable process profile loss server lost survivor synchronization operations.");
    }
    if (!serveExpectedSenderAfterEvokedPolls(
            TransportServiceOperation::get_interaction_class_handle) ||
        !serveExpectedSenderAfterEvokedPolls(
            TransportServiceOperation::send_interaction) ||
        !serveExpectedSenderServiceReport()) {
      throw std::runtime_error(
          "The installable process profile loss server lost lookup, Send Interaction, or its successful-service report.");
    }
    writeText(directory / "send.ok", "ok\n");
    if (!serveExpectedSender(
            TransportServiceOperation::set_service_reporting_switch) ||
        !serveExpectedSender(
            TransportServiceOperation::set_send_service_reports_to_file_switch) ||
        !serveExpectedSender(
            TransportServiceOperation::resign_federation_execution)) {
      throw std::runtime_error(
          "The installable process profile loss server lost report-switch shutdown or sender Resign.");
    }
    bool terminateSessionReceived = false;
    while (ProcessTransportServiceDispatcher::serveOne(
        *sender, senderHandler, &terminateSessionReceived)) {
    }
    if (!terminateSessionReceived || !sender->sendCloseAcknowledgement()) {
      throw std::runtime_error(
          "The installable process profile loss server could not complete the surviving sender session termination exchange.");
    }
    service.detach(*sender);
    sender->connection()->close();
    writeText(directory / "server.ok", "ok\n");
    return 0;
  }

  // Keep every public lookup on the service boundary rather than manufacturing
  // handles in the package consumer. The parameterized mode adds the object
  // class and parameter lookups before the shared Send Interaction request.
  if (!serveExpectedSender(TransportServiceOperation::get_interaction_class_handle)) {
    throw std::runtime_error(
        "The installable process profile server lost the interaction-class lookup.");
  }
  if (parameterized &&
      (!serveExpectedSender(TransportServiceOperation::get_object_class_handle) ||
       !serveExpectedSender(TransportServiceOperation::get_parameter_handle))) {
    throw std::runtime_error(
        "The installable process profile parameterized server lost a lookup.");
  }
  if (!serveExpectedSender(TransportServiceOperation::send_interaction)) {
    throw std::runtime_error(
        "The installable process profile server lost Send Interaction.");
  }
  if (!timestamped && !serveExpectedSenderServiceReport()) {
    throw std::runtime_error(
        "The installable process profile server lost Send Interaction's successful-service report.");
  }
  // The public receiver's Evoke drains the pushed event frame locally; it does
  // not guarantee a trailing receive poll after that callback is returned.
  // Move directly to the client's next public services instead of waiting for
  // a request the callback path is not required to issue.
  writeText(directory / "send.ok", "ok\n");

  // Both public clients resign through the official RTIambassador before the
  // fixture closes their sockets.  This keeps the package run on the normal
  // lifecycle path instead of relying on destructor cleanup.
  if (!umbra::test::servePrimaryProcessRequest(*sender, senderHandler) ||
      !umbra::test::servePrimaryProcessRequest(*receiver, receiverHandler)) {
    throw std::runtime_error(
        "The installable process profile server lost a public Resign.");
  }
  acknowledgeProcessSessionTermination(*receiver, receiverHandler, "receiver");
  acknowledgeProcessSessionTermination(*sender, senderHandler, "sender");
  service.detach(*sender);
  service.detach(*receiver);
  sender->connection()->close();
  receiver->connection()->close();
  writeText(directory / "server.ok", "ok\n");
  return 0;
}

// Public ownership service-report TCK cases have two or three independent
// ambassadors depending on whether a separate MOM observer is required. Serve
// each process session on its own worker so lookups, service calls, and callback
// drains can interleave as they do for an external coordinator.
int runPublicOwnershipServiceReportServer(
    std::filesystem::path const& directory,
    std::size_t clientCount,
    std::string const& fixtureName) {
  if (clientCount < 2U || clientCount > 3U) {
    throw std::runtime_error("Unsupported ownership service-report client count.");
  }
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto const serviceOptions = makeProcessServiceOptions(fomContext);
  ProcessFederationService service(
      registry, composedRestaurantDefinition(directory), serviceOptions);
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  if (!listener) {
    throw std::runtime_error(
        "The installable Confirm Divestiture server could not open its listener.");
  }
  writeText(directory / "port.txt", std::to_string(listener->address().port));

  std::vector<std::unique_ptr<ProcessTransportSession>> sessions(clientCount);
  std::vector<TransportServiceMessage> firstRequests(clientCount);
  for (std::size_t index = 0U; index < sessions.size(); ++index) {
    auto connection = listener->accept(
        nullptr,
        {"package-process-ownership-service-report-server",
         static_cast<std::uint64_t>(0xA1U + index)},
        [](std::wstring) {},
        [](std::wstring) { return false; });
    if (!connection) {
      throw std::runtime_error(
          "The installable " + fixtureName + " server lost a client connection.");
    }
    sessions[index] = std::make_unique<ProcessTransportSession>(connection);
    if (!sessions[index]->receive(firstRequests[index]) ||
        firstRequests[index].kind != TransportServiceMessageKind::request ||
        (firstRequests[index].operation !=
             TransportServiceOperation::create_federation_execution &&
         firstRequests[index].operation !=
             TransportServiceOperation::join_federation_execution)) {
      throw std::runtime_error(
          "The installable " + fixtureName +
          " server received an unexpected initial federation operation.");
    }
  }

  std::optional<std::size_t> createIndex;
  for (std::size_t index = 0U; index < sessions.size(); ++index) {
    if (firstRequests[index].operation ==
        TransportServiceOperation::create_federation_execution) {
      if (createIndex) {
        throw std::runtime_error(
            "The installable " + fixtureName +
            " server received multiple federation Create requests.");
      }
      createIndex = index;
    }
  }
  if (!createIndex) {
    throw std::runtime_error(
        "The installable " + fixtureName +
        " server received no federation Create request.");
  }
  auto const createHandler = service.handlerFor(*sessions[*createIndex]);
  sendResponseForReceivedRequest(
      *sessions[*createIndex], firstRequests[*createIndex], createHandler);
  for (std::size_t index = 0U; index < sessions.size(); ++index) {
    if (index == *createIndex) {
      continue;
    }
    auto const joinHandler = service.handlerFor(*sessions[index]);
    sendResponseForReceivedRequest(
        *sessions[index], firstRequests[index], joinHandler);
  }

  std::vector<std::exception_ptr> failures(sessions.size());
  std::vector<std::thread> workers(sessions.size());
  for (std::size_t index = 0U; index < sessions.size(); ++index) {
    auto handler = service.handlerFor(*sessions[index]);
    workers[index] = std::thread(
        [&, index, handler = std::move(handler)]() mutable {
          try {
            while (umbra::test::servePrimaryProcessRequest(
                *sessions[index], handler)) {
            }
          } catch (...) {
            failures[index] = std::current_exception();
          }
          service.detach(*sessions[index]);
          sessions[index]->connection()->close();
        });
  }
  for (auto& worker : workers) {
    worker.join();
  }
  for (auto const& failure : failures) {
    if (failure) {
      std::rethrow_exception(failure);
    }
  }
  writeText(directory / "server.ok", "ok\n");
  return 0;
}

// The save/restore package lane deliberately uses one installed public
// RTIambassador and one process endpoint.  Keeping this choreography separate
// from the two-federate interaction lanes makes its callback ordering and
// service-operation contract directly queryable without introducing a second
// client whose lifecycle could mask a save/restore defect.
int runPublicSaveRestoreServer(
    std::filesystem::path const& directory,
    bool restoreFailure,
    bool restoreAbort,
    bool restoreStatus) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto serviceOptions = makeProcessServiceOptions(fomContext);
  // Keep the save/restore choreography on the deterministic pull boundary;
  // each callback drain below must correspond to an explicit
  // receive_interaction request, matching the native process lifecycle case.
  serviceOptions.pushReceiveOrderEvents = false;
  ProcessFederationService service(
      registry, composedRestaurantDefinition(directory), serviceOptions);
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  if (!listener) {
    throw std::runtime_error(
        "The installable save/restore profile server could not open its listener.");
  }
  writeText(directory / "port.txt", std::to_string(listener->address().port));

  auto connection = listener->accept(
      nullptr,
      {"package-process-save-restore-server", 0x94U},
      [](std::wstring) {},
      [](std::wstring) { return false; });
  if (!connection) {
    throw std::runtime_error(
        "The installable save/restore profile server received no session.");
  }
  ProcessTransportSession session(connection);
  auto handler = service.handlerFor(session);
  auto serveExpected = [&](TransportServiceOperation operation,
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
      TransportServiceOperation::create_federation_execution,
      "The installable save/restore profile server lost Create.");
  serveExpected(
      TransportServiceOperation::join_federation_execution,
      "The installable save/restore profile server lost Join.");
  serveExpected(
      TransportServiceOperation::request_federation_save,
      "The installable save/restore profile server lost Request Federation Save.");
  serveExpected(
      TransportServiceOperation::receive_interaction,
      "The installable save/restore profile server lost save-initiation polling.");
  serveExpected(
      TransportServiceOperation::federate_save_begun,
      "The installable save/restore profile server lost Federate Save Begun.");
  serveExpected(
      TransportServiceOperation::federate_save_complete,
      "The installable save/restore profile server lost Federate Save Complete.");
  serveExpected(
      TransportServiceOperation::receive_interaction,
      "The installable save/restore profile server lost save-completion polling.");
  serveExpected(
      TransportServiceOperation::request_federation_restore,
      "The installable save/restore profile server lost Request Federation Restore.");
  serveExpected(
      TransportServiceOperation::receive_interaction,
      "The installable save/restore profile server lost restore-request polling.");
  serveExpected(
      TransportServiceOperation::receive_interaction,
      "The installable save/restore profile server lost restore-begin polling.");
  serveExpected(
      TransportServiceOperation::receive_interaction,
      "The installable save/restore profile server lost restore-initiation polling.");
  if (restoreStatus) {
    serveExpected(
        TransportServiceOperation::query_federation_restore_status,
        "The installable save/restore-status profile server lost Query Federation Restore Status.");
    serveExpected(
        TransportServiceOperation::receive_interaction,
        "The installable save/restore-status profile server lost restore-status polling.");
    serveExpected(
        TransportServiceOperation::federate_restore_complete,
        "The installable save/restore-status profile server lost Federate Restore Complete.");
    serveExpected(
        TransportServiceOperation::receive_interaction,
        "The installable save/restore-status profile server lost restore-completion polling.");
  } else {
    serveExpected(
        restoreAbort
            ? TransportServiceOperation::abort_federation_restore
            : (restoreFailure
                   ? TransportServiceOperation::federate_restore_not_complete
                   : TransportServiceOperation::federate_restore_complete),
        restoreAbort
            ? "The installable save/restore-abort profile server lost Abort Federation Restore."
            : (restoreFailure
                   ? "The installable save/restore-failure profile server lost Federate Restore Not Complete."
                   : "The installable save/restore profile server lost Federate Restore Complete."));
    serveExpected(
        TransportServiceOperation::receive_interaction,
        restoreAbort
            ? "The installable save/restore-abort profile server lost restore-abort polling."
            : (restoreFailure
                   ? "The installable save/restore-failure profile server lost restore-failure polling."
                   : "The installable save/restore profile server lost restore-completion polling."));
  }
  serveExpected(
      TransportServiceOperation::resign_federation_execution,
      "The installable save/restore profile server lost Resign.");

  acknowledgeProcessSessionTermination(
      session, handler, "save/restore sender");
  service.detach(session);
  session.connection()->close();
  writeText(directory / "server.ok", "ok\n");
  return 0;
}

int runSender(std::filesystem::path const& directory) {
  auto const port = readPort(directory / "port.txt");
  ProcessFederationClient client(
      {"127.0.0.1", port}, {"process-probe-sender", 0x81U});
  client.createFederationExecution(L"process-execution");
  auto const joinResult = client.joinFederationExecution(
      L"process-execution",
      L"process-probe-sender",
      L"process-probe-sender");
  writeText(directory / "sender-id.txt", std::to_string(joinResult.federateId));
  auto const interactionClass = readHandle(directory / "interaction-class.txt");
  std::vector<std::uint8_t> const payload{0x50U, 0x52U, 0x4fU, 0x42U};
  auto const sendResult = client.sendInteraction(
      L"process-execution",
      joinResult.federateId,
      interactionClass,
      {},
      payload);
  if (sendResult.recipientCount != 1U) {
    throw std::runtime_error("The process probe Send Interaction had the wrong fanout.");
  }
  client.close();
  writeText(directory / "sender.ok", "ok\n");
  return 0;
}

int runReceiver(std::filesystem::path const& directory) {
  auto const port = readPort(directory / "port.txt");
  ProcessFederationClient client(
      {"127.0.0.1", port}, {"process-probe-receiver", 0x82U});
  auto const joinResult = client.joinFederationExecution(
      L"process-execution",
      L"process-probe-receiver",
      L"process-probe-receiver");
  if (joinResult.federateId == 0U) {
    throw std::runtime_error("The process probe receiver Join returned no identity.");
  }
  auto const interactionClass = readHandle(directory / "interaction-class.txt");
  auto const senderId = readHandle(directory / "sender-id.txt");
  std::vector<std::uint8_t> const expectedPayload{0x50U, 0x52U, 0x4fU, 0x42U};
  ProbeFederateAmbassador ambassador;
  // The server emits a pushed event after Send Interaction.  Its arrival and
  // the client's background dispatch are concurrent with this receiver, so
  // wait at the evoked callback boundary rather than sampling either queue.
  client.attachCallbackBridge(ambassador);
  static_cast<void>(client.evokeOne(std::chrono::seconds(3)));
  if (!ambassador.received) {
    throw std::runtime_error("The process probe callback was not delivered.");
  }
  auto const transportationValue =
      rti1516_2025::umbra_binding_detail::standardTransportationTypeValue(
          L"HLAreliable");
  if (!transportationValue || !ambassador.received ||
      ambassador.interactionClassHandle !=
          rti1516_2025::umbra_binding_detail::makeInteractionClassHandle(
              interactionClass) ||
      ambassador.transportationTypeHandle !=
          rti1516_2025::umbra_binding_detail::makeTransportationTypeHandle(
              *transportationValue) ||
      ambassador.producingFederateHandle !=
          rti1516_2025::umbra_binding_detail::makeFederateHandle(
              senderId) ||
      ambassador.parameterCount != 0U ||
      ambassador.tag != expectedPayload || ambassador.hasOptionalSentRegions) {
    throw std::runtime_error("The process probe official callback was not preserved.");
  }
  client.close();
  writeText(directory / "receiver.ok", "callback-ok\n");
  return 0;
}

int runPublicNmrCrossListenerCoordinatorServer(
    std::filesystem::path const& directory) {
  EmbeddedFederationRegistry registry;
  ProcessFomPreparationContext fomContext;
  auto service = std::make_shared<ProcessFederationService>(
      registry,
      composedRestaurantDefinition(directory),
      makeProcessServiceOptions(fomContext));
  ProcessFederationServiceHost publisherHost(
      service,
      {"127.0.0.1", 0U},
      {"process-tso-cross-service-sender", 0xB851U});
  ProcessFederationServiceHost requesterHost(
      service,
      {"127.0.0.1", 0U},
      {"process-tso-cross-service-receiver", 0xB852U});
  publisherHost.start();
  requesterHost.start();
  writeText(
      directory / "publisher-port.txt",
      std::to_string(publisherHost.address().port) + "\n");
  writeText(
      directory / "requester-port.txt",
      std::to_string(requesterHost.address().port) + "\n");

  try {
    static_cast<void>(waitForFile(
        directory / "nmr-cross-listener-complete.ok",
        [](std::filesystem::path const& marker) {
          std::ifstream input(marker, std::ios::binary);
          std::string value;
          input >> value;
          if (!input || value != "ok") {
            throw std::runtime_error(
                "The NMR cross-listener completion marker is invalid.");
          }
          return true;
        }));
  } catch (...) {
    publisherHost.stop();
    requesterHost.stop();
    throw;
  }
  publisherHost.stop();
  requesterHost.stop();
  publisherHost.rethrowIfFailed();
  requesterHost.rethrowIfFailed();
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 3) {
    return 2;
  }
  auto const directory = std::filesystem::path(argv[2]);
  try {
    if (std::string(argv[1]) == "server") {
      return runServer(directory);
    }
    if (std::string(argv[1]) == "coordinator-runtime") {
      return runProcessFederationServiceRuntimeProbe(directory);
    }
    if (std::string(argv[1]) == "coordinator-client") {
      return runProcessFederationServiceClientProbe(directory);
    }
    if (std::string(argv[1]) == "public-server") {
      return runPublicServer(directory, false, false, false, false, false, false);
    }
    if (std::string(argv[1]) == "public-server-forced-resignation") {
      return runPublicServer(
          directory, false, false, false, false, false, false, true);
    }
    if (std::string(argv[1]) == "public-server-nmr-cross-listener") {
      return runPublicNmrCrossListenerCoordinatorServer(directory);
    }
    if (std::string(argv[1]) == "public-server-loss") {
      return runPublicServer(directory, true, false, false, false, false, false);
    }
    if (std::string(argv[1]) == "public-server-join-response-replay") {
      return runPublicJoinResponseReplayServer(directory);
    }
    if (std::string(argv[1]) == "public-server-message-history") {
      return runPublicMessageHistoryServer(directory);
    }
    if (std::string(argv[1]) ==
        "public-server-message-history-sequence-wrap") {
      return runPublicMessageHistoryServer(directory, true);
    }
    if (std::string(argv[1]) == "public-server-session-purge") {
      return runPublicSessionPurgeServer(directory);
    }
    if (std::string(argv[1]) == "public-server-federate-reconnect-timeout") {
      return runPublicFederateReconnectTimeoutServer(directory);
    }
    if (std::string(argv[1]) ==
        "public-server-federate-heartbeat-timeout-recovery") {
      return runPublicFederateHeartbeatTimeoutRecoveryServer(directory);
    }
    if (std::string(argv[1]) == "public-server-federate-idle-heartbeat") {
      return runPublicFederateIdleHeartbeatServer(directory);
    }
    if (std::string(argv[1]) == "public-server-websocket-transport") {
      return runPublicWebSocketTransportServer(directory);
    }
    if (std::string(argv[1]) ==
        "public-server-secure-websocket-transport") {
      return umbra::test::runTlsSecureWebSocketServiceFixture(directory);
    }
    if (std::string(argv[1]) ==
        "public-server-tls-encryption-only-transport") {
      return umbra::test::runTlsEncryptionOnlyServiceFixture(directory);
    }
    if (std::string(argv[1]) ==
        "public-server-tls-server-validation-transport") {
      return umbra::test::runTlsServerValidationServiceFixture(directory);
    }
    if (std::string(argv[1]) == "public-server-tls-default-port-transport") {
      return umbra::test::runTlsDefaultPortServiceFixture(directory);
    }
    if (std::string(argv[1]) == "public-server-tls-alternate-port-transport") {
      return umbra::test::runTlsAlternatePortServiceFixture(directory);
    }
    if (std::string(argv[1]) ==
        "public-server-federate-missing-rti-message-timeout") {
      return runPublicFederateMissingRtiMessageTimeoutServer(directory);
    }
    if (std::string(argv[1]) == "public-server-parameterized") {
      return runPublicServer(directory, false, true, false, false, false, false);
    }
    if (std::string(argv[1]) == "public-server-object-registration") {
      return runPublicServer(directory, false, false, true, false, false, false);
    }
    if (std::string(argv[1]) == "public-server-named-registration") {
      return runPublicServer(directory, false, false, false, true, false, false);
    }
    if (std::string(argv[1]) == "public-server-attribute-update") {
      return runPublicServer(directory, false, false, false, false, true, false);
    }
    if (std::string(argv[1]) == "public-server-directed-retraction") {
      return runPublicServer(directory, false, false, false, false, false, true);
    }
    if (std::string(argv[1]) == "public-server-confirm-divestiture") {
      return runPublicOwnershipServiceReportServer(
          directory, 3U, "Confirm Divestiture");
    }
    if (std::string(argv[1]) == "public-server-query-ownership") {
      return runPublicOwnershipServiceReportServer(
          directory, 2U, "Query Attribute Ownership");
    }
    if (std::string(argv[1]) == "public-server-cancel-ownership-acquisition") {
      return runPublicOwnershipServiceReportServer(
          directory, 3U, "Cancel Attribute Ownership Acquisition");
    }
    if (std::string(argv[1]) == "public-server-save-restore") {
      return runPublicSaveRestoreServer(directory, false, false, false);
    }
    if (std::string(argv[1]) == "public-server-save-restore-failure") {
      return runPublicSaveRestoreServer(directory, true, false, false);
    }
    if (std::string(argv[1]) == "public-server-save-restore-abort") {
      return runPublicSaveRestoreServer(directory, false, true, false);
    }
    if (std::string(argv[1]) == "public-server-save-restore-status") {
      return runPublicSaveRestoreServer(directory, false, false, true);
    }
    if (std::string(argv[1]) == "sender") {
      return runSender(directory);
    }
    if (std::string(argv[1]) == "receiver") {
      return runReceiver(directory);
    }
    if (std::string(argv[1]) == "tso-authority") {
      return runAuthoritativeTsoService(directory, argv[1]);
    }
    if (std::string(argv[1]) == "tso-sender") {
      return runAuthoritativeTsoSender(directory, argv[1]);
    }
    if (std::string(argv[1]) == "tso-receiver") {
      return runAuthoritativeTsoReceiver(directory, argv[1]);
    }
    if (std::string(argv[1]) == "tso-tara-sender") {
      return runAuthoritativeTsoSender(
          directory, argv[1], "tso-tara-receiver", 6);
    }
    if (std::string(argv[1]) == "tso-tara-receiver") {
      return runAuthoritativeTaraTsoReceiver(directory, argv[1]);
    }
    if (std::string(argv[1]) == "tso-galt-release-sender") {
      return runAuthoritativeTsoSender(
          directory,
          argv[1],
          "tso-galt-release-receiver",
          5,
          3,
          true,
          true);
    }
    if (std::string(argv[1]) == "tso-galt-release-receiver") {
      return runAcknowledgedTsoTarReceiver(directory, argv[1]);
    }
    if (std::string(argv[1]) == "no-tso-coordinator-authority") {
      return runAuthoritativeTsoService(directory, argv[1], false, true);
    }
    if (std::string(argv[1]) == "no-tso-coordinator-regulator" ||
        std::string(argv[1]) == "no-tso-coordinator-requester") {
      return umbra::test::runNoTsoCoordinatorClientProbe(directory, argv[1]);
    }
    if (std::string(argv[1]) == "delete-tso-nmr-authority" ||
        std::string(argv[1]) == "delete-tso-nmra-authority" ||
        std::string(argv[1]) == "delete-tso-tara-authority") {
      return runAuthoritativeTsoService(directory, argv[1]);
    }
    if (std::string(argv[1]) == "delete-tso-nmr-sender" ||
        std::string(argv[1]) == "delete-tso-nmr-receiver" ||
        std::string(argv[1]) == "delete-tso-nmra-sender" ||
        std::string(argv[1]) == "delete-tso-nmra-receiver" ||
        std::string(argv[1]) == "delete-tso-tara-sender" ||
        std::string(argv[1]) == "delete-tso-tara-receiver") {
      return umbra::test::runDeleteTsoCoordinatorClientProbe(directory, argv[1]);
    }
    if (std::string(argv[1]) == "delete-tso-nmr-sender" ||
        std::string(argv[1]) == "delete-tso-nmr-receiver" ||
        std::string(argv[1]) == "delete-tso-nmra-sender" ||
        std::string(argv[1]) == "delete-tso-nmra-receiver") {
      return umbra::test::runDeleteTsoCoordinatorClientProbe(directory, argv[1]);
    }
    if (std::string(argv[1]) == "directed-tso-nmra-authority" ||
        std::string(argv[1]) == "directed-tso-nmr-authority" ||
        std::string(argv[1]) == "directed-tso-tara-authority") {
      return runAuthoritativeTsoService(directory, argv[1]);
    }
    if (std::string(argv[1]) == "directed-tso-tara-sender") {
      return runAuthoritativeDirectedTsoSender(directory, argv[1], false, true);
    }
    if (std::string(argv[1]) == "directed-tso-tara-receiver") {
      return runAuthoritativeDirectedTsoReceiver(directory, argv[1], false, true);
    }
    if (std::string(argv[1]) == "directed-tso-nmra-sender") {
      return runAuthoritativeDirectedTsoSender(directory, argv[1], false);
    }
    if (std::string(argv[1]) == "directed-tso-nmra-receiver") {
      return runAuthoritativeDirectedTsoReceiver(directory, argv[1], false);
    }
    if (std::string(argv[1]) == "directed-tso-nmr-sender") {
      return runAuthoritativeDirectedTsoSender(directory, argv[1], true);
    }
    if (std::string(argv[1]) == "directed-tso-nmr-receiver") {
      return runAuthoritativeDirectedTsoReceiver(directory, argv[1], true);
    }
    if (std::string(argv[1]) == "tcd-authority") {
      return runDisableTcdTsoAuthority(directory, argv[1]);
    }
    if (std::string(argv[1]) == "tcd-sender") {
      return runDisableTcdTsoSender(directory, argv[1]);
    }
    if (std::string(argv[1]) == "tcd-receiver") {
      return runDisableTcdTsoReceiver(directory, argv[1]);
    }
    if (std::string(argv[1]) == "attribute-tso-authority") {
      return runAuthoritativeAttributeTsoAuthority(directory, argv[1]);
    }
    if (std::string(argv[1]) == "attribute-tso-sender") {
      return runAuthoritativeAttributeTsoSender(directory, argv[1], false);
    }
    if (std::string(argv[1]) == "attribute-tso-receiver") {
      return runAuthoritativeAttributeTsoReceiver(directory, argv[1], false);
    }
    if (std::string(argv[1]) == "attribute-tso-nmr-authority") {
      return runAuthoritativeAttributeTsoAuthority(directory, argv[1]);
    }
    if (std::string(argv[1]) == "attribute-tso-nmr-sender") {
      return runAuthoritativeAttributeTsoSender(directory, argv[1], true);
    }
    if (std::string(argv[1]) == "attribute-tso-nmr-receiver") {
      return runAuthoritativeAttributeTsoReceiver(directory, argv[1], true);
    }
    if (std::string(argv[1]) == "attribute-tso-tara-authority") {
      return runAuthoritativeAttributeTsoAuthority(directory, argv[1]);
    }
    if (std::string(argv[1]) == "attribute-tso-tara-sender") {
      return runAuthoritativeAttributeTsoSender(
          directory, argv[1], false, true);
    }
    if (std::string(argv[1]) == "attribute-tso-tara-receiver") {
      return runAuthoritativeAttributeTsoReceiver(
          directory, argv[1], false, true);
    }
    if (std::string(argv[1]) == "class-attribute-response-authority") {
      return runAuthoritativeAttributeTsoAuthority(directory, argv[1]);
    }
    if (std::string(argv[1]) == "class-attribute-response-provider") {
      return runClassAttributeResponseProvider(directory, argv[1]);
    }
    if (std::string(argv[1]) == "class-attribute-response-requester") {
      return runClassAttributeResponseRequester(directory, argv[1]);
    }
  } catch (std::exception const& error) {
    try {
      writeText(directory / (std::string(argv[1]) + ".error"), error.what());
    } catch (...) {
    }
    return 1;
  } catch (rti1516_2025::Exception const& error) {
    try {
      auto narrow = [](std::wstring const& value) {
        std::string result;
        result.reserve(value.size());
        for (wchar_t character : value) {
          result.push_back(character >= 0 && character <= 0x7f
                  ? static_cast<char>(character)
                  : '?');
        }
        return result;
      };
      writeText(
          directory / (std::string(argv[1]) + ".error"),
          narrow(error.name()) + ": " + narrow(error.what()));
    } catch (...) {
    }
    return 1;
  }
  return 2;
}
