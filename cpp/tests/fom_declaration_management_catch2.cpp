#include <catch2/catch_test_macros.hpp>

#include <RTI/NullFederateAmbassador.h>
#include <RTI/RangeBounds.h>
#include <RTI/RTI1516.h>

#include "hla_test_names.hpp"
#include "restaurant_fom_test_fixture.hpp"

#include <atomic>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#ifndef UMBRA_SOURCE_DIRECTORY
#error "The FOM declaration-management tests require the Umbra source directory."
#endif

namespace {

namespace fixture_hla = umbra::test::hla::wide;

std::unique_ptr<rti1516_2025::RTIambassador> makeRti() {
  rti1516_2025::RTIambassadorFactory factory;
  return factory.createRTIambassador();
}

std::filesystem::path resourcePath(std::filesystem::path const& relativePath) {
  if (relativePath ==
      std::filesystem::path("examples/RestaurantFOMmodule-2025.xml")) {
    return umbra::test::fom_fixture::restaurant2025ModuleWithNaCapabilities();
  }
  return std::filesystem::path(UMBRA_SOURCE_DIRECTORY) /
      "third_party" / "ieee1516.2-2025" / "resources" / relativePath;
}

std::filesystem::path testDataPath(std::filesystem::path const& relativePath) {
  return std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "cpp" / "tests" /
      "data" / relativePath;
}

std::wstring nextFederationName() {
  static std::atomic_uint64_t counter{0};
  return L"umbra-catch2-empty-fom-" + std::to_wstring(++counter);
}

TEST_CASE(
    "Embedded joined federates retain a validated 2025 HLA FOM",
    "[integration][development-profile][federation-management][fom]"
    "[fom-summary-rule-1][rti.service.create-federation-execution]"
    "[rti.service.join-federation-execution][rti.service.get-object-class-handle]"
    "[rti.service.get-attribute-handle][rti.service.get-object-class-name]"
    "[rti.service.get-attribute-name]") {
  rti1516_2025::NullFederateAmbassador creatorFederate;
  rti1516_2025::NullFederateAmbassador memberFederate;
  auto creator = makeRti();
  auto member = makeRti();
  auto const federationName = nextFederationName();
  auto const fomModule = resourcePath("examples/RestaurantFOMmodule-2025.xml").wstring();

  REQUIRE_NOTHROW(creator->connect(creatorFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(member->connect(memberFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(
      creator->createFederationExecution(federationName, fomModule, L"HLAinteger64Time"));
  REQUIRE_NOTHROW(member->joinFederationExecution(
      L"fom-summary-member", L"member", federationName));

  // Summary Rule 1 is intentionally evidenced through the official lookup
  // surface: a joined member can resolve the validated OMT class and its
  // declared attribute in the committed 2025 FOM, then round-trip both names.
  auto const employee = member->getObjectClassHandle(fixture_hla::fom::employee);
  auto const mimFederateClass =
      member->getObjectClassHandle(umbra::test::hla::wide::standard::manager_federate_object);
  auto const employeeName =
      member->getAttributeHandle(employee, fixture_hla::fixture::name);
  REQUIRE(employee.isValid());
  REQUIRE(mimFederateClass.isValid());
  REQUIRE(employeeName.isValid());
  REQUIRE(member->getObjectClassName(employee) == fixture_hla::fom::employee);
  REQUIRE(member->getAttributeName(employee, employeeName) == fixture_hla::fixture::name);

  REQUIRE_NOTHROW(member->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(member->disconnect());
  REQUIRE_NOTHROW(creator->disconnect());
}

TEST_CASE(
    "Embedded Create Federation Execution rejects an empty FOM module set",
    "[integration][development-profile][federation-management][fom][fom-module-management]"
    "[rti.service.create-federation-execution]"
    "[rti.service.create-federation-execution-with-mim]") {
  rti1516_2025::NullFederateAmbassador federate;
  auto creator = makeRti();
  auto const federationName = nextFederationName();
  auto const validFom = resourcePath("examples/RestaurantFOMmodule-2025.xml").wstring();
  auto const mimModule = resourcePath("mim/HLAstandardMIM-2025.xml").wstring();

  REQUIRE_NOTHROW(creator->connect(federate, rti1516_2025::HLA_EVOKED));

  // IEEE 1516.1-2025 §4.5.5 requires at least one FOM module for both
  // Create Federation Execution overloads. Validation must precede any
  // federation-registry mutation, including when an explicit MIM is supplied.
  REQUIRE_THROWS_AS(
      creator->createFederationExecution(
          federationName,
          std::vector<std::wstring>{},
          L"HLAinteger64Time"),
      rti1516_2025::InvalidFOM);
  REQUIRE_THROWS_AS(
      creator->createFederationExecutionWithMIM(
          federationName,
          std::vector<std::wstring>{},
          mimModule,
          L"HLAinteger64Time"),
      rti1516_2025::InvalidFOM);

  // A valid create proves that neither rejected request left a partial
  // federation execution behind.
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName,
      validFom,
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(creator->disconnect());
}

TEST_CASE(
    "Embedded Create Federation Execution resolves a data type supplied by a later FOM module",
    "[integration][development-profile][federation-management][fom][annex-c]"
    "[annex-c-data-type-merge][rti.service.create-federation-execution]") {
  rti1516_2025::NullFederateAmbassador federate;
  auto creator = makeRti();
  auto const federationName = nextFederationName();
  auto const consumer = testDataPath("data-type-reference-consumer-fom.xml").wstring();
  auto const provider = testDataPath("data-type-reference-provider-fom.xml").wstring();

  REQUIRE_NOTHROW(creator->connect(federate, rti1516_2025::HLA_EVOKED));

  // IEEE 1516.2-2025 Annex C.3 adds previously absent data types while
  // composing the module set. The array element type is unresolved in the
  // consumer alone but supplied by the later, separately valid provider.
  REQUIRE_THROWS_AS(
      creator->createFederationExecution(
          federationName,
          std::vector<std::wstring>{consumer},
          L"HLAinteger64Time"),
      rti1516_2025::InconsistentFOM);
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName,
      std::vector<std::wstring>{consumer, provider},
      L"HLAinteger64Time"));

  // Reusing the same name also confirms that the rejected composition did
  // not reserve a partially created federation execution.
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(creator->disconnect());
}

TEST_CASE(
    "Embedded Create Federation Execution rejects conflicting definitions of one named data type",
    "[integration][development-profile][federation-management][fom][annex-c]"
    "[annex-c-data-type-conflict][rti.service.create-federation-execution]") {
  rti1516_2025::NullFederateAmbassador federate;
  auto creator = makeRti();
  auto const federationName = nextFederationName();
  auto const consumer = testDataPath("data-type-reference-consumer-fom.xml").wstring();
  auto const provider = testDataPath("data-type-reference-provider-fom.xml").wstring();
  auto const conflictingProvider =
      testDataPath("data-type-reference-conflicting-provider-fom.xml").wstring();

  REQUIRE_NOTHROW(creator->connect(federate, rti1516_2025::HLA_EVOKED));

  // Both definitions are individually valid in a composed 2025 FOM. Their
  // shared name differs only in simple-data representation (32-bit vs 64-bit).
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName,
      std::vector<std::wstring>{consumer, provider},
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName,
      std::vector<std::wstring>{consumer, conflictingProvider},
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));

  // IEEE 1516.2-2025 Annex C.3 requires failure when a named data type has
  // different values for fields that must be merged. The failed composition
  // must not leave a partial federation behind under the requested name.
  REQUIRE_THROWS_AS(
      creator->createFederationExecution(
          federationName,
          std::vector<std::wstring>{consumer, provider, conflictingProvider},
          L"HLAinteger64Time"),
      rti1516_2025::InconsistentFOM);
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName,
      std::vector<std::wstring>{consumer, provider},
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(creator->disconnect());
}

TEST_CASE(
    "Embedded Create Federation Execution rejects overlapping extendable variant alternatives",
    "[integration][development-profile][federation-management][fom][annex-c]"
    "[annex-c-variant-alternative-overlap][rti.service.create-federation-execution]") {
  rti1516_2025::NullFederateAmbassador federate;
  auto creator = makeRti();
  auto const federationName = nextFederationName();
  auto const base = testDataPath("variant-record-overlapping-ranges-base-fom.xml").wstring();
  auto const disjointExtension =
      testDataPath("variant-record-nonoverlapping-ranges-extension-fom.xml").wstring();
  auto const overlappingExtension =
      testDataPath("variant-record-overlapping-ranges-extension-fom.xml").wstring();

  REQUIRE_NOTHROW(creator->connect(federate, rti1516_2025::HLA_EVOKED));

  // The same extendable record accepts a second named alternative when its
  // discriminant enumerator is disjoint from the base alternative's range.
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName,
      std::vector<std::wstring>{base, disjointExtension},
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));

  // In the other separately schema-valid extension, UmbraTwo and UmbraThree
  // occur in the base range and in a different named alternative. The pinned
  // Annex C.3 continuation requires this merge conflict to fail (RL-319).
  REQUIRE_THROWS_AS(
      creator->createFederationExecution(
          federationName,
          std::vector<std::wstring>{base, overlappingExtension},
          L"HLAinteger64Time"),
      rti1516_2025::InconsistentFOM);
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName,
      std::vector<std::wstring>{base, disjointExtension},
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(creator->disconnect());
}

TEST_CASE(
    "Embedded Join Federation Execution composes an additional FOM module for all members",
    "[integration][development-profile][federation-management][fom][fom-module-management]"
    "[rti.service.join-federation-execution]"
    "[rti.service.get-object-class-handle][rti.service.get-object-class-name]") {
  rti1516_2025::NullFederateAmbassador creatorFederate;
  rti1516_2025::NullFederateAmbassador ownerFederate;
  rti1516_2025::NullFederateAmbassador extensionFederate;
  auto creator = makeRti();
  auto owner = makeRti();
  auto extensionJoiner = makeRti();
  auto const federationName = nextFederationName();
  auto const baseFom = resourcePath("examples/RestaurantFOMmodule-2025.xml").wstring();
  auto const extensionFom = testDataPath("reference-data-class-provider-fom.xml").wstring();
  auto const baseClassName = std::wstring{umbra::test::hla::wide::fom::employee};
  auto const extensionClassName = std::wstring{L"HLAobjectRoot.UmbraReferenceFixtureClass"};

  REQUIRE_NOTHROW(creator->connect(creatorFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(owner->connect(ownerFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(extensionJoiner->connect(extensionFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName,
      baseFom,
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(owner->joinFederationExecution(
      L"fom-composition-owner",
      L"owner",
      federationName));

  auto const baseClass = owner->getObjectClassHandle(baseClassName);
  REQUIRE(baseClass.isValid());
  REQUIRE_THROWS_AS(
      owner->getObjectClassHandle(extensionClassName),
      rti1516_2025::NameNotFound);

  auto const extensionHandle = extensionJoiner->joinFederationExecution(
      L"fom-composition-extension",
      L"extension",
      federationName,
      std::vector<std::wstring>{extensionFom});
  REQUIRE(extensionHandle.isValid());

  // IEEE 1516.1-2025 requires the successfully supplied modules to become
  // part of the current FOM. The new class must be visible to the joining
  // federate and to an existing member, while the old handle remains stable.
  auto const extensionClass = owner->getObjectClassHandle(extensionClassName);
  REQUIRE(extensionClass.isValid());
  REQUIRE(extensionJoiner->getObjectClassHandle(extensionClassName) == extensionClass);
  REQUIRE(owner->getObjectClassHandle(baseClassName) == baseClass);
  REQUIRE(owner->getObjectClassName(extensionClass) == extensionClassName);

  REQUIRE_NOTHROW(extensionJoiner->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(owner->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(creator->disconnect());
  REQUIRE_NOTHROW(owner->disconnect());
  REQUIRE_NOTHROW(extensionJoiner->disconnect());
}

TEST_CASE(
    "Embedded object class attribute declarations retain 2025 FOM and lifecycle boundaries",
    "[integration][development-profile][federation-management][declaration-management]"
    "[publish-object-class-attributes]"
    "[unpublish-object-class-attributes]"
    "[rti.service.publish-object-class-attributes]"
    "[rti.service.unpublish-object-class]"
    "[rti.service.unpublish-object-class-attributes]"
    "[rti.service.subscribe-object-class-attributes]"
    "[rti.service.unsubscribe-object-class]"
    "[rti.service.unsubscribe-object-class-attributes]") {
  rti1516_2025::NullFederateAmbassador unjoinedFederate;
  rti1516_2025::NullFederateAmbassador publisherFederate;
  rti1516_2025::NullFederateAmbassador subscriberFederate;
  auto unjoined = makeRti();
  auto publisher = makeRti();
  auto subscriber = makeRti();
  auto const federationName = nextFederationName();
  auto const fomModule = resourcePath("examples/RestaurantFOMmodule-2025.xml").wstring();
  rti1516_2025::ObjectClassHandle invalidObjectClass;
  rti1516_2025::AttributeHandle invalidAttribute;
  rti1516_2025::AttributeHandleSet const noAttributes;

  REQUIRE_THROWS_AS(
      publisher->publishObjectClassAttributes(invalidObjectClass, noAttributes),
      rti1516_2025::NotConnected);
  REQUIRE_THROWS_AS(
      publisher->unpublishObjectClass(invalidObjectClass),
      rti1516_2025::NotConnected);

  REQUIRE_NOTHROW(unjoined->connect(unjoinedFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(publisher->connect(publisherFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(subscriber->connect(subscriberFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_THROWS_AS(
      unjoined->subscribeObjectClassAttributes(invalidObjectClass, noAttributes),
      rti1516_2025::FederateNotExecutionMember);
  REQUIRE_THROWS_AS(
      unjoined->unsubscribeObjectClass(invalidObjectClass),
      rti1516_2025::FederateNotExecutionMember);

  REQUIRE_NOTHROW(
      publisher->createFederationExecution(
          federationName, fomModule, L"HLAinteger64Time"));
  REQUIRE_NOTHROW(publisher->joinFederationExecution(L"publisher", federationName));
  REQUIRE_NOTHROW(subscriber->joinFederationExecution(L"subscriber", federationName));

  auto const employee = publisher->getObjectClassHandle(
      umbra::test::hla::wide::fom::employee);
  auto const server = publisher->getObjectClassHandle(
      umbra::test::hla::wide::fom::employee_server);
  auto const name = publisher->getAttributeHandle(
      employee, umbra::test::hla::wide::fixture::name);
  auto const inheritedName = publisher->getAttributeHandle(
      server, umbra::test::hla::wide::fixture::name);
  auto const efficiency = publisher->getAttributeHandle(
      server, umbra::test::hla::wide::fixture::efficiency);
  REQUIRE(name == inheritedName);

  rti1516_2025::AttributeHandleSet const nameOnly{name};
  rti1516_2025::AttributeHandleSet const efficiencyOnly{efficiency};
  rti1516_2025::AttributeHandleSet const invalidOnly{invalidAttribute};
  REQUIRE_THROWS_AS(
      publisher->publishObjectClassAttributes(invalidObjectClass, nameOnly),
      rti1516_2025::ObjectClassNotDefined);
  REQUIRE_THROWS_AS(
      publisher->unpublishObjectClass(invalidObjectClass),
      rti1516_2025::ObjectClassNotDefined);
  REQUIRE_THROWS_AS(
      publisher->publishObjectClassAttributes(employee, invalidOnly),
      rti1516_2025::AttributeNotDefined);
  REQUIRE_THROWS_AS(
      publisher->publishObjectClassAttributes(employee, efficiencyOnly),
      rti1516_2025::AttributeNotDefined);

  REQUIRE_NOTHROW(publisher->publishObjectClassAttributes(employee, nameOnly));
  REQUIRE_NOTHROW(publisher->publishObjectClassAttributes(server, efficiencyOnly));
  REQUIRE_NOTHROW(
      subscriber->subscribeObjectClassAttributes(server, nameOnly, false));
  REQUIRE_NOTHROW(
      subscriber->subscribeObjectClassAttributes(server, efficiencyOnly, true));
  // The whole-class form removes ordinary subscriptions at that exact class;
  // regional declarations remain an independent DDM state family.
  REQUIRE_NOTHROW(subscriber->unsubscribeObjectClass(server));
  REQUIRE_NOTHROW(
      subscriber->subscribeObjectClassAttributes(server, nameOnly, false));
  REQUIRE_NOTHROW(
      subscriber->subscribeObjectClassAttributes(server, efficiencyOnly, true));
  // Whole-class unpublication removes every currently published attribute at
  // that class, while the inherited Name publication on Employee remains
  // until its own class is unpublished.
  REQUIRE_NOTHROW(publisher->unpublishObjectClass(server));
  REQUIRE_NOTHROW(publisher->unpublishObjectClass(employee));
  REQUIRE_NOTHROW(publisher->unpublishObjectClass(server));
  REQUIRE_NOTHROW(subscriber->unsubscribeObjectClass(server));
  REQUIRE_NOTHROW(
      subscriber->unsubscribeObjectClassAttributes(server, nameOnly));
  REQUIRE_NOTHROW(
      publisher->unpublishObjectClassAttributes(employee, nameOnly));

  REQUIRE_NOTHROW(
      publisher->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(
      subscriber->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(publisher->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(unjoined->disconnect());
  REQUIRE_NOTHROW(publisher->disconnect());
  REQUIRE_NOTHROW(subscriber->disconnect());
}

TEST_CASE(
    "Embedded Create Federation Execution merges disjoint interaction parameters and rejects a conflicting data type",
    "[integration][development-profile][federation-management][fom][annex-c]"
    "[annex-c-interaction-parameter-public][rti.service.create-federation-execution]"
    "[rti.service.get-interaction-class-handle][rti.service.get-parameter-handle]") {
  rti1516_2025::NullFederateAmbassador creatorFederate;
  rti1516_2025::NullFederateAmbassador memberFederate;
  auto creator = makeRti();
  auto member = makeRti();
  auto const federationName = nextFederationName();
  auto const packageFom = [](char const* filename) {
    return (std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "packages" /
            "hla-rti-cpp-tck" / "fom" / filename).wstring();
  };
  auto const base = packageFom("interaction-parameter-merge-base-tck.xml");
  auto const disjoint = packageFom("interaction-parameter-merge-disjoint-tck.xml");
  auto const conflict = packageFom("interaction-parameter-merge-conflict-tck.xml");

  REQUIRE_NOTHROW(creator->connect(creatorFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(member->connect(memberFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName, std::vector<std::wstring>{base, disjoint},
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(member->joinFederationExecution(
      L"parameter-merge-member", L"member", federationName));
  auto const interaction = member->getInteractionClassHandle(
      umbra::test::hla::wide::fom::tck_parameter_merge_interaction);
  REQUIRE(interaction.isValid());
  REQUIRE(member->getParameterHandle(interaction, umbra::test::hla::wide::fixture::first_value).isValid());
  REQUIRE(member->getParameterHandle(interaction, umbra::test::hla::wide::fixture::second_value).isValid());
  REQUIRE_NOTHROW(member->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));

  REQUIRE_THROWS_AS(
      creator->createFederationExecution(
          federationName, std::vector<std::wstring>{base, conflict},
          L"HLAinteger64Time"),
      rti1516_2025::InconsistentFOM);
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName, std::vector<std::wstring>{base, disjoint},
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(member->disconnect());
  REQUIRE_NOTHROW(creator->disconnect());
}

TEST_CASE(
    "Embedded Create Federation Execution merges disjoint object attributes and rejects conflicting semantics",
    "[integration][development-profile][federation-management][fom][annex-c]"
    "[annex-c-object-attribute-public][rti.service.create-federation-execution]"
    "[rti.service.get-object-class-handle][rti.service.get-attribute-handle]") {
  rti1516_2025::NullFederateAmbassador creatorFederate;
  rti1516_2025::NullFederateAmbassador memberFederate;
  auto creator = makeRti();
  auto member = makeRti();
  auto const federationName = nextFederationName();
  auto const packageFom = [](char const* filename) {
    return (std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "packages" /
            "hla-rti-cpp-tck" / "fom" / filename).wstring();
  };
  auto const base = packageFom("object-attribute-merge-base-tck.xml");
  auto const disjoint = packageFom("object-attribute-merge-disjoint-tck.xml");
  auto const conflict = packageFom("object-attribute-merge-conflict-tck.xml");

  REQUIRE_NOTHROW(creator->connect(creatorFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(member->connect(memberFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName, std::vector<std::wstring>{base, disjoint},
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(member->joinFederationExecution(
      L"attribute-merge-member", L"member", federationName));
  auto const objectClass = member->getObjectClassHandle(
      umbra::test::hla::wide::fom::tck_attribute_merge_object);
  REQUIRE(objectClass.isValid());
  auto const first = member->getAttributeHandle(objectClass, umbra::test::hla::wide::fixture::first_value);
  auto const second = member->getAttributeHandle(objectClass, umbra::test::hla::wide::fixture::second_value);
  REQUIRE(first.isValid());
  REQUIRE(second.isValid());
  REQUIRE(first != second);
  REQUIRE_NOTHROW(member->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));

  REQUIRE_THROWS_AS(
      creator->createFederationExecution(
          federationName, std::vector<std::wstring>{base, conflict},
          L"HLAinteger64Time"),
      rti1516_2025::InconsistentFOM);
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName, std::vector<std::wstring>{base, disjoint},
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(member->disconnect());
  REQUIRE_NOTHROW(creator->disconnect());
}

TEST_CASE(
    "Embedded Create Federation Execution rejects conflicting object class semantics and allows a valid retry",
    "[integration][development-profile][federation-management][fom]"
    "[object-class-semantics-conflict-public][rti.service.create-federation-execution]"
    "[rti.service.get-object-class-handle]") {
  rti1516_2025::NullFederateAmbassador creatorFederate;
  rti1516_2025::NullFederateAmbassador memberFederate;
  auto creator = makeRti();
  auto member = makeRti();
  auto const federationName = nextFederationName();
  auto const packageFom = [](char const* filename) {
    return (std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "packages" /
            "hla-rti-cpp-tck" / "fom" / filename).wstring();
  };
  auto const base = packageFom("object-attribute-merge-base-tck.xml");
  auto const disjoint = packageFom("object-attribute-merge-disjoint-tck.xml");
  auto const conflict = packageFom("object-class-semantics-conflict-tck.xml");

  REQUIRE_NOTHROW(creator->connect(creatorFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(member->connect(memberFederate, rti1516_2025::HLA_EVOKED));
  REQUIRE_THROWS_AS(
      creator->createFederationExecution(
          federationName, std::vector<std::wstring>{base, conflict},
          L"HLAinteger64Time"),
      rti1516_2025::InconsistentFOM);
  REQUIRE_NOTHROW(creator->createFederationExecution(
      federationName, std::vector<std::wstring>{base, disjoint},
      L"HLAinteger64Time"));
  REQUIRE_NOTHROW(member->joinFederationExecution(
      L"class-semantics-member", L"member", federationName));
  REQUIRE(member->getObjectClassHandle(
      umbra::test::hla::wide::fom::tck_attribute_merge_object).isValid());
  REQUIRE_NOTHROW(member->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(member->disconnect());
  REQUIRE_NOTHROW(creator->disconnect());
}

TEST_CASE(
    "Embedded Create Federation Execution rejects same-named object attributes with different transportation or order",
    "[integration][development-profile][federation-management][fom]"
    "[fom-module-attribute-transport-order-conflict]"
    "[rti.service.create-federation-execution]") {
  rti1516_2025::NullFederateAmbassador creatorFederate;
  auto creator = makeRti();
  auto const packageFom = [](char const* filename) {
    return (std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "packages" /
            "hla-rti-cpp-tck" / "fom" / filename).wstring();
  };
  auto const base = packageFom("object-attribute-merge-base-tck.xml");
  auto const transportConflict =
      packageFom("object-attribute-transportation-conflict-tck.xml");
  auto const orderConflict = packageFom("object-attribute-order-conflict-tck.xml");

  REQUIRE_NOTHROW(creator->connect(creatorFederate, rti1516_2025::HLA_EVOKED));
  auto const rejectAndRetry = [&](std::wstring const& conflict) {
    auto const federationName = nextFederationName();
    REQUIRE_THROWS_AS(
        creator->createFederationExecution(
            federationName, std::vector<std::wstring>{base, conflict},
            L"HLAinteger64Time"),
        rti1516_2025::InconsistentFOM);
    REQUIRE_NOTHROW(creator->createFederationExecution(
        federationName, std::vector<std::wstring>{base}, L"HLAinteger64Time"));
    REQUIRE_NOTHROW(creator->destroyFederationExecution(federationName));
  };

  rejectAndRetry(transportConflict);
  rejectAndRetry(orderConflict);
  REQUIRE_NOTHROW(creator->disconnect());
}

TEST_CASE(
    "Embedded attribute declaration services reject attributes unavailable on the selected object class",
    "[integration][development-profile][2025][federation-management]"
    "[declaration-management][available-attribute-declaration]"
    "[rti.service.publish-object-class-attributes]"
    "[rti.service.unpublish-object-class-attributes]"
    "[rti.service.subscribe-object-class-attributes]"
    "[rti.service.unsubscribe-object-class-attributes]") {
  rti1516_2025::NullFederateAmbassador federate;
  auto rti = makeRti();
  auto const federationName = nextFederationName();
  auto const fomModule = resourcePath("examples/RestaurantFOMmodule-2025.xml").wstring();

  REQUIRE_NOTHROW(rti->connect(federate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(rti->createFederationExecution(
      federationName, fomModule, L"HLAinteger64Time"));
  REQUIRE_NOTHROW(rti->joinFederationExecution(L"available-attribute-member", federationName));

  auto const baseClass = rti->getObjectClassHandle(fixture_hla::fom::employee);
  auto const derivedClass = rti->getObjectClassHandle(fixture_hla::fom::employee_server);
  auto const baseAttribute =
      rti->getAttributeHandle(baseClass, fixture_hla::fixture::name);
  auto const derivedOnlyAttribute =
      rti->getAttributeHandle(derivedClass, fixture_hla::fixture::efficiency);
  rti1516_2025::AttributeHandleSet const baseAttributes{baseAttribute};
  rti1516_2025::AttributeHandleSet const derivedOnlyAttributes{derivedOnlyAttribute};

  REQUIRE(baseClass.isValid());
  REQUIRE(derivedClass.isValid());
  REQUIRE(baseAttribute.isValid());
  REQUIRE(derivedOnlyAttribute.isValid());

  // IEEE 1516.1-2025 §5.1.2(a) and the nonregional portion of §9.1.5:
  // these four services may use an attribute only when it is available on
  // the selected object class. This case does not call either With Regions
  // subscription variant also listed in §9.1.5. AttributeNotDefined is
  // checked as binding behavior, not as an exception prescribed by the rule.
  REQUIRE_NOTHROW(rti->publishObjectClassAttributes(baseClass, baseAttributes));
  REQUIRE_THROWS_AS(
      rti->publishObjectClassAttributes(baseClass, derivedOnlyAttributes),
      rti1516_2025::AttributeNotDefined);
  REQUIRE_THROWS_AS(
      rti->unpublishObjectClassAttributes(baseClass, derivedOnlyAttributes),
      rti1516_2025::AttributeNotDefined);
  REQUIRE_NOTHROW(rti->publishObjectClassAttributes(derivedClass, baseAttributes));
  REQUIRE_NOTHROW(rti->publishObjectClassAttributes(derivedClass, derivedOnlyAttributes));
  REQUIRE_NOTHROW(rti->unpublishObjectClassAttributes(derivedClass, derivedOnlyAttributes));
  REQUIRE_NOTHROW(rti->unpublishObjectClassAttributes(derivedClass, baseAttributes));
  REQUIRE_NOTHROW(rti->unpublishObjectClassAttributes(baseClass, baseAttributes));

  REQUIRE_NOTHROW(rti->subscribeObjectClassAttributes(baseClass, baseAttributes));
  REQUIRE_THROWS_AS(
      rti->subscribeObjectClassAttributes(baseClass, derivedOnlyAttributes),
      rti1516_2025::AttributeNotDefined);
  REQUIRE_THROWS_AS(
      rti->unsubscribeObjectClassAttributes(baseClass, derivedOnlyAttributes),
      rti1516_2025::AttributeNotDefined);
  REQUIRE_NOTHROW(rti->subscribeObjectClassAttributes(derivedClass, baseAttributes));
  REQUIRE_NOTHROW(rti->subscribeObjectClassAttributes(derivedClass, derivedOnlyAttributes));
  REQUIRE_NOTHROW(rti->unsubscribeObjectClassAttributes(derivedClass, derivedOnlyAttributes));
  REQUIRE_NOTHROW(rti->unsubscribeObjectClassAttributes(derivedClass, baseAttributes));
  REQUIRE_NOTHROW(rti->unsubscribeObjectClassAttributes(baseClass, baseAttributes));

  REQUIRE_NOTHROW(rti->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(rti->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(rti->disconnect());
}

TEST_CASE(
    "Embedded DDM With Regions attribute declaration services reject unavailable attributes",
    "[integration][development-profile][2025][declaration-management]"
    "[ddm][available-attribute-declaration][ddm-with-regions-available-attribute]"
    "[rti.service.subscribe-object-class-attributes-with-regions]"
    "[rti.service.unsubscribe-object-class-attributes-with-regions]") {
  rti1516_2025::NullFederateAmbassador federate;
  auto rti = makeRti();
  auto const federationName = nextFederationName();
  auto const fomModule = testDataPath("ddm-available-attribute-fom.xml").wstring();

  REQUIRE_NOTHROW(rti->connect(federate, rti1516_2025::HLA_EVOKED));
  REQUIRE_NOTHROW(rti->createFederationExecution(
      federationName, fomModule, L"HLAinteger64Time"));
  REQUIRE_NOTHROW(rti->joinFederationExecution(
      L"ddm-available-attribute-member", federationName));

  auto const baseClass = rti->getObjectClassHandle(fixture_hla::fom::available_attribute_base);
  auto const derivedClass = rti->getObjectClassHandle(
      fixture_hla::fom::available_attribute_derived);
  auto const baseAttribute = rti->getAttributeHandle(baseClass, fixture_hla::fixture::base_value);
  auto const derivedOnlyAttribute = rti->getAttributeHandle(derivedClass, fixture_hla::fixture::derived_only_value);
  auto const dimension = rti->getDimensionHandle(fixture_hla::fom::available_attribute_dimension);
  REQUIRE(baseClass.isValid());
  REQUIRE(derivedClass.isValid());
  REQUIRE(baseAttribute.isValid());
  REQUIRE(derivedOnlyAttribute.isValid());
  REQUIRE(dimension.isValid());

  auto const region = rti->createRegion(rti1516_2025::DimensionHandleSet{dimension});
  REQUIRE(region.isValid());
  rti->setRangeBounds(region, dimension, rti1516_2025::RangeBounds(0UL, 10UL));
  rti->commitRegionModifications(rti1516_2025::RegionHandleSet{region});

  rti1516_2025::AttributeHandleSetRegionHandleSetPairVector const baseValueRegion{{
      rti1516_2025::AttributeHandleSet{baseAttribute},
      rti1516_2025::RegionHandleSet{region},
  }};
  rti1516_2025::AttributeHandleSetRegionHandleSetPairVector const derivedOnlyRegion{{
      rti1516_2025::AttributeHandleSet{derivedOnlyAttribute},
      rti1516_2025::RegionHandleSet{region},
  }};

  REQUIRE_THROWS_AS(
      rti->subscribeObjectClassAttributesWithRegions(baseClass, derivedOnlyRegion),
      rti1516_2025::AttributeNotDefined);
  REQUIRE_THROWS_AS(
      rti->unsubscribeObjectClassAttributesWithRegions(baseClass, derivedOnlyRegion),
      rti1516_2025::AttributeNotDefined);
  REQUIRE_NOTHROW(rti->subscribeObjectClassAttributesWithRegions(baseClass, baseValueRegion));
  REQUIRE_NOTHROW(rti->unsubscribeObjectClassAttributesWithRegions(baseClass, baseValueRegion));
  REQUIRE_NOTHROW(
      rti->subscribeObjectClassAttributesWithRegions(derivedClass, derivedOnlyRegion));
  REQUIRE_NOTHROW(
      rti->unsubscribeObjectClassAttributesWithRegions(derivedClass, derivedOnlyRegion));

  REQUIRE_NOTHROW(rti->deleteRegion(region));
  REQUIRE_NOTHROW(rti->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(rti->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(rti->disconnect());
}

}  // namespace
