#include <catch2/catch_test_macros.hpp>

#include "internal/fom/hla_names.hpp"
#include "hla_test_names.hpp"

#include <RTI/NullFederateAmbassador.h>
#include <RTI/RTI1516.h>

#include <atomic>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#ifndef UMBRA_SOURCE_DIRECTORY
#error "The focused transportation-type control test requires the Umbra source directory."
#endif

namespace {

namespace standard_hla = umbra::detail::hla::wide;
namespace fixture_hla = umbra::test::hla::wide;

using rti1516_2025::AttributeHandle;
using rti1516_2025::AttributeHandleSet;
using rti1516_2025::FederateHandle;
using rti1516_2025::HLA_EVOKED;
using rti1516_2025::InteractionClassHandle;
using rti1516_2025::ObjectClassHandle;
using rti1516_2025::ObjectInstanceHandle;
using rti1516_2025::RTIambassador;
using rti1516_2025::RTIambassadorFactory;
using rti1516_2025::TransportationTypeHandle;

class TransportationFederateAmbassador final
    : public rti1516_2025::NullFederateAmbassador {
 public:
  struct Discovery final {
    ObjectInstanceHandle objectInstance;
    ObjectClassHandle objectClass;
    std::wstring objectInstanceName;
    FederateHandle producingFederate;
  };

  struct AttributeChange final {
    ObjectInstanceHandle objectInstance;
    AttributeHandleSet attributes;
    TransportationTypeHandle transportationType;
  };

  struct AttributeQuery final {
    ObjectInstanceHandle objectInstance;
    AttributeHandle attribute;
    TransportationTypeHandle transportationType;
  };

  struct InteractionChange final {
    InteractionClassHandle interactionClass;
    TransportationTypeHandle transportationType;
  };

  struct InteractionQuery final {
    FederateHandle federate;
    InteractionClassHandle interactionClass;
    TransportationTypeHandle transportationType;
  };

  struct InteractionDelivery final {
    InteractionClassHandle interactionClass;
    TransportationTypeHandle transportationType;
    FederateHandle producingFederate;
  };

  void discoverObjectInstance(
      ObjectInstanceHandle const& objectInstance,
      ObjectClassHandle const& objectClass,
      std::wstring const& objectInstanceName,
      FederateHandle const& producingFederate) override {
    discoveries.push_back({
        objectInstance,
        objectClass,
        objectInstanceName,
        producingFederate,
    });
  }

  void confirmAttributeTransportationTypeChange(
      ObjectInstanceHandle const& objectInstance,
      AttributeHandleSet const& attributes,
      TransportationTypeHandle const& transportationType) override {
    attributeChanges.push_back({objectInstance, attributes, transportationType});
  }

  void reportAttributeTransportationType(
      ObjectInstanceHandle const& objectInstance,
      AttributeHandle const& attribute,
      TransportationTypeHandle const& transportationType) override {
    attributeQueries.push_back({objectInstance, attribute, transportationType});
  }

  void confirmInteractionTransportationTypeChange(
      InteractionClassHandle const& interactionClass,
      TransportationTypeHandle const& transportationType) override {
    interactionChanges.push_back({interactionClass, transportationType});
  }

  void reportInteractionTransportationType(
      FederateHandle const& federate,
      InteractionClassHandle const& interactionClass,
      TransportationTypeHandle const& transportationType) override {
    interactionQueries.push_back({federate, interactionClass, transportationType});
  }

  void receiveInteraction(
      InteractionClassHandle const& interactionClass,
      rti1516_2025::ParameterHandleValueMap const&,
      rti1516_2025::VariableLengthData const&,
      TransportationTypeHandle const& transportationType,
      FederateHandle const& producingFederate,
      rti1516_2025::RegionHandleSet const*) override {
    interactionDeliveries.push_back({
        interactionClass,
        transportationType,
        producingFederate,
    });
  }

  std::vector<Discovery> discoveries;
  std::vector<AttributeChange> attributeChanges;
  std::vector<AttributeQuery> attributeQueries;
  std::vector<InteractionChange> interactionChanges;
  std::vector<InteractionQuery> interactionQueries;
  std::vector<InteractionDelivery> interactionDeliveries;
};

std::unique_ptr<RTIambassador> makeRti() {
  RTIambassadorFactory factory;
  return factory.createRTIambassador();
}

std::wstring nextFederationName() {
  static std::atomic_uint64_t sequence{0U};
  return L"focused-attribute-transportation-control-" +
      std::to_wstring(sequence.fetch_add(1U, std::memory_order_relaxed));
}

}  // namespace

TEST_CASE(
    "Embedded focused attribute transportation control preserves declared FOM defaults",
    "[integration][development-profile][federation-management][transportation]"
    "[transportation-management][custom-transportation]"
    "[custom-transportation-type-control]"
    "[unowned-attribute-transportation-fallback]"
    "[rti.service.get-object-class-handle][rti.service.get-attribute-handle]"
    "[rti.service.get-transportation-type-handle]"
    "[rti.service.publish-object-class-attributes]"
    "[rti.service.subscribe-object-class-attributes]"
    "[rti.service.change-default-attribute-transportation-type]"
    "[rti.service.register-object-instance]"
    "[rti.service.request-attribute-transportation-type-change]"
    "[rti.service.query-attribute-transportation-type]"
    "[rti.service.evoke-callback]"
    "[federate.callback.discover-object-instance]"
    "[federate.callback.confirm-attribute-transportation-type-change]"
    "[federate.callback.report-attribute-transportation-type]") {
  TransportationFederateAmbassador ownerReports;
  TransportationFederateAmbassador peerReports;
  auto owner = makeRti();
  auto peer = makeRti();
  auto const federationName = nextFederationName();
  auto const testData =
      std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "cpp" / "tests" / "data";
  std::vector<std::wstring> const fomModules{
      (testData / "transportation-reference-consumer-fom.xml").wstring(),
      (testData / "transportation-reference-provider-fom.xml").wstring(),
  };

  REQUIRE_NOTHROW(owner->connect(ownerReports, HLA_EVOKED));
  REQUIRE_NOTHROW(peer->connect(peerReports, HLA_EVOKED));
  REQUIRE_NOTHROW(owner->createFederationExecution(
      federationName,
      fomModules,
      standard_hla::mom::integer64_time));
  FederateHandle ownerHandle;
  REQUIRE_NOTHROW(ownerHandle = owner->joinFederationExecution(
      L"focused-attribute-transportation-owner",
      L"owner",
      federationName));
  REQUIRE_NOTHROW(peer->joinFederationExecution(
      L"focused-attribute-transportation-peer",
      L"peer",
      federationName));
  auto const drainOwnerCallbacks = [&] {
    bool delivered = false;
    while (owner->evokeCallback(0.0)) {
      delivered = true;
    }
    return delivered;
  };

  auto const ownerObjectClass = owner->getObjectClassHandle(
      fixture_hla::fom::transportation_fixture_object);
  auto const peerObjectClass = peer->getObjectClassHandle(
      fixture_hla::fom::transportation_fixture_object);
  auto const ownerAttribute = owner->getAttributeHandle(
      ownerObjectClass,
      fixture_hla::fixture::umbra_transportation_fixture_attribute);
  auto const peerAttribute = peer->getAttributeHandle(
      peerObjectClass,
      fixture_hla::fixture::umbra_transportation_fixture_attribute);
  auto const reliable = owner->getTransportationTypeHandle(
      standard_hla::mom::reliable);
  auto const custom = owner->getTransportationTypeHandle(
      fixture_hla::fixture::umbra_transportation_fixture);
  REQUIRE(ownerObjectClass.isValid());
  REQUIRE(peerObjectClass.isValid());
  REQUIRE(ownerAttribute.isValid());
  REQUIRE(peerAttribute.isValid());
  REQUIRE(reliable.isValid());
  REQUIRE(custom.isValid());
  REQUIRE(custom != reliable);

  REQUIRE_NOTHROW(owner->publishObjectClassAttributes(
      ownerObjectClass,
      AttributeHandleSet{ownerAttribute}));
  REQUIRE_NOTHROW(peer->subscribeObjectClassAttributes(
      peerObjectClass,
      AttributeHandleSet{peerAttribute}));

  // The first object captures the standard override; the second object
  // captures the later custom default. Existing instances are not rewritten.
  REQUIRE_NOTHROW(owner->changeDefaultAttributeTransportationType(
      ownerObjectClass,
      AttributeHandleSet{ownerAttribute},
      reliable));
  ObjectInstanceHandle firstObject;
  REQUIRE_NOTHROW(firstObject = owner->registerObjectInstance(ownerObjectClass));
  while (peer->evokeCallback(0.0)) {
  }
  REQUIRE(peerReports.discoveries.size() == 1U);
  REQUIRE(peerReports.discoveries.front().objectClass == peerObjectClass);

  REQUIRE_NOTHROW(owner->changeDefaultAttributeTransportationType(
      ownerObjectClass,
      AttributeHandleSet{ownerAttribute},
      custom));
  ObjectInstanceHandle secondObject;
  REQUIRE_NOTHROW(secondObject = owner->registerObjectInstance(ownerObjectClass));
  while (peer->evokeCallback(0.0)) {
  }
  REQUIRE(peerReports.discoveries.size() == 2U);

  REQUIRE_NOTHROW(owner->queryAttributeTransportationType(
      secondObject,
      ownerAttribute));
  static_cast<void>(drainOwnerCallbacks());
  REQUIRE(ownerReports.attributeQueries.size() == 1U);
  REQUIRE(ownerReports.attributeQueries.back().objectInstance == secondObject);
  REQUIRE(ownerReports.attributeQueries.back().attribute == ownerAttribute);
  REQUIRE(ownerReports.attributeQueries.back().transportationType == custom);

  // The instance-level request commits at the confirmation callback boundary.
  REQUIRE_NOTHROW(owner->requestAttributeTransportationTypeChange(
      firstObject,
      AttributeHandleSet{ownerAttribute},
      custom));
  REQUIRE(ownerReports.attributeChanges.empty());
  static_cast<void>(drainOwnerCallbacks());
  REQUIRE(ownerReports.attributeChanges.size() == 1U);
  REQUIRE(ownerReports.attributeChanges.front().objectInstance == firstObject);
  REQUIRE(ownerReports.attributeChanges.front().attributes ==
          AttributeHandleSet{ownerAttribute});
  REQUIRE(ownerReports.attributeChanges.front().transportationType == custom);

  REQUIRE_NOTHROW(owner->queryAttributeTransportationType(
      firstObject,
      ownerAttribute));
  static_cast<void>(drainOwnerCallbacks());
  REQUIRE(ownerReports.attributeQueries.size() == 2U);
  REQUIRE(ownerReports.attributeQueries.back().objectInstance == firstObject);
  REQUIRE(ownerReports.attributeQueries.back().transportationType == custom);

  // The FOM declares the custom transportation type, but a later class-default
  // override gives this new instance reliable transport. Once the owner
  // divests it, a peer query must report the FDD value, not the stale instance
  // value that applied while the attribute was owned.
  REQUIRE_NOTHROW(owner->changeDefaultAttributeTransportationType(
      ownerObjectClass,
      AttributeHandleSet{ownerAttribute},
      reliable));
  ObjectInstanceHandle unownedFallbackObject;
  REQUIRE_NOTHROW(unownedFallbackObject =
                      owner->registerObjectInstance(ownerObjectClass));
  while (peer->evokeCallback(0.0)) {
  }
  REQUIRE(peerReports.discoveries.size() == 3U);
  REQUIRE_NOTHROW(owner->queryAttributeTransportationType(
      unownedFallbackObject,
      ownerAttribute));
  static_cast<void>(drainOwnerCallbacks());
  REQUIRE(ownerReports.attributeQueries.size() == 3U);
  REQUIRE(ownerReports.attributeQueries.back().objectInstance == unownedFallbackObject);
  REQUIRE(ownerReports.attributeQueries.back().attribute == ownerAttribute);
  REQUIRE(ownerReports.attributeQueries.back().transportationType == reliable);
  REQUIRE_NOTHROW(owner->unconditionalAttributeOwnershipDivestiture(
      unownedFallbackObject,
      AttributeHandleSet{ownerAttribute},
      rti1516_2025::VariableLengthData{}));
  REQUIRE_NOTHROW(peer->queryAttributeTransportationType(
      unownedFallbackObject,
      peerAttribute));
  while (peer->evokeCallback(0.0)) {
  }
  REQUIRE(peerReports.attributeQueries.size() == 1U);
  REQUIRE(peerReports.attributeQueries.back().objectInstance == unownedFallbackObject);
  REQUIRE(peerReports.attributeQueries.back().attribute == peerAttribute);
  REQUIRE(peerReports.attributeQueries.back().transportationType == custom);

  // The peer can query the public state, but its query does not alter the
  // owner's prior transportation-change callback ledger.
  REQUIRE(peerReports.attributeChanges.empty());
  REQUIRE_NOTHROW(peer->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(owner->resignFederationExecution(
      rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
  REQUIRE_NOTHROW(owner->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(peer->disconnect());
  REQUIRE_NOTHROW(owner->disconnect());
}

TEST_CASE(
    "Unsupported custom transportation falls back by reliability for declarations and requests",
    "[integration][development-profile][federation-management][transportation]"
    "[custom-transportation][transportation-fallback][2025]"
    "[rti.service.query-attribute-transportation-type]"
    "[rti.service.request-attribute-transportation-type-change]"
    "[rti.service.query-interaction-transportation-type]"
    "[rti.service.request-interaction-transportation-type-change]"
    "[federate.callback.report-attribute-transportation-type]"
    "[federate.callback.confirm-attribute-transportation-type-change]"
    "[federate.callback.report-interaction-transportation-type]"
    "[federate.callback.confirm-interaction-transportation-type-change]"
    "[federate.callback.receive-interaction]") {
  TransportationFederateAmbassador ownerReports;
  TransportationFederateAmbassador peerReports;
  auto owner = makeRti();
  auto peer = makeRti();
  auto const federationName = nextFederationName();
  auto const testData =
      std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "cpp" / "tests" / "data";
  std::vector<std::wstring> const fomModules{
      (testData / "transportation-reference-consumer-fom.xml").wstring(),
      (testData / "transportation-reference-provider-fom.xml").wstring(),
  };
  auto const configuration = rti1516_2025::RtiConfiguration::createConfiguration()
                                .withAdditionalSettings(
                                    L"unsupportedTransportationTypes="
                                    L"UmbraTransportationFixture,"
                                    L"UmbraBestEffortTransportationFixture");

  auto const connection = owner->connect(ownerReports, HLA_EVOKED, configuration);
  REQUIRE(connection.additionalSettingsResult == rti1516_2025::SETTINGS_APPLIED);
  REQUIRE_NOTHROW(peer->connect(peerReports, HLA_EVOKED));
  REQUIRE_NOTHROW(owner->createFederationExecution(
      federationName,
      fomModules,
      standard_hla::mom::integer64_time));
  rti1516_2025::FederateHandle ownerHandle;
  REQUIRE_NOTHROW(ownerHandle = owner->joinFederationExecution(
      L"transport-fallback-owner", L"owner", federationName));
  REQUIRE_NOTHROW(peer->joinFederationExecution(
      L"transport-fallback-peer", L"peer", federationName));

  auto const objectClass = owner->getObjectClassHandle(
      fixture_hla::fom::transportation_fixture_object);
  auto const reliableAttribute = owner->getAttributeHandle(
      objectClass,
      fixture_hla::fixture::umbra_transportation_fixture_attribute);
  auto const bestEffortAttribute = owner->getAttributeHandle(
      objectClass,
      fixture_hla::fom::best_effort_transportation_attribute);
  auto const interaction = owner->getInteractionClassHandle(
      fixture_hla::fom::transportation_fixture_interaction);
  auto const reliable = owner->getTransportationTypeHandle(
      standard_hla::mom::reliable);
  auto const bestEffort = owner->getTransportationTypeHandle(
      standard_hla::mom::best_effort);
  auto const customReliable = owner->getTransportationTypeHandle(
      fixture_hla::fixture::umbra_transportation_fixture);
  auto const customBestEffort = owner->getTransportationTypeHandle(
      fixture_hla::fixture::umbra_best_effort_transportation_fixture);
  REQUIRE(reliable.isValid());
  REQUIRE(bestEffort.isValid());
  REQUIRE(customReliable.isValid());
  REQUIRE(customBestEffort.isValid());
  REQUIRE(customReliable != reliable);
  REQUIRE(customBestEffort != bestEffort);
  REQUIRE(owner->getTransportationTypeName(customReliable) ==
      fixture_hla::fixture::umbra_transportation_fixture);
  REQUIRE(owner->getTransportationTypeName(customBestEffort) ==
      L"UmbraBestEffortTransportationFixture");

  auto const attributes = rti1516_2025::AttributeHandleSet{
      reliableAttribute,
      bestEffortAttribute,
  };
  REQUIRE_NOTHROW(owner->publishObjectClassAttributes(objectClass, attributes));
  REQUIRE_NOTHROW(peer->subscribeObjectClassAttributes(objectClass, attributes));
  REQUIRE_NOTHROW(owner->publishInteractionClass(interaction));
  REQUIRE_NOTHROW(peer->subscribeInteractionClass(interaction));
  rti1516_2025::ObjectInstanceHandle objectInstance;
  REQUIRE_NOTHROW(objectInstance = owner->registerObjectInstance(objectClass));

  auto const evokeAll = [](RTIambassador& rti) {
    while (rti.evokeCallback(0.0)) {
    }
  };
  REQUIRE_NOTHROW(owner->queryAttributeTransportationType(
      objectInstance,
      reliableAttribute));
  REQUIRE_NOTHROW(owner->queryAttributeTransportationType(
      objectInstance,
      bestEffortAttribute));
  evokeAll(*owner);
  REQUIRE(ownerReports.attributeQueries.size() == 2U);
  REQUIRE(ownerReports.attributeQueries[0].attribute == reliableAttribute);
  REQUIRE(ownerReports.attributeQueries[0].transportationType == reliable);
  REQUIRE(ownerReports.attributeQueries[1].attribute == bestEffortAttribute);
  REQUIRE(ownerReports.attributeQueries[1].transportationType == bestEffort);

  REQUIRE_NOTHROW(owner->requestAttributeTransportationTypeChange(
      objectInstance,
      rti1516_2025::AttributeHandleSet{reliableAttribute},
      customBestEffort));
  evokeAll(*owner);
  REQUIRE(ownerReports.attributeChanges.size() == 1U);
  REQUIRE(ownerReports.attributeChanges.back().transportationType == bestEffort);
  REQUIRE_NOTHROW(owner->queryAttributeTransportationType(
      objectInstance,
      reliableAttribute));
  evokeAll(*owner);
  REQUIRE(ownerReports.attributeQueries.size() == 3U);
  REQUIRE(ownerReports.attributeQueries.back().transportationType == bestEffort);

  REQUIRE_NOTHROW(owner->queryInteractionTransportationType(ownerHandle, interaction));
  evokeAll(*owner);
  REQUIRE(ownerReports.interactionQueries.size() == 1U);
  REQUIRE(ownerReports.interactionQueries.back().transportationType == reliable);
  REQUIRE_NOTHROW(owner->requestInteractionTransportationTypeChange(
      interaction,
      customBestEffort));
  evokeAll(*owner);
  REQUIRE(ownerReports.interactionChanges.size() == 1U);
  REQUIRE(ownerReports.interactionChanges.back().transportationType == bestEffort);

  REQUIRE_NOTHROW(owner->sendInteraction(
      interaction,
      rti1516_2025::ParameterHandleValueMap{},
      rti1516_2025::VariableLengthData{}));
  evokeAll(*peer);
  REQUIRE(peerReports.interactionDeliveries.size() == 1U);
  REQUIRE(peerReports.interactionDeliveries.front().transportationType == bestEffort);

  REQUIRE_NOTHROW(peer->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(owner->resignFederationExecution(
      rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
  REQUIRE_NOTHROW(owner->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(peer->disconnect());
  REQUIRE_NOTHROW(owner->disconnect());
}
