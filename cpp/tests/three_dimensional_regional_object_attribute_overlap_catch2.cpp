#include <catch2/catch_test_macros.hpp>

#include "internal/fom/hla_names.hpp"
#include "restaurant_fom_test_fixture.hpp"
#include "hla_test_names.hpp"

#include <RTI/NullFederateAmbassador.h>
#include <RTI/RTI1516.h>

#include <atomic>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#ifndef UMBRA_SOURCE_DIRECTORY
#error "The three-dimensional DDM test requires the Umbra source directory."
#endif

namespace {

namespace standard_hla = umbra::detail::hla::wide;
namespace fixture_hla = umbra::test::hla::wide;
using rti1516_2025::AttributeHandle;
using rti1516_2025::AttributeHandleSet;
using rti1516_2025::AttributeHandleSetRegionHandleSetPairVector;
using rti1516_2025::AttributeHandleValueMap;
using rti1516_2025::DimensionHandle;
using rti1516_2025::DimensionHandleSet;
using rti1516_2025::FederateHandle;
using rti1516_2025::HLA_EVOKED;
using rti1516_2025::ObjectClassHandle;
using rti1516_2025::ObjectInstanceHandle;
using rti1516_2025::RTIambassador;
using rti1516_2025::RTIambassadorFactory;
using rti1516_2025::RangeBounds;
using rti1516_2025::RegionHandle;
using rti1516_2025::RegionHandleSet;
using rti1516_2025::TransportationTypeHandle;
using rti1516_2025::VariableLengthData;

std::wstring nextFederationName() {
  static std::atomic_uint64_t sequence{0U};
  return L"three-dimensional-regional-object-attribute-overlap-" +
      std::to_wstring(sequence.fetch_add(1U, std::memory_order_relaxed));
}

class ReportingFederateAmbassador final
    : public rti1516_2025::NullFederateAmbassador {
 public:
  struct AttributeReflectionReport final {
    ObjectInstanceHandle objectInstance;
    AttributeHandleValueMap attributeValues;
    TransportationTypeHandle transportationType;
    FederateHandle producingFederate;
    bool sentRegionsSupplied = false;
    RegionHandleSet sentRegions;
  };

  void discoverObjectInstance(
      ObjectInstanceHandle const& objectInstance,
      ObjectClassHandle const&,
      std::wstring const&,
      FederateHandle const&) override {
    objectDiscoveryReports.push_back(objectInstance);
  }

  void reflectAttributeValues(
      ObjectInstanceHandle const& objectInstance,
      AttributeHandleValueMap const& attributeValues,
      VariableLengthData const&,
      TransportationTypeHandle const& transportationType,
      FederateHandle const& producingFederate,
      RegionHandleSet const* optionalSentRegions) override {
    attributeReflectionReports.push_back({
        objectInstance,
        attributeValues,
        transportationType,
        producingFederate,
        optionalSentRegions != nullptr,
        optionalSentRegions == nullptr ? RegionHandleSet{} : *optionalSentRegions,
    });
  }

  std::vector<ObjectInstanceHandle> objectDiscoveryReports;
  std::vector<AttributeReflectionReport> attributeReflectionReports;
};

std::unique_ptr<RTIambassador> makeRti() {
  RTIambassadorFactory factory;
  return factory.createRTIambassador();
}

void drainCallbacks(RTIambassador& rti) {
  for (int pass = 0; pass != 128; ++pass) {
    if (!rti.evokeCallback(0.0)) {
      break;
    }
  }
}

}  // namespace

TEST_CASE(
    "Embedded three-dimensional regional object attributes require complete overlap",
    "[integration][development-profile][federation-management][ddm]"
    "[rti.service.register-object-instance-with-regions]"
    "[rti.service.subscribe-object-class-attributes-with-regions]"
    "[rti.service.update-attribute-values]"
    "[federate.callback.discover-object-instance]"
    "[federate.callback.reflect-attribute-values]") {
  ReportingFederateAmbassador publisherReports;
  ReportingFederateAmbassador subscriberReports;
  auto publisher = makeRti();
  auto subscriber = makeRti();
  auto const federationName = nextFederationName();
  auto const fomModule = (std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "cpp" /
                          "tests" / "data" /
                          "three-dimensional-regional-object-fom.xml")
                             .wstring();

  REQUIRE_NOTHROW(publisher->connect(publisherReports, HLA_EVOKED));
  REQUIRE_NOTHROW(subscriber->connect(subscriberReports, HLA_EVOKED));
  REQUIRE_NOTHROW(publisher->createFederationExecution(
      federationName,
      fomModule,
      standard_hla::mom::integer64_time));
  REQUIRE_NOTHROW(publisher->joinFederationExecution(
      L"regional-object-3d-publisher",
      L"publisher",
      federationName));
  REQUIRE_NOTHROW(subscriber->joinFederationExecution(
      L"regional-object-3d-subscriber",
      L"subscriber",
      federationName));

  auto const objectClass = publisher->getObjectClassHandle(
      fixture_hla::fom::three_dimensional_regional_object);
  auto const valueAttribute =
      publisher->getAttributeHandle(objectClass, fixture_hla::fixture::value);
  auto const xDimension =
      publisher->getDimensionHandle(fixture_hla::fixture::umbra_region_x);
  auto const yDimension =
      publisher->getDimensionHandle(fixture_hla::fixture::umbra_region_y);
  auto const zDimension =
      publisher->getDimensionHandle(fixture_hla::fixture::umbra_region_z);
  REQUIRE(objectClass.isValid());
  REQUIRE(valueAttribute.isValid());
  REQUIRE(xDimension.isValid());
  REQUIRE(yDimension.isValid());
  REQUIRE(zDimension.isValid());
  REQUIRE(publisher->getAvailableDimensionsForObjectClass(objectClass) ==
          DimensionHandleSet{xDimension, yDimension, zDimension});
  AttributeHandleSet const valueOnly{valueAttribute};
  REQUIRE_NOTHROW(publisher->publishObjectClassAttributes(objectClass, valueOnly));

  auto const publisherRegion = publisher->createRegion(
      DimensionHandleSet{xDimension, yDimension, zDimension});
  auto const subscriberX =
      subscriber->getDimensionHandle(fixture_hla::fixture::umbra_region_x);
  auto const subscriberY =
      subscriber->getDimensionHandle(fixture_hla::fixture::umbra_region_y);
  auto const subscriberZ =
      subscriber->getDimensionHandle(fixture_hla::fixture::umbra_region_z);
  auto const subscriberRegion = subscriber->createRegion(
      DimensionHandleSet{subscriberX, subscriberY, subscriberZ});
  REQUIRE_NOTHROW(publisher->setRangeBounds(
      publisherRegion,
      xDimension,
      RangeBounds(0UL, 5UL)));
  REQUIRE_NOTHROW(publisher->setRangeBounds(
      publisherRegion,
      yDimension,
      RangeBounds(0UL, 2UL)));
  REQUIRE_NOTHROW(publisher->setRangeBounds(
      publisherRegion,
      zDimension,
      RangeBounds(0UL, 1UL)));
  REQUIRE_NOTHROW(subscriber->setRangeBounds(
      subscriberRegion,
      subscriberX,
      RangeBounds(0UL, 5UL)));
  REQUIRE_NOTHROW(subscriber->setRangeBounds(
      subscriberRegion,
      subscriberY,
      RangeBounds(0UL, 2UL)));
  REQUIRE_NOTHROW(subscriber->setRangeBounds(
      subscriberRegion,
      subscriberZ,
      RangeBounds(0UL, 1UL)));
  REQUIRE_NOTHROW(publisher->commitRegionModifications(
      RegionHandleSet{publisherRegion}));
  REQUIRE_NOTHROW(subscriber->commitRegionModifications(
      RegionHandleSet{subscriberRegion}));

  AttributeHandleSetRegionHandleSetPairVector const publisherPair{{
      valueOnly,
      RegionHandleSet{publisherRegion},
  }};
  AttributeHandleSetRegionHandleSetPairVector const subscriberPair{{
      AttributeHandleSet{
          subscriber->getAttributeHandle(
              objectClass, fixture_hla::fixture::value)},
      RegionHandleSet{subscriberRegion},
  }};
  REQUIRE_NOTHROW(subscriber->setConveyRegionDesignatorSetsSwitch(true));
  REQUIRE_NOTHROW(subscriber->subscribeObjectClassAttributesWithRegions(
      objectClass,
      subscriberPair));
  ObjectInstanceHandle const objectInstance =
      publisher->registerObjectInstanceWithRegions(objectClass, publisherPair);
  REQUIRE(objectInstance.isValid());
  REQUIRE_FALSE(subscriber->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(subscriberReports.objectDiscoveryReports.size() == 1U);

  auto update = [&](unsigned char value) {
    AttributeHandleValueMap values;
    values.emplace(valueAttribute, VariableLengthData(&value, 1));
    REQUIRE_NOTHROW(publisher->updateAttributeValues(
        objectInstance,
        values,
        VariableLengthData()));
    REQUIRE_FALSE(subscriber->evokeMultipleCallbacks(0.0, 0.0));
  };
  update(0x10);
  REQUIRE(subscriberReports.attributeReflectionReports.size() == 1U);
  REQUIRE(subscriberReports.attributeReflectionReports.back().sentRegionsSupplied);
  REQUIRE(subscriberReports.attributeReflectionReports.back().sentRegions.size() == 1U);

  auto expectSuppressed = [&](DimensionHandle const& dimension,
                              RangeBounds const& disjoint,
                              DimensionHandle const& restoreDimension) {
    REQUIRE_NOTHROW(publisher->setRangeBounds(
        publisherRegion,
        dimension,
        disjoint));
    REQUIRE_NOTHROW(publisher->commitRegionModifications(
        RegionHandleSet{publisherRegion}));
    update(0x20);
    REQUIRE(subscriberReports.attributeReflectionReports.size() == 1U);
    REQUIRE_NOTHROW(publisher->setRangeBounds(
        publisherRegion,
        restoreDimension,
        restoreDimension == xDimension
            ? RangeBounds(0UL, 5UL)
            : restoreDimension == yDimension
                ? RangeBounds(0UL, 2UL)
                : RangeBounds(0UL, 1UL)));
    REQUIRE_NOTHROW(publisher->commitRegionModifications(
        RegionHandleSet{publisherRegion}));
  };
  expectSuppressed(xDimension, RangeBounds(6UL, 8UL), xDimension);
  expectSuppressed(yDimension, RangeBounds(3UL, 4UL), yDimension);
  expectSuppressed(zDimension, RangeBounds(2UL, 3UL), zDimension);
  update(0x30);
  REQUIRE(subscriberReports.attributeReflectionReports.size() == 2U);

  REQUIRE_NOTHROW(publisher->unassociateRegionsForUpdates(
      objectInstance,
      publisherPair));
  REQUIRE_NOTHROW(subscriber->unsubscribeObjectClassAttributesWithRegions(
      objectClass,
      subscriberPair));
  REQUIRE_NOTHROW(publisher->deleteRegion(publisherRegion));
  REQUIRE_NOTHROW(subscriber->deleteRegion(subscriberRegion));
  REQUIRE_NOTHROW(subscriber->resignFederationExecution(
      rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(publisher->resignFederationExecution(
      rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
  REQUIRE_NOTHROW(publisher->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(publisher->disconnect());
  REQUIRE_NOTHROW(subscriber->disconnect());
}
