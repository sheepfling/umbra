#include "ieee1516_2025_federation_registry_test_support.hpp"

TEST_CASE(
    "Filesystem state image restores object-class attribute declarations in a fresh registry",
    "[unit][kernel][federation-registry][save-restore][durable-save][filesystem][restore]"
    "[process-restart][object-class-declaration-state]") {
  auto const directory = temporarySaveCommitDirectory();
  std::error_code ignored;
  std::filesystem::remove_all(directory, ignored);
  auto store = std::make_shared<umbra::detail::FilesystemFederationSaveCommitStore>(
      directory);

  EmbeddedFederationRegistry source({}, store);
  REQUIRE(source.create(L"exercise", composedRestaurantDefinition()).status ==
      FederationRegistryStatus::applied);
  auto sourceJoined = source.join(
      L"exercise", L"trainer", L"alice", noOpCallbackRoute());
  REQUIRE(sourceJoined.status == FederationRegistryStatus::applied);
  REQUIRE(sourceJoined.membership);
  auto const federateId = sourceJoined.membership->id;
  auto const server = source.objectClassHandleFor(
      L"exercise", "HLAobjectRoot.Employee.Server");
  auto const efficiency = source.attributeHandleFor(
      L"exercise", "HLAobjectRoot.Employee.Server", "Efficiency");
  REQUIRE(server.has_value());
  REQUIRE(efficiency.has_value());

  REQUIRE(source.setObjectClassAttributePublication(
      L"exercise", federateId, *server, {*efficiency}, true) ==
      umbra::detail::ObjectClassAttributeDeclarationStatus::applied);
  REQUIRE(source.setObjectClassAttributeSubscription(
      L"exercise", federateId, *server, {*efficiency}, true, "High") ==
      umbra::detail::ObjectClassAttributeDeclarationStatus::applied);
  REQUIRE(source.changeDefaultAttributeTransportationType(
      L"exercise", federateId, *server, {*efficiency}, "HLAreliable") ==
      umbra::detail::AttributeTransportationTypeDefaultStatus::applied);
  REQUIRE(source.changeDefaultAttributeOrderType(
      L"exercise", federateId, *server, {*efficiency}, rti1516_2025::TIMESTAMP) ==
      umbra::detail::AttributeOrderTypeDefaultStatus::applied);

  auto sourceDeclaration = source.objectClassAttributeDeclarationFor(
      L"exercise", federateId, *server);
  REQUIRE(sourceDeclaration.has_value());
  REQUIRE(sourceDeclaration->explicitlyPublishedAttributes ==
      std::set<std::uint64_t>{*efficiency});
  REQUIRE(sourceDeclaration->subscribedAttributes.at(*efficiency));
  REQUIRE(sourceDeclaration->subscribedUpdateRateDesignators.at(*efficiency) ==
      "High");
  auto const savedGeneration = sourceDeclaration->subscriptionGeneration;
  REQUIRE(savedGeneration != 0U);

  REQUIRE(source.requestFederationSave(
      L"exercise", federateId, L"process-restart-object-class-checkpoint").status ==
      umbra::detail::FederationSaveControlStatus::applied);
  REQUIRE(source.federateSaveBegun(L"exercise", federateId).status ==
      umbra::detail::FederationSaveControlStatus::applied);
  REQUIRE(source.federateSaveComplete(L"exercise", federateId)
      .saveCompletedSuccessfully);

  EmbeddedFederationRegistry restarted({}, store);
  REQUIRE(restarted.create(L"exercise", composedRestaurantDefinition()).status ==
      FederationRegistryStatus::applied);
  auto restartedJoined = restarted.join(
      L"exercise", L"trainer", L"alice", noOpCallbackRoute());
  REQUIRE(restartedJoined.status == FederationRegistryStatus::applied);
  REQUIRE(restartedJoined.membership);
  REQUIRE(restartedJoined.membership->id == federateId);
  REQUIRE(restarted.requestFederationRestore(
      L"exercise", federateId, L"process-restart-object-class-checkpoint").status ==
      umbra::detail::FederationRestoreControlStatus::applied);
  REQUIRE(restarted.federateRestoreComplete(L"exercise", federateId).status ==
      umbra::detail::FederationRestoreControlStatus::applied);

  auto const restartedServer = restarted.objectClassHandleFor(
      L"exercise", "HLAobjectRoot.Employee.Server");
  auto const restartedEfficiency = restarted.attributeHandleFor(
      L"exercise", "HLAobjectRoot.Employee.Server", "Efficiency");
  REQUIRE(restartedServer.has_value());
  REQUIRE(restartedEfficiency.has_value());
  auto restoredDeclaration = restarted.objectClassAttributeDeclarationFor(
      L"exercise", federateId, *restartedServer);
  REQUIRE(restoredDeclaration.has_value());
  REQUIRE(restoredDeclaration->explicitlyPublishedAttributes ==
      std::set<std::uint64_t>{*restartedEfficiency});
  REQUIRE(restoredDeclaration->subscribedAttributes.at(*restartedEfficiency));
  REQUIRE(restoredDeclaration->subscribedUpdateRateDesignators.at(*restartedEfficiency) ==
      "High");
  REQUIRE(restoredDeclaration->subscriptionGeneration == savedGeneration);

  REQUIRE(restarted.requestFederationSave(
      L"exercise", federateId, L"process-restart-object-class-after-restore").status ==
      umbra::detail::FederationSaveControlStatus::applied);
  REQUIRE(restarted.federateSaveBegun(L"exercise", federateId).status ==
      umbra::detail::FederationSaveControlStatus::applied);
  REQUIRE(restarted.federateSaveComplete(L"exercise", federateId)
      .saveCompletedSuccessfully);
  auto committed = store->load(
      L"exercise", L"process-restart-object-class-after-restore");
  REQUIRE(committed.has_value());
  auto image = umbra::detail::FederationStateImageCodec::decode(
      committed->stateImage);
  REQUIRE(image.objectClassAttributeDeclarations.size() == 1U);
  REQUIRE(image.objectClassAttributeDeclarations.front().federateId == federateId);
  REQUIRE(image.objectClassAttributeDeclarations.front().subscriptionGeneration ==
      savedGeneration);
  REQUIRE(image.objectClassAttributeDeclarations.front().classes.size() == 1U);
  auto const& restoredClass =
      image.objectClassAttributeDeclarations.front().classes.front();
  REQUIRE(restoredClass.objectClassHandle == *restartedServer);
  REQUIRE(restoredClass.explicitlyPublishedAttributeHandles ==
      std::vector<std::uint64_t>{*restartedEfficiency});
  REQUIRE(restoredClass.subscribedAttributes.size() == 1U);
  REQUIRE(restoredClass.subscribedAttributes.front().attributeHandle == *restartedEfficiency);
  REQUIRE(restoredClass.subscribedAttributes.front().active);
  REQUIRE(restoredClass.subscribedUpdateRateDesignators.size() == 1U);
  REQUIRE(restoredClass.subscribedUpdateRateDesignators.front().attributeHandle == *restartedEfficiency);
  REQUIRE(restoredClass.subscribedUpdateRateDesignators.front().value == "High");
  REQUIRE(restoredClass.defaultTransportationTypes.size() == 1U);
  REQUIRE(restoredClass.defaultTransportationTypes.front().attributeHandle == *restartedEfficiency);
  REQUIRE(restoredClass.defaultTransportationTypes.front().value == "HLAreliable");
  REQUIRE(restoredClass.defaultOrderTypes.size() == 1U);
  REQUIRE(restoredClass.defaultOrderTypes.front().attributeHandle == *restartedEfficiency);
  REQUIRE(restoredClass.defaultOrderTypes.front().orderType == 2U);

  std::filesystem::remove_all(directory, ignored);
}

TEST_CASE(
    "Registry only accepts MOM subscription declarations from joined federate identities",
    "[unit][internal-only][no-normative-mapping][2025][federation-registry]"
    "[mom-subscriptions]") {
  umbra::detail::EmbeddedFederationRegistry registry;
  REQUIRE(registry.create(L"mom-subscription-scope", composedRestaurantDefinition()).status ==
      FederationRegistryStatus::applied);

  auto joined = registry.join(
      L"mom-subscription-scope", L"observer", L"joined-observer", noOpCallbackRoute());
  REQUIRE(joined.status == FederationRegistryStatus::applied);
  REQUIRE(joined.membership);
  auto const federateId = joined.membership->id;

  auto const momClass = registry.objectClassHandleFor(
      L"mom-subscription-scope", "HLAobjectRoot.HLAmanager.HLAfederate");
  auto const federateHandleAttribute = registry.attributeHandleFor(
      L"mom-subscription-scope",
      "HLAobjectRoot.HLAmanager.HLAfederate",
      "HLAfederateHandle");
  REQUIRE(momClass.has_value());
  REQUIRE(federateHandleAttribute.has_value());

  auto memberDeclaration = registry.objectClassAttributeDeclarationFor(
      L"mom-subscription-scope", federateId, *momClass);
  REQUIRE(memberDeclaration.has_value());
  REQUIRE(memberDeclaration->subscribedAttributes.empty());

  // There is no RTI federate identity in the membership ledger. Exercise the
  // registry boundary with an unjoined identity so internal RTI work cannot
  // accidentally create a MOM subscription declaration under a nonmember.
  auto const unjoinedIdentity = federateId + 1U;
  REQUIRE(registry.setObjectClassAttributeSubscription(
      L"mom-subscription-scope",
      unjoinedIdentity,
      *momClass,
      {*federateHandleAttribute},
      true,
      "HLAdefault") ==
      umbra::detail::ObjectClassAttributeDeclarationStatus::federate_not_member);
  REQUIRE_FALSE(registry.objectClassAttributeDeclarationFor(
      L"mom-subscription-scope", unjoinedIdentity, *momClass));

  auto memberDeclarationAfterRejectedAttempt = registry.objectClassAttributeDeclarationFor(
      L"mom-subscription-scope", federateId, *momClass);
  REQUIRE(memberDeclarationAfterRejectedAttempt.has_value());
  REQUIRE(memberDeclarationAfterRejectedAttempt->subscribedAttributes.empty());
}
