#include "ieee1516_2025_federation_management_test_support.hpp"
#include "ieee1516_2025_federation_management_fixture_support.hpp"
#include "ieee1516_2025_public_federation_restore_test_support.hpp"

namespace {
TEST_CASE(
    "Embedded public fresh-registry restore rebinds mixed negotiated ownership confirmations and preserves report-file lifetimes under HLA_EVOKED and HLA_IMMEDIATE",
    "[integration][development-profile][federation-management][ownership-management]"
    "[save-restore][durable-save][filesystem][process-restart][restore]"
    "[ownership-ledger-state][attribute-ownership-acquisition]"
    "[attribute-ownership-acquisition-if-available][negotiated-attribute-ownership-divestiture]"
    "[process-restart-attribute-ownership-mixed-negotiated-ownership]"
    "[public-process-restart-attribute-ownership-mixed-negotiated-ownership]"
    "[rti.service.get-object-class-handle][rti.service.get-attribute-handle]"
    "[rti.service.publish-object-class-attributes]"
    "[rti.service.subscribe-object-class-attributes]"
    "[rti.service.register-object-instance][rti.service.update-attribute-values]"
    "[rti.service.attribute-ownership-acquisition]"
    "[rti.service.attribute-ownership-acquisition-if-available]"
    "[rti.service.negotiated-attribute-ownership-divestiture]"
    "[rti.service.confirm-divestiture]"
    "[rti.service.request-federation-save][rti.service.federate-save-begun]"
    "[rti.service.federate-save-complete][rti.service.request-federation-restore]"
    "[rti.service.federate-restore-complete][rti.service.resign-federation-execution]"
    "[federate.callback.discover-object-instance]"
    "[federate.callback.reflect-attribute-values]"
    "[federate.callback.request-divestiture-confirmation]"
    "[federate.callback.attribute-ownership-acquisition-notification]"
    "[federate.callback.initiate-federate-save][federate.callback.federation-saved]"
     "[federate.callback.federation-restore-begun]"
     "[federate.callback.initiate-federate-restore]"
     "[federate.callback.federation-restored]"
     "[callback-immediate]") {
  using public_federation_restore_test_support::ScopedEmbeddedFederationRegistry;
  using public_federation_restore_test_support::configurationForServiceReportDirectory;
  using public_federation_restore_test_support::readTextFile;
  using public_federation_restore_test_support::serviceReportFiles;
  using public_federation_restore_test_support::temporaryFederationSaveDirectory;
  using public_federation_restore_test_support::temporaryServiceReportDirectory;

  auto runScenario = [](CallbackModel const callbackModel) {
  auto const saveDirectory = temporaryFederationSaveDirectory();
  auto const saveStore =
      std::make_shared<umbra::detail::FilesystemFederationSaveCommitStore>(
          saveDirectory.path());
  auto const reportDirectory = temporaryServiceReportDirectory();
  auto sourceConfiguration =
      configurationForServiceReportDirectory(reportDirectory.path());
  sourceConfiguration.withRtiAddress(L"in-process");
  auto const federationName = nextFederationName();
  auto const ownershipFom =
      (std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "cpp" / "tests" /
       "data" / "attribute-update-passel-fom.xml")
          .wstring();
  auto const switchFom =
      (std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "cpp" / "tests" /
       "data" / "switch-support-enabled-fom.xml")
          .wstring();
  std::vector<std::wstring> const fomModules{ownershipFom, switchFom};
  std::wstring const saveLabel =
      L"public-ownership-mixed-negotiated-process-restart";
  std::vector<unsigned char> const efficiencyValueBytes{0x75U, 0x76U};
  std::vector<unsigned char> const cheerfulnessValueBytes{0x77U, 0x78U};
  std::vector<unsigned char> const regularTagBytes{
      0x52U, 0x45U, 0x47U, 0x4DU};
  std::vector<unsigned char> const ifAvailableTagBytes{
      0x57U, 0x54U, 0x41U, 0x4DU};
  std::vector<unsigned char> const divestitureTagBytes{
      0x44U, 0x49U, 0x56U, 0x4DU};
  std::vector<unsigned char> const confirmationTagBytes{
      0x43U, 0x4FU, 0x4EU, 0x4DU};
  VariableLengthData const regularTag(
      regularTagBytes.data(), regularTagBytes.size());
  VariableLengthData const ifAvailableTag(
      ifAvailableTagBytes.data(), ifAvailableTagBytes.size());
  VariableLengthData const divestitureTag(
      divestitureTagBytes.data(), divestitureTagBytes.size());
  VariableLengthData const confirmationTag(
      confirmationTagBytes.data(), confirmationTagBytes.size());
  FederateHandle sourceOwnerHandle;
  ObjectInstanceHandle sourceObjectInstance;
  ObjectClassHandle sourceObjectClass;
  AttributeHandle sourceEfficiency;
  AttributeHandle sourceCheerfulness;
  std::filesystem::path sourceReportFile;

  auto const drainAll = [](RTIambassador& first, RTIambassador& second) {
    for (int pass = 0; pass != 32; ++pass) {
      static_cast<void>(first.evokeMultipleCallbacks(0.0, 0.0));
      static_cast<void>(second.evokeMultipleCallbacks(0.0, 0.0));
    }
  };

  {
    auto const sourceRegistry =
        std::make_shared<umbra::detail::EmbeddedFederationRegistry>(
            nullptr, saveStore);
    ScopedEmbeddedFederationRegistry sourceScope(sourceRegistry);
    ReportingFederateAmbassador ownerReports;
    ReportingFederateAmbassador requesterReports;
    auto owner = makeRti();
    auto requester = makeRti();

    REQUIRE_NOTHROW(owner->connect(ownerReports, callbackModel, sourceConfiguration));
    REQUIRE_NOTHROW(requester->connect(requesterReports, callbackModel));
    REQUIRE_NOTHROW(owner->createFederationExecution(
        federationName, fomModules, standard_hla::mom::integer64_time));
    REQUIRE_NOTHROW(sourceOwnerHandle = owner->joinFederationExecution(
        L"public-ownership-mixed-negotiated-restore-owner",
        L"publisher",
        federationName));
    REQUIRE_NOTHROW(requester->joinFederationExecution(
        L"public-ownership-mixed-negotiated-restore-requester",
        L"subscriber",
        federationName));
    suppressDeclarationRelevanceAdvisories(*owner);
    suppressDeclarationRelevanceAdvisories(*requester);

    auto const filesAtJoin = serviceReportFiles(reportDirectory.path());
    REQUIRE(filesAtJoin.size() == 1U);
    sourceReportFile = filesAtJoin.front();
    REQUIRE(std::filesystem::absolute(sourceReportFile).lexically_normal() ==
            sourceReportFile.lexically_normal());
    auto const initialReportText = readTextFile(sourceReportFile);

    sourceObjectClass = owner->getObjectClassHandle(
        fixture_hla::fom::attribute_fixture_child);
    sourceEfficiency = owner->getAttributeHandle(sourceObjectClass, fixture_hla::fixture::reliable_base_a);
    sourceCheerfulness = owner->getAttributeHandle(sourceObjectClass, fixture_hla::fixture::reliable_base_b);
    REQUIRE(sourceObjectClass.isValid());
    REQUIRE(sourceEfficiency.isValid());
    REQUIRE(sourceCheerfulness.isValid());
    AttributeHandleSet const mixedAttributes{sourceEfficiency, sourceCheerfulness};
    AttributeHandleSet const efficiencyOnly{sourceEfficiency};
    AttributeHandleSet const cheerfulnessOnly{sourceCheerfulness};
    REQUIRE_NOTHROW(requester->subscribeObjectClassAttributes(
        sourceObjectClass, mixedAttributes));
    REQUIRE_NOTHROW(owner->publishObjectClassAttributes(
        sourceObjectClass, mixedAttributes));
    REQUIRE_NOTHROW(sourceObjectInstance =
                        owner->registerObjectInstance(sourceObjectClass));
    REQUIRE(sourceObjectInstance.isValid());
    REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));
    REQUIRE(requesterReports.objectDiscoveryReports.size() == 1U);
    REQUIRE_NOTHROW(requester->publishObjectClassAttributes(
        sourceObjectClass, mixedAttributes));

    AttributeHandleValueMap values;
    values.emplace(
        sourceEfficiency,
        VariableLengthData(efficiencyValueBytes.data(), efficiencyValueBytes.size()));
    values.emplace(
        sourceCheerfulness,
        VariableLengthData(
            cheerfulnessValueBytes.data(), cheerfulnessValueBytes.size()));
    VariableLengthData valueTag;
    REQUIRE_NOTHROW(owner->updateAttributeValues(
        sourceObjectInstance, values, valueTag));
    drainAll(*owner, *requester);

    if (callbackModel == rti1516_2025::HLA_IMMEDIATE) {
      // Hold both owner confirmations and requester-side acquisition work at
      // the same pre-callback boundary used by the evoked scenario.
      REQUIRE_NOTHROW(owner->disableCallbacks());
      REQUIRE_NOTHROW(requester->disableCallbacks());
    }
    REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
        sourceObjectInstance, efficiencyOnly, regularTag));
    REQUIRE_NOTHROW(requester->attributeOwnershipAcquisitionIfAvailable(
        sourceObjectInstance, cheerfulnessOnly, ifAvailableTag));
    REQUIRE_NOTHROW(owner->negotiatedAttributeOwnershipDivestiture(
        sourceObjectInstance, mixedAttributes, divestitureTag));
    REQUIRE(ownerReports.divestitureConfirmationReports.empty());
    REQUIRE(requesterReports.attributeOwnershipAcquisitionReports.empty());

    REQUIRE_NOTHROW(owner->requestFederationSave(saveLabel));
    REQUIRE_NOTHROW(owner->federateSaveBegun());
    REQUIRE_NOTHROW(requester->federateSaveBegun());
    REQUIRE_NOTHROW(owner->federateSaveComplete());
    REQUIRE_NOTHROW(requester->federateSaveComplete());

    auto const durable = saveStore->load(federationName, saveLabel);
    REQUIRE(durable.has_value());
    auto const durableImage =
        umbra::detail::FederationStateImageCodec::decode(durable->stateImage);
    REQUIRE(durableImage.objects.size() == 1U);
    auto const& savedObject = durableImage.objects.front();
    auto const sourceObjectValue =
        rti1516_2025::umbra_binding_detail::objectInstanceHandleValue(
            sourceObjectInstance);
    auto const sourceOwnerValue =
        rti1516_2025::umbra_binding_detail::federateHandleValue(sourceOwnerHandle);
    auto const sourceEfficiencyValue =
        rti1516_2025::umbra_binding_detail::attributeHandleValue(sourceEfficiency);
    auto const sourceCheerfulnessValue =
        rti1516_2025::umbra_binding_detail::attributeHandleValue(sourceCheerfulness);
    REQUIRE(sourceObjectValue.has_value());
    REQUIRE(sourceOwnerValue.has_value());
    REQUIRE(sourceEfficiencyValue.has_value());
    REQUIRE(sourceCheerfulnessValue.has_value());
    REQUIRE(savedObject.handle == *sourceObjectValue);
    REQUIRE(savedObject.attributeValuesPresent);
    REQUIRE(savedObject.attributeValues.size() == 2U);
    auto const savedEfficiency = std::find_if(
        savedObject.attributeValues.begin(), savedObject.attributeValues.end(),
        [&](auto const& value) {
          return value.attributeHandle == *sourceEfficiencyValue;
        });
    auto const savedCheerfulness = std::find_if(
        savedObject.attributeValues.begin(), savedObject.attributeValues.end(),
        [&](auto const& value) {
          return value.attributeHandle == *sourceCheerfulnessValue;
        });
    REQUIRE(savedEfficiency != savedObject.attributeValues.end());
    REQUIRE(savedCheerfulness != savedObject.attributeValues.end());
    REQUIRE(savedEfficiency->value ==
            std::string(reinterpret_cast<char const*>(efficiencyValueBytes.data()),
                        efficiencyValueBytes.size()));
    REQUIRE(savedCheerfulness->value ==
            std::string(reinterpret_cast<char const*>(cheerfulnessValueBytes.data()),
                        cheerfulnessValueBytes.size()));
    REQUIRE(savedObject.pendingAttributeOwnershipAcquisitionRequests.size() == 1U);
    REQUIRE(savedObject.pendingAttributeOwnershipAcquisitionIfAvailableRequests.size() ==
            1U);
    auto const& savedRegular =
        savedObject.pendingAttributeOwnershipAcquisitionRequests.front();
    auto const& savedIfAvailable =
        savedObject.pendingAttributeOwnershipAcquisitionIfAvailableRequests.front();
    REQUIRE(savedRegular.desiredAttributeHandles ==
            std::vector<std::uint64_t>{*sourceEfficiencyValue});
    REQUIRE(savedRegular.userSuppliedTag ==
            std::string(reinterpret_cast<char const*>(regularTagBytes.data()),
                        regularTagBytes.size()));
    REQUIRE(savedIfAvailable.desiredAttributeHandles ==
            std::vector<std::uint64_t>{*sourceCheerfulnessValue});
    REQUIRE(savedIfAvailable.userSuppliedTag ==
            std::string(reinterpret_cast<char const*>(ifAvailableTagBytes.data()),
                        ifAvailableTagBytes.size()));
    REQUIRE(savedObject.pendingNegotiatedAttributeOwnershipDivestitures.size() ==
            2U);
    auto const savedRegularDivestiture = std::find_if(
        savedObject.pendingNegotiatedAttributeOwnershipDivestitures.begin(),
        savedObject.pendingNegotiatedAttributeOwnershipDivestitures.end(),
        [&](auto const& saved) {
          return saved.attributeHandle == *sourceEfficiencyValue;
        });
    auto const savedIfAvailableDivestiture = std::find_if(
        savedObject.pendingNegotiatedAttributeOwnershipDivestitures.begin(),
        savedObject.pendingNegotiatedAttributeOwnershipDivestitures.end(),
        [&](auto const& saved) {
          return saved.attributeHandle == *sourceCheerfulnessValue;
        });
    REQUIRE(savedRegularDivestiture !=
            savedObject.pendingNegotiatedAttributeOwnershipDivestitures.end());
    REQUIRE(savedIfAvailableDivestiture !=
            savedObject.pendingNegotiatedAttributeOwnershipDivestitures.end());
    REQUIRE(savedRegularDivestiture->divestingFederateId == *sourceOwnerValue);
    REQUIRE(savedRegularDivestiture->acquiringFederateIsIfAvailable == false);
    REQUIRE(savedRegularDivestiture->confirmationQueued);
    REQUIRE_FALSE(savedRegularDivestiture->confirmationDelivered);
    REQUIRE(savedIfAvailableDivestiture->divestingFederateId == *sourceOwnerValue);
    REQUIRE(savedIfAvailableDivestiture->acquiringFederateIsIfAvailable);
    REQUIRE(savedIfAvailableDivestiture->confirmationQueued);
    REQUIRE_FALSE(savedIfAvailableDivestiture->confirmationDelivered);
    REQUIRE(savedRegularDivestiture->userSuppliedTag ==
            std::string(reinterpret_cast<char const*>(divestitureTagBytes.data()),
                        divestitureTagBytes.size()));
    REQUIRE(savedIfAvailableDivestiture->userSuppliedTag ==
            std::string(reinterpret_cast<char const*>(divestitureTagBytes.data()),
                        divestitureTagBytes.size()));

    auto const reportAfterSave = readTextFile(sourceReportFile);
    REQUIRE(reportAfterSave.size() > initialReportText.size());
    REQUIRE(reportAfterSave.find("RequestFederationSave") != std::string::npos);
    REQUIRE(reportAfterSave.find("FederateSaveComplete") != std::string::npos);

    REQUIRE_NOTHROW(owner->resignFederationExecution(CANCEL_THEN_DELETE_THEN_DIVEST));
    REQUIRE_NOTHROW(requester->resignFederationExecution(NO_ACTION));
    REQUIRE_NOTHROW(owner->destroyFederationExecution(federationName));
    REQUIRE_NOTHROW(owner->disconnect());
    REQUIRE_NOTHROW(requester->disconnect());
  }

  {
    auto const freshRegistry =
        std::make_shared<umbra::detail::EmbeddedFederationRegistry>(
            nullptr, saveStore);
    ScopedEmbeddedFederationRegistry freshScope(freshRegistry);
    ReportingFederateAmbassador ownerReports;
    ReportingFederateAmbassador requesterReports;
    auto owner = makeRti();
    auto requester = makeRti();
    auto freshConfiguration =
        configurationForServiceReportDirectory(reportDirectory.path());
    freshConfiguration.withRtiAddress(L"in-process");

    REQUIRE_NOTHROW(owner->connect(ownerReports, callbackModel, freshConfiguration));
    REQUIRE_NOTHROW(requester->connect(requesterReports, callbackModel));
    REQUIRE_NOTHROW(owner->createFederationExecution(
        federationName, fomModules, standard_hla::mom::integer64_time));
    FederateHandle freshOwnerHandle;
    REQUIRE_NOTHROW(freshOwnerHandle = owner->joinFederationExecution(
        L"public-ownership-mixed-negotiated-restore-owner",
        L"publisher",
        federationName));
    REQUIRE_NOTHROW(requester->joinFederationExecution(
        L"public-ownership-mixed-negotiated-restore-requester",
        L"subscriber",
        federationName));
    REQUIRE(freshOwnerHandle == sourceOwnerHandle);
    suppressDeclarationRelevanceAdvisories(*owner);
    suppressDeclarationRelevanceAdvisories(*requester);
    auto const freshObjectClass = owner->getObjectClassHandle(
        fixture_hla::fom::attribute_fixture_child);
    auto const freshEfficiency = owner->getAttributeHandle(
        freshObjectClass, fixture_hla::fixture::reliable_base_a);
    auto const freshCheerfulness = owner->getAttributeHandle(
        freshObjectClass, fixture_hla::fixture::reliable_base_b);
    REQUIRE(freshObjectClass.isValid());
    REQUIRE(freshEfficiency.isValid());
    REQUIRE(freshCheerfulness.isValid());

    auto const filesAfterFreshJoin = serviceReportFiles(reportDirectory.path());
    REQUIRE(filesAfterFreshJoin.size() == 2U);
    REQUIRE(std::find(filesAfterFreshJoin.begin(), filesAfterFreshJoin.end(),
                      sourceReportFile) != filesAfterFreshJoin.end());
    auto const freshReportFile = filesAfterFreshJoin.front() == sourceReportFile
        ? filesAfterFreshJoin.back()
        : filesAfterFreshJoin.front();
    REQUIRE(freshReportFile != sourceReportFile);
    auto const freshInitialReportText = readTextFile(freshReportFile);
    AttributeHandleSet const mixedAttributes{freshEfficiency, freshCheerfulness};

    if (callbackModel == rti1516_2025::HLA_IMMEDIATE) {
      REQUIRE_NOTHROW(owner->disableCallbacks());
      REQUIRE_NOTHROW(requester->disableCallbacks());
    }
    REQUIRE_NOTHROW(owner->requestFederationRestore(saveLabel));
    if (callbackModel == rti1516_2025::HLA_EVOKED) {
      drainAll(*owner, *requester);
      REQUIRE(ownerReports.requestFederationRestoreSucceededReports ==
              std::vector<std::wstring>{saveLabel});
      REQUIRE(ownerReports.federationRestoreBegunReportCount == 1U);
      REQUIRE(requesterReports.federationRestoreBegunReportCount == 1U);
      REQUIRE(ownerReports.initiateFederateRestoreReports.size() == 1U);
      REQUIRE(requesterReports.initiateFederateRestoreReports.size() == 1U);
    }

    REQUIRE_NOTHROW(owner->federateRestoreComplete());
    REQUIRE_NOTHROW(requester->federateRestoreComplete());
    if (callbackModel == rti1516_2025::HLA_IMMEDIATE) {
      REQUIRE_NOTHROW(owner->enableCallbacks());
      REQUIRE_NOTHROW(requester->enableCallbacks());
    } else {
      drainAll(*owner, *requester);
    }
    REQUIRE(ownerReports.federationRestoredReportCount == 1U);
    REQUIRE(requesterReports.federationRestoredReportCount == 1U);
    REQUIRE(ownerReports.divestitureConfirmationReports.size() == 2U);
    REQUIRE(requesterReports.attributeOwnershipAcquisitionReports.empty());
    auto const restoredRegularConfirmation = std::find_if(
        ownerReports.divestitureConfirmationReports.begin(),
        ownerReports.divestitureConfirmationReports.end(),
        [&](auto const& report) {
          return report.attributes == AttributeHandleSet{freshEfficiency};
        });
    auto const restoredIfAvailableConfirmation = std::find_if(
        ownerReports.divestitureConfirmationReports.begin(),
        ownerReports.divestitureConfirmationReports.end(),
        [&](auto const& report) {
          return report.attributes == AttributeHandleSet{freshCheerfulness};
        });
    REQUIRE(restoredRegularConfirmation !=
            ownerReports.divestitureConfirmationReports.end());
    REQUIRE(restoredIfAvailableConfirmation !=
            ownerReports.divestitureConfirmationReports.end());
    REQUIRE(restoredRegularConfirmation->objectInstance == sourceObjectInstance);
    REQUIRE(restoredIfAvailableConfirmation->objectInstance == sourceObjectInstance);
    REQUIRE(variableLengthDataBytes(restoredRegularConfirmation->userSuppliedTag) ==
            regularTagBytes);
    REQUIRE(variableLengthDataBytes(
                restoredIfAvailableConfirmation->userSuppliedTag) ==
            ifAvailableTagBytes);

    REQUIRE_NOTHROW(owner->confirmDivestiture(
        sourceObjectInstance, mixedAttributes, confirmationTag));
    REQUIRE_FALSE(owner->isAttributeOwnedByFederate(
        sourceObjectInstance, freshEfficiency));
    REQUIRE_FALSE(owner->isAttributeOwnedByFederate(
        sourceObjectInstance, freshCheerfulness));
    REQUIRE(requester->isAttributeOwnedByFederate(
        sourceObjectInstance, freshEfficiency));
    REQUIRE(requester->isAttributeOwnedByFederate(
        sourceObjectInstance, freshCheerfulness));
    if (callbackModel == rti1516_2025::HLA_EVOKED) {
      REQUIRE(requesterReports.attributeOwnershipAcquisitionReports.empty());
    }
    drainAll(*owner, *requester);
    REQUIRE(requesterReports.attributeOwnershipAcquisitionReports.size() == 1U);
    auto const& notification =
        requesterReports.attributeOwnershipAcquisitionReports.front();
    REQUIRE(notification.kind ==
            ReportingFederateAmbassador::AttributeOwnershipAcquisitionReport::Kind::notification);
    REQUIRE(notification.objectInstance == sourceObjectInstance);
    REQUIRE(notification.attributes == mixedAttributes);
    REQUIRE(variableLengthDataBytes(notification.userSuppliedTag) ==
            confirmationTagBytes);

    auto const filesAfterRestore = serviceReportFiles(reportDirectory.path());
    REQUIRE(filesAfterRestore == filesAfterFreshJoin);
    auto const freshReportAfterRestore = readTextFile(freshReportFile);
    REQUIRE(freshReportAfterRestore.size() > freshInitialReportText.size());
    REQUIRE(freshReportAfterRestore.find("RequestFederationRestore") !=
            std::string::npos);
    REQUIRE(freshReportAfterRestore.find("FederateRestoreComplete") !=
            std::string::npos);
    REQUIRE(freshReportAfterRestore.find("ConfirmDivestiture") !=
            std::string::npos);

    REQUIRE_NOTHROW(requester->unpublishObjectClassAttributes(
        freshObjectClass, mixedAttributes));
    REQUIRE_NOTHROW(owner->resignFederationExecution(CANCEL_THEN_DELETE_THEN_DIVEST));
    REQUIRE_NOTHROW(requester->resignFederationExecution(NO_ACTION));
    REQUIRE_NOTHROW(owner->destroyFederationExecution(federationName));
    REQUIRE_NOTHROW(owner->disconnect());
    REQUIRE_NOTHROW(requester->disconnect());
  }
  };
  SECTION("HLA_EVOKED") {
    runScenario(rti1516_2025::HLA_EVOKED);
  }
  SECTION("HLA_IMMEDIATE") {
    runScenario(rti1516_2025::HLA_IMMEDIATE);
  }
}

}  // namespace
