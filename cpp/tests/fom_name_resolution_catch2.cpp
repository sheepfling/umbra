#include <catch2/catch_test_macros.hpp>

#include "hla_test_names.hpp"

#include <RTI/NullFederateAmbassador.h>
#include <RTI/RTI1516.h>

#include <atomic>
#include <filesystem>
#include <memory>
#include <string>

#ifndef UMBRA_SOURCE_DIRECTORY
#error "The FOM name-resolution test requires the Umbra source directory."
#endif

namespace {

using rti1516_2025::HLA_EVOKED;
using rti1516_2025::NO_ACTION;
using rti1516_2025::NullFederateAmbassador;
using rti1516_2025::RTIambassador;
using rti1516_2025::RTIambassadorFactory;

namespace fixture_hla = umbra::test::hla::wide;

std::unique_ptr<RTIambassador> makeRti() {
  RTIambassadorFactory factory;
  return factory.createRTIambassador();
}

std::wstring nextFederationName() {
  static std::atomic_uint64_t counter{0};
  return L"umbra-fom-name-resolution-" + std::to_wstring(++counter);
}

std::filesystem::path rootlessFomPath() {
  return std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "packages" /
      "hla-rti-cpp-tck" / "fom" / "fom-root-classes-omitted-tck.xml";
}

}  // namespace

TEST_CASE(
    "2025 FOM class names are complete, case-sensitive, and allow omitted root declarations",
    "[integration][fom][development-profile][fom-name-resolution]"
    "[rti.service.get-object-class-handle]"
    "[rti.service.get-interaction-class-handle]"
    "[rti.service.get-attribute-handle][rti.service.get-parameter-handle]"
    "[2025]") {
  NullFederateAmbassador federate;
  auto rti = makeRti();
  auto const federation = nextFederationName();
  auto const fom = rootlessFomPath().wstring();

  REQUIRE_NOTHROW(rti->connect(federate, HLA_EVOKED));
  REQUIRE_NOTHROW(rti->createFederationExecution(
      federation, fom, L"HLAinteger64Time"));
  REQUIRE_NOTHROW(rti->joinFederationExecution(
      L"fom-name-resolution-member", L"test", federation));

  auto const objectRoot = rti->getObjectClassHandle(fixture_hla::standard::object_root);
  auto const objectClass =
      rti->getObjectClassHandle(fixture_hla::fom::tck_object);
  REQUIRE(rti->getObjectClassName(objectRoot) == fixture_hla::standard::object_root);
  REQUIRE(rti->getObjectClassName(objectClass) == fixture_hla::fom::tck_object);
  REQUIRE_THROWS_AS(
      rti->getObjectClassHandle(fixture_hla::fixture::tck_object_unqualified),
      rti1516_2025::NameNotFound);
  REQUIRE_THROWS_AS(
      rti->getObjectClassHandle(fixture_hla::fom::tck_object_wrong_case),
      rti1516_2025::NameNotFound);
  auto const attribute =
      rti->getAttributeHandle(objectClass, fixture_hla::fixture::value);
  REQUIRE(rti->getAttributeName(objectClass, attribute) == fixture_hla::fixture::value);
  REQUIRE_THROWS_AS(
      rti->getAttributeHandle(objectClass, fixture_hla::fixture::value_lower_case),
      rti1516_2025::NameNotFound);

  auto const interactionRoot =
      rti->getInteractionClassHandle(fixture_hla::standard::interaction_root);
  auto const interactionClass =
      rti->getInteractionClassHandle(fixture_hla::fom::tck_nrg_interaction);
  REQUIRE(rti->getInteractionClassName(interactionRoot) ==
          fixture_hla::standard::interaction_root);
  REQUIRE(rti->getInteractionClassName(interactionClass) ==
          fixture_hla::fom::tck_nrg_interaction);
  REQUIRE_THROWS_AS(
      rti->getInteractionClassHandle(
          fixture_hla::fixture::tck_interaction_unqualified),
      rti1516_2025::NameNotFound);
  REQUIRE_THROWS_AS(
      rti->getInteractionClassHandle(
          fixture_hla::fom::tck_interaction_wrong_case),
      rti1516_2025::NameNotFound);
  auto const parameter =
      rti->getParameterHandle(interactionClass, fixture_hla::fixture::payload);
  REQUIRE(rti->getParameterName(interactionClass, parameter) ==
          fixture_hla::fixture::payload);
  REQUIRE_THROWS_AS(
      rti->getParameterHandle(
          interactionClass, fixture_hla::fixture::payload_lower_case),
      rti1516_2025::NameNotFound);

  REQUIRE_NOTHROW(rti->resignFederationExecution(NO_ACTION));
  REQUIRE_NOTHROW(rti->destroyFederationExecution(federation));
  REQUIRE_NOTHROW(rti->disconnect());
}
