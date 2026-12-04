#include "ieee1516_2025_federation_registry_test_support.hpp"

TEST_CASE(
    "Filesystem state image restores a pending Confirm Divestiture notification in a fresh registry",
    "[unit][kernel][federation-registry][save-restore][durable-save][filesystem][restore]"
    "[process-restart][process-restart-confirm-divestiture][ownership-ledger-state]"
    "[confirm-divestiture][negotiated-attribute-ownership-divestiture]"
    "[attribute-ownership-acquisition]") {
  auto const directory = temporarySaveCommitDirectory();
  std::error_code ignored;
  std::filesystem::remove_all(directory, ignored);
  auto store = std::make_shared<umbra::detail::FilesystemFederationSaveCommitStore>(
      directory);

  EmbeddedFederationRegistry source({}, store);
  REQUIRE(source.create(L"exercise", composedRestaurantDefinition()).status ==
      FederationRegistryStatus::applied);
  auto owner = source.join(
      L"exercise", L"publisher", L"owner", noOpCallbackRoute());
  auto requester = source.join(
      L"exercise", L"subscriber", L"requester", noOpCallbackRoute());
  REQUIRE(owner.status == FederationRegistryStatus::applied);
  REQUIRE(requester.status == FederationRegistryStatus::applied);
  REQUIRE(owner.membership);
  REQUIRE(requester.membership);

  auto const server = source.objectClassHandleFor(
      L"exercise", "HLAobjectRoot.Employee.Server");
  auto const efficiency = source.attributeHandleFor(
      L"exercise", "HLAobjectRoot.Employee.Server", "Efficiency");
  REQUIRE(server.has_value());
  REQUIRE(efficiency.has_value());
  std::set<std::uint64_t> const efficiencyOnly{*efficiency};
  REQUIRE(source.setObjectClassAttributePublication(
      L"exercise", owner.membership->id, *server, efficiencyOnly, true) ==
      umbra::detail::ObjectClassAttributeDeclarationStatus::applied);
  REQUIRE(source.setObjectClassAttributeSubscription(
      L"exercise", requester.membership->id, *server, efficiencyOnly, true) ==
      umbra::detail::ObjectClassAttributeDeclarationStatus::applied);

  auto registered = source.registerObjectInstance(
      L"exercise", owner.membership->id, *server);
  REQUIRE(registered.status ==
      umbra::detail::ObjectInstanceRegistrationStatus::applied);
  REQUIRE(registered.objectInstanceHandle != 0U);
  auto discoveries = source.planObjectInstanceDiscoveriesForInstance(
      L"exercise", registered.objectInstanceHandle);
  REQUIRE(discoveries.size() == 1U);
  REQUIRE(discoveries.front().receivingFederateId == requester.membership->id);
  REQUIRE(source.beginObjectInstanceDiscovery(
      L"exercise", requester.membership->id,
      registered.objectInstanceHandle)
      .has_value());
  // The requester must publish after discovery so it remains an eligible
  // acquisition target through the negotiated confirmation boundary.
  REQUIRE(source.setObjectClassAttributePublication(
      L"exercise", requester.membership->id, *server, efficiencyOnly, true) ==
      umbra::detail::ObjectClassAttributeDeclarationStatus::applied);

  std::string const valueBytes{"\x7f\x01", 2U};
  std::vector<std::pair<std::uint64_t, rti1516_2025::VariableLengthData>> values{{
      *efficiency,
      rti1516_2025::VariableLengthData(valueBytes.data(), valueBytes.size()),
  }};
  REQUIRE(source.recordSuccessfulUpdateAttributeValues(
      L"exercise", owner.membership->id, registered.objectInstanceHandle,
      *server, {"HLAreliable"}, &values) == FederationRegistryStatus::applied);

  std::vector<unsigned char> const acquisitionTag{
      'r', 'e', 'g', '-', 'c', 'o', 'n', 'f', 'i', 'r', 'm'};
  auto acquisition = source.planAttributeOwnershipAcquisition(
      L"exercise", requester.membership->id,
      registered.objectInstanceHandle, efficiencyOnly, acquisitionTag);
  REQUIRE(acquisition.status ==
      umbra::detail::AttributeOwnershipAcquisitionStatus::applied);
  REQUIRE(acquisition.workItems.size() == 1U);
  REQUIRE(acquisition.workItems.front().kind ==
      umbra::detail::AttributeOwnershipAcquisitionWorkKind::request_release);
  auto const acquisitionRequestId = acquisition.workItems.front().requestId;

  std::vector<unsigned char> const divestitureTag{
      'd', 'i', 'v', '-', 'c', 'o', 'n', 'f', 'i', 'r', 'm'};
  auto divestiture = source.planNegotiatedAttributeOwnershipDivestiture(
      L"exercise", owner.membership->id, registered.objectInstanceHandle,
      efficiencyOnly, divestitureTag);
  REQUIRE(divestiture.status ==
      umbra::detail::NegotiatedAttributeOwnershipDivestitureStatus::applied);
  REQUIRE(divestiture.workItems.size() == 1U);
  auto const& sourceConfirmation = divestiture.workItems.front();
  REQUIRE(sourceConfirmation.requestId == acquisitionRequestId);
  REQUIRE_FALSE(sourceConfirmation.candidateIsIfAvailable);
  auto released = source.beginRequestDivestitureConfirmation(
      L"exercise", owner.membership->id, requester.membership->id,
      registered.objectInstanceHandle, sourceConfirmation.requestId, false,
      efficiencyOnly);
  REQUIRE(released.has_value());
  REQUIRE(released->releasedAttributeHandles == efficiencyOnly);

  std::vector<unsigned char> const confirmTag{
      'c', 'o', 'n', 'f', '-', 'd', 'i', 'v'};
  auto confirmed = source.planConfirmDivestiture(
      L"exercise", owner.membership->id, registered.objectInstanceHandle,
      efficiencyOnly, confirmTag);
  REQUIRE(confirmed.status ==
      umbra::detail::ConfirmDivestitureStatus::applied);
  REQUIRE(confirmed.notifications.size() == 1U);
  auto const& sourceNotification = confirmed.notifications.front();
  REQUIRE(sourceNotification.notificationId != 0U);
  REQUIRE(sourceNotification.receivingFederateId == requester.membership->id);
  REQUIRE(sourceNotification.objectInstanceHandle ==
      registered.objectInstanceHandle);
  REQUIRE(sourceNotification.attributeHandles == efficiencyOnly);
  REQUIRE(sourceNotification.userSuppliedTag == confirmTag);

  std::wstring const saveLabel = L"ownership-confirm-divestiture-process-restart";
  REQUIRE(source.requestFederationSave(
      L"exercise", owner.membership->id, saveLabel).status ==
      umbra::detail::FederationSaveControlStatus::applied);
  REQUIRE(source.federateSaveBegun(
      L"exercise", owner.membership->id).status ==
      umbra::detail::FederationSaveControlStatus::applied);
  REQUIRE(source.federateSaveBegun(
      L"exercise", requester.membership->id).status ==
      umbra::detail::FederationSaveControlStatus::applied);
  REQUIRE_FALSE(source.federateSaveComplete(
      L"exercise", owner.membership->id).saveCompletedSuccessfully);
  REQUIRE(source.federateSaveComplete(
      L"exercise", requester.membership->id).saveCompletedSuccessfully);

  auto committed = store->load(L"exercise", saveLabel);
  REQUIRE(committed.has_value());
  auto image = umbra::detail::FederationStateImageCodec::decode(
      committed->stateImage);
  REQUIRE(image.objects.size() == 1U);
  auto const& savedObject = image.objects.front();
  REQUIRE(savedObject.handle == registered.objectInstanceHandle);
  REQUIRE(savedObject.attributeValuesPresent);
  REQUIRE(savedObject.attributeValues.size() == 1U);
  REQUIRE(savedObject.attributeValues.front().attributeHandle == *efficiency);
  REQUIRE(savedObject.attributeValues.front().value == valueBytes);
  REQUIRE(savedObject.pendingAttributeOwnershipAcquisitionRequests.empty());
  REQUIRE(savedObject.pendingAttributeOwnershipAcquisitionIfAvailableRequests.empty());
  REQUIRE(savedObject.pendingAttributeOwnershipAcquisitionCancellations.empty());
  REQUIRE(savedObject.pendingAttributeOwnershipDivestitureIfWantedNotifications.empty());
  REQUIRE(savedObject.pendingNegotiatedAttributeOwnershipDivestitures.empty());
  REQUIRE(savedObject.pendingConfirmDivestitureNotifications.size() == 1U);
  auto const& savedNotification =
      savedObject.pendingConfirmDivestitureNotifications.front();
  REQUIRE(savedNotification.notificationId == sourceNotification.notificationId);
  REQUIRE(savedNotification.receivingFederateId == requester.membership->id);
  REQUIRE(savedNotification.attributeHandles ==
      std::vector<std::uint64_t>{*efficiency});
  REQUIRE(savedNotification.userSuppliedTag ==
      std::string(reinterpret_cast<char const*>(confirmTag.data()),
                  confirmTag.size()));
  REQUIRE(savedObject.pendingOperationCount == 1U);

  EmbeddedFederationRegistry restarted({}, store);
  REQUIRE(restarted.create(L"exercise", composedRestaurantDefinition()).status ==
      FederationRegistryStatus::applied);
  auto restartedOwner = restarted.join(
      L"exercise", L"publisher", L"owner", noOpCallbackRoute());
  auto restartedRequester = restarted.join(
      L"exercise", L"subscriber", L"requester", noOpCallbackRoute());
  REQUIRE(restartedOwner.membership);
  REQUIRE(restartedRequester.membership);
  REQUIRE(restartedOwner.membership->id == owner.membership->id);
  REQUIRE(restartedRequester.membership->id == requester.membership->id);
  REQUIRE(restarted.requestFederationRestore(
      L"exercise", restartedRequester.membership->id, saveLabel).status ==
      umbra::detail::FederationRestoreControlStatus::applied);
  auto firstRestore = restarted.federateRestoreComplete(
      L"exercise", restartedOwner.membership->id);
  REQUIRE(firstRestore.status ==
      umbra::detail::FederationRestoreControlStatus::applied);
  REQUIRE(firstRestore.ownershipAcquisitionWorkItems.empty());
  auto restored = restarted.federateRestoreComplete(
      L"exercise", restartedRequester.membership->id);
  REQUIRE(restored.status ==
      umbra::detail::FederationRestoreControlStatus::applied);
  REQUIRE(restored.ownershipAcquisitionWorkItems.empty());

  auto const restartedEfficiency = restarted.attributeHandleFor(
      L"exercise", "HLAobjectRoot.Employee.Server", "Efficiency");
  REQUIRE(restartedEfficiency.has_value());
  std::set<std::uint64_t> const restartedEfficiencyOnly{*restartedEfficiency};
  auto restoredOwnerState = restarted.attributeOwnedByFederate(
      L"exercise", restartedOwner.membership->id,
      registered.objectInstanceHandle, *restartedEfficiency);
  REQUIRE(restoredOwnerState.status ==
      umbra::detail::AttributeOwnershipCheckStatus::applied);
  REQUIRE_FALSE(restoredOwnerState.ownedByRequestingFederate);
  auto restoredRequesterState = restarted.attributeOwnedByFederate(
      L"exercise", restartedRequester.membership->id,
      registered.objectInstanceHandle, *restartedEfficiency);
  REQUIRE(restoredRequesterState.status ==
      umbra::detail::AttributeOwnershipCheckStatus::applied);
  REQUIRE(restoredRequesterState.ownedByRequestingFederate);

  auto notificationDelivery = restarted.beginConfirmDivestitureNotification(
      L"exercise", restartedRequester.membership->id,
      registered.objectInstanceHandle, savedNotification.notificationId,
      restartedEfficiencyOnly);
  REQUIRE(notificationDelivery.has_value());
  REQUIRE(notificationDelivery->objectInstanceHandle ==
      registered.objectInstanceHandle);
  REQUIRE(notificationDelivery->securedAttributeHandles == restartedEfficiencyOnly);
  REQUIRE(notificationDelivery->followupWorkItems.empty());
  REQUIRE_FALSE(restarted.beginConfirmDivestitureNotification(
      L"exercise", restartedRequester.membership->id,
      registered.objectInstanceHandle, savedNotification.notificationId,
      restartedEfficiencyOnly));

  std::filesystem::remove_all(directory, ignored);
}
