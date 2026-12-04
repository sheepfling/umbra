#include <catch2/catch_test_macros.hpp>

#include "hla_test_names.hpp"
#include "ieee1516_2025_attribute_ownership_test_support.hpp"
#include "process_public_service_fixture.hpp"

#include <RTI/NullFederateAmbassador.h>
#include <RTI/RTI1516.h>
#include <RTI/encoding/BasicDataElements.h>
#include <RTI/encoding/HLAfixedRecord.h>
#include <RTI/encoding/HLAvariableArray.h>

#if defined(UMBRA_ENABLE_EMBEDDED_FEDERATION_MANAGEMENT)
#include "internal/federation/federation_registry.hpp"
#include "internal/federation/process_federation_service.hpp"
#include "internal/federation/process_transport.hpp"
#include "internal/federation/process_transport_session.hpp"
#include "internal/fom/libxml2_fom_composer.hpp"
#include "internal/fom/libxml2_fom_validator.hpp"
#endif

#include <atomic>
#include <array>
#include <chrono>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#ifndef UMBRA_SOURCE_DIRECTORY
#error "The regular ownership-acquisition test requires the Umbra source directory."
#endif

namespace {

namespace fixture_hla = umbra::test::hla::wide;

using rti1516_2025::AttributeHandle;
using rti1516_2025::AttributeHandleSet;
using rti1516_2025::FederateHandle;
using rti1516_2025::HLA_EVOKED;
using rti1516_2025::HLA_IMMEDIATE;
using rti1516_2025::InteractionClassHandle;
using rti1516_2025::ObjectClassHandle;
using rti1516_2025::ObjectInstanceHandle;
using rti1516_2025::ParameterHandle;
using rti1516_2025::ParameterHandleValueMap;
using rti1516_2025::RegionHandleSet;
using rti1516_2025::RTIambassador;
using rti1516_2025::TransportationTypeHandle;
using rti1516_2025::VariableLengthData;

#if defined(UMBRA_ENABLE_EMBEDDED_FEDERATION_MANAGEMENT)
using umbra::detail::EmbeddedFederationRegistry;
using umbra::detail::ProcessFederationService;
using umbra::detail::ProcessFederationServiceOptions;
using umbra::detail::ProcessTransportListener;
using umbra::detail::ProcessTransportServiceDispatcher;
using umbra::detail::ProcessTransportSession;
#endif

using umbra::test::attribute_ownership_2025::ReportingFederateAmbassador;
using umbra::test::attribute_ownership_2025::composedProcessOwnershipDefinition;
using umbra::test::attribute_ownership_2025::makeRti;
using umbra::test::attribute_ownership_2025::nextFederationName;
using umbra::test::attribute_ownership_2025::resourcePath;
using umbra::test::attribute_ownership_2025::variableLengthDataBytes;

}  // namespace

TEST_CASE(
    "Standalone Attribute Ownership Acquisition honors 2025 release and denial callbacks",
    "[integration][development-profile][ownership-management]"
    "[attribute-ownership-acquisition][standalone]"
    "[rti.service.attribute-ownership-acquisition]"
    "[federate.callback.request-attribute-ownership-release]"
    "[rti.service.attribute-ownership-release-denied]"
    "[federate.callback.attribute-ownership-acquisition-notification]"
    "[federate.callback.attribute-ownership-unavailable]") {
  rti1516_2025::NullFederateAmbassador unjoinedFederate;
  ReportingFederateAmbassador ownerReports;
  ReportingFederateAmbassador requesterReports;
  auto unjoined = makeRti();
  auto owner = makeRti();
  auto requester = makeRti();
  auto const federationName = nextFederationName();
  auto const fomModule = resourcePath("attribute-update-passel-fom.xml").wstring();
  unsigned char const willingToAcquireTagBytes[] = {0x19, 0x53};
  unsigned char const acquisitionTagBytes[] = {0xA5, 0x70, 0xE1};
  unsigned char const denialTagBytes[] = {0xD3, 0x1A, 0x1E, 0xD0};
  VariableLengthData const willingToAcquireTag(
      willingToAcquireTagBytes, sizeof(willingToAcquireTagBytes));
  VariableLengthData const acquisitionTag(acquisitionTagBytes,
                                          sizeof(acquisitionTagBytes));
  VariableLengthData const denialTag(denialTagBytes, sizeof(denialTagBytes));
  ObjectInstanceHandle invalidObjectInstance;
  AttributeHandle invalidAttribute;

  REQUIRE_THROWS_AS(
      unjoined->attributeOwnershipAcquisition(
          invalidObjectInstance, AttributeHandleSet{}, acquisitionTag),
      rti1516_2025::NotConnected);
  REQUIRE_NOTHROW(unjoined->connect(unjoinedFederate, HLA_EVOKED));
  REQUIRE_THROWS_AS(
      unjoined->attributeOwnershipAcquisition(
          invalidObjectInstance, AttributeHandleSet{}, acquisitionTag),
      rti1516_2025::FederateNotExecutionMember);

  REQUIRE_NOTHROW(owner->connect(ownerReports, HLA_EVOKED));
  REQUIRE_NOTHROW(requester->connect(requesterReports, HLA_EVOKED));
  REQUIRE_NOTHROW(owner->createFederationExecution(
      federationName, fomModule, L"HLAinteger64Time"));
  REQUIRE_NOTHROW(owner->joinFederationExecution(
      L"regular-acquisition-owner", L"publisher", federationName));
  REQUIRE_NOTHROW(requester->joinFederationExecution(
      L"regular-acquisition-requester", L"publisher", federationName));

  auto const child = owner->getObjectClassHandle(
      fixture_hla::fom::attribute_fixture_child);
  auto const reliableBaseA = owner->getAttributeHandle(
      child, fixture_hla::fixture::reliable_base_a);
  auto const unownedChild = owner->getAttributeHandle(
      child, fixture_hla::fixture::unowned_child);
  REQUIRE(child.isValid());
  REQUIRE(reliableBaseA.isValid());
  REQUIRE(unownedChild.isValid());

  AttributeHandleSet const requesterAttributes{reliableBaseA, unownedChild};
  REQUIRE_NOTHROW(requester->subscribeObjectClassAttributes(
      child, requesterAttributes));
  REQUIRE_NOTHROW(owner->publishObjectClassAttributes(
      child, AttributeHandleSet{reliableBaseA}));

  ObjectInstanceHandle objectInstance;
  REQUIRE_NOTHROW(objectInstance = owner->registerObjectInstance(child));
  REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(requesterReports.objectDiscoveryReports.size() == 1U);
  REQUIRE(requester->getKnownObjectClassHandle(objectInstance) == child);

  REQUIRE_THROWS_AS(
      requester->attributeOwnershipAcquisition(
          objectInstance, AttributeHandleSet{unownedChild}, acquisitionTag),
      rti1516_2025::ObjectClassNotPublished);
  REQUIRE_NOTHROW(requester->publishObjectClassAttributes(
      child, requesterAttributes));
  REQUIRE_THROWS_AS(
      requester->attributeOwnershipAcquisition(
          invalidObjectInstance, AttributeHandleSet{unownedChild}, acquisitionTag),
      rti1516_2025::ObjectInstanceNotKnown);
  REQUIRE_THROWS_AS(
      requester->attributeOwnershipAcquisition(
          objectInstance, AttributeHandleSet{invalidAttribute}, acquisitionTag),
      rti1516_2025::AttributeNotDefined);
  REQUIRE_THROWS_AS(
      owner->attributeOwnershipReleaseDenied(
          objectInstance, AttributeHandleSet{unownedChild}, denialTag),
      rti1516_2025::AttributeNotOwned);

  // A regular request supersedes the same attribute's pending If Available
  // reservation, but the regular request still asks the owner for release.
  REQUIRE_NOTHROW(requester->attributeOwnershipAcquisitionIfAvailable(
      objectInstance, AttributeHandleSet{reliableBaseA}, willingToAcquireTag));
  REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
      objectInstance, requesterAttributes, acquisitionTag));
  REQUIRE_FALSE(requester->isAttributeOwnedByFederate(objectInstance, unownedChild));
  REQUIRE_THROWS_AS(
      requester->attributeOwnershipAcquisitionIfAvailable(
          objectInstance, AttributeHandleSet{reliableBaseA}, willingToAcquireTag),
      rti1516_2025::AttributeAlreadyBeingAcquired);
  REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
      objectInstance, AttributeHandleSet{reliableBaseA}, acquisitionTag));
  REQUIRE_THROWS_AS(
      requester->unpublishObjectClassAttributes(
          child, AttributeHandleSet{unownedChild}),
      rti1516_2025::OwnershipAcquisitionPending);
  REQUIRE_THROWS_AS(
      requester->unpublishObjectClassAttributes(
          child, AttributeHandleSet{reliableBaseA}),
      rti1516_2025::OwnershipAcquisitionPending);

  REQUIRE(owner->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE_FALSE(owner->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(ownerReports.releaseRequests.size() == 1U);
  auto const& releaseRequest = ownerReports.releaseRequests.front();
  REQUIRE(releaseRequest.objectInstance == objectInstance);
  REQUIRE(releaseRequest.attributes == AttributeHandleSet{reliableBaseA});
  REQUIRE(variableLengthDataBytes(releaseRequest.userSuppliedTag) ==
          std::vector<unsigned char>(
              acquisitionTagBytes,
              acquisitionTagBytes + sizeof(acquisitionTagBytes)));

  while (requester->evokeMultipleCallbacks(0.0, 0.0)) {
  }
  REQUIRE(requesterReports.acquisitionReports.size() == 1U);
  auto const& notification = requesterReports.acquisitionReports.front();
  REQUIRE(notification.kind ==
          ReportingFederateAmbassador::AcquisitionReport::Kind::notification);
  REQUIRE(notification.objectInstance == objectInstance);
  REQUIRE(notification.attributes == AttributeHandleSet{unownedChild});
  REQUIRE(variableLengthDataBytes(notification.userSuppliedTag) ==
          std::vector<unsigned char>(
              acquisitionTagBytes,
              acquisitionTagBytes + sizeof(acquisitionTagBytes)));
  REQUIRE(requester->isAttributeOwnedByFederate(objectInstance, unownedChild));
  REQUIRE_FALSE(requester->isAttributeOwnedByFederate(objectInstance, reliableBaseA));
  REQUIRE_NOTHROW(requester->unpublishObjectClassAttributes(
      child, AttributeHandleSet{unownedChild}));
  REQUIRE_THROWS_AS(
      requester->unpublishObjectClassAttributes(
          child, AttributeHandleSet{reliableBaseA}),
      rti1516_2025::OwnershipAcquisitionPending);

  REQUIRE_NOTHROW(owner->attributeOwnershipReleaseDenied(
      objectInstance, AttributeHandleSet{reliableBaseA}, denialTag));
  REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(requesterReports.acquisitionReports.size() == 2U);
  auto const& unavailable = requesterReports.acquisitionReports.back();
  REQUIRE(unavailable.kind ==
          ReportingFederateAmbassador::AcquisitionReport::Kind::unavailable);
  REQUIRE(unavailable.objectInstance == objectInstance);
  REQUIRE(unavailable.attributes == AttributeHandleSet{reliableBaseA});
  REQUIRE(variableLengthDataBytes(unavailable.userSuppliedTag) ==
          std::vector<unsigned char>(denialTagBytes,
                                     denialTagBytes + sizeof(denialTagBytes)));
  REQUIRE_FALSE(requester->isAttributeOwnedByFederate(objectInstance, reliableBaseA));
  REQUIRE(owner->isAttributeOwnedByFederate(objectInstance, reliableBaseA));
  REQUIRE_NOTHROW(requester->unpublishObjectClassAttributes(
      child, AttributeHandleSet{reliableBaseA}));
  REQUIRE_NOTHROW(owner->attributeOwnershipReleaseDenied(
      objectInstance, AttributeHandleSet{reliableBaseA}, denialTag));
  REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));

  REQUIRE_NOTHROW(requester->publishObjectClassAttributes(
      child, AttributeHandleSet{reliableBaseA}));
  REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
      objectInstance, AttributeHandleSet{reliableBaseA}, acquisitionTag));
  VariableLengthData deletionTag;
  REQUIRE_NOTHROW(owner->deleteObjectInstance(objectInstance, deletionTag));
  REQUIRE_FALSE(owner->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(ownerReports.releaseRequests.size() == 1U);
  REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(requesterReports.acquisitionReports.size() == 2U);
  REQUIRE(requesterReports.objectRemovalReports.size() == 1U);
  REQUIRE(requesterReports.objectRemovalReports.front().objectInstance == objectInstance);

  REQUIRE_NOTHROW(owner->resignFederationExecution(
      rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
  REQUIRE_NOTHROW(requester->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(owner->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(unjoined->disconnect());
  REQUIRE_NOTHROW(owner->disconnect());
  REQUIRE_NOTHROW(requester->disconnect());
}

#if defined(UMBRA_ENABLE_EMBEDDED_FEDERATION_MANAGEMENT)
TEST_CASE(
    "RTIambassador carries Attribute Ownership Acquisition through a configured process endpoint",
    "[integration][development-profile][federation-management][ownership-management]"
    "[transport][process-boundary][process-ownership-acquisition][public-endpoint]"
    "[attribute-ownership-acquisition]"
    "[federate.callback.attribute-ownership-acquisition-notification][2025]") {
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener != nullptr);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      ProcessFederationService service =
          umbra::test::makePreparedProcessFederationService<
              ProcessFederationService>(
              registry,
              composedProcessOwnershipDefinition(),
              ProcessFederationServiceOptions{});
      auto connection = listener->accept(
          nullptr,
          {"process-ownership-acquisition-server", 0xA704U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession session(connection);
      auto handler = service.handlerFor(session);
      auto serveExpected = [&](umbra::detail::TransportServiceOperation operation) {
        if (!ProcessTransportServiceDispatcher::serveOne(
                session,
                [&](umbra::detail::TransportServiceMessage const& request) {
                  if (request.operation != operation) {
                    throw std::runtime_error(
                        "The process ownership-acquisition server received an unexpected operation.");
                  }
                  return handler(request);
                })) {
          throw std::runtime_error(
              "The process ownership-acquisition server lost a request.");
        }
      };

      using umbra::detail::TransportServiceOperation;
      serveExpected(TransportServiceOperation::create_federation_execution);
      serveExpected(TransportServiceOperation::join_federation_execution);
      serveExpected(TransportServiceOperation::get_object_class_handle);
      serveExpected(TransportServiceOperation::get_attribute_handle);
      serveExpected(TransportServiceOperation::get_attribute_handle);
      serveExpected(TransportServiceOperation::publish_object_class_attributes);
      serveExpected(TransportServiceOperation::register_object_instance);
      serveExpected(TransportServiceOperation::publish_object_class_attributes);
      serveExpected(TransportServiceOperation::attribute_ownership_acquisition);
      // A pushed ownership callback can be available before Evoke polls the
      // process endpoint. Poll count is a transport detail, not this case's
      // ownership-notification contract.
      bool resigned = false;
      std::size_t receivePollCount = 0U;
      while (!resigned) {
        if (!ProcessTransportServiceDispatcher::serveOne(
                session,
                [&](umbra::detail::TransportServiceMessage const& request) {
                  if (request.operation ==
                      TransportServiceOperation::receive_interaction) {
                    if (++receivePollCount > 8U) {
                      throw std::runtime_error(
                          "The process ownership-acquisition client exceeded the bounded callback poll allowance.");
                    }
                    return handler(request);
                  }
                  if (request.operation ==
                      TransportServiceOperation::resign_federation_execution) {
                    resigned = true;
                    return handler(request);
                  }
                  throw std::runtime_error(
                      "The process ownership-acquisition server received an unexpected operation after acquisition.");
                })) {
          throw std::runtime_error(
              "The process ownership-acquisition server lost a request after acquisition.");
        }
      }
      umbra::test::serveProcessSessionTermination(
          session,
          handler,
          "The process ownership-acquisition server lost session termination.");
      service.detach(session);
      connection->close();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  auto const federationName = nextFederationName() + L"-process-acquisition";
  auto const fomModule = resourcePath("attribute-update-passel-fom.xml").wstring();
  ReportingFederateAmbassador reports;
  auto rti = makeRti();
  auto configuration = rti1516_2025::RtiConfiguration::createConfiguration()
                           .withConfigurationName(
                               L"process-ownership-acquisition-client")
                           .withRtiAddress(
                               L"tcp://127.0.0.1:" + std::to_wstring(port));
  REQUIRE_NOTHROW(rti->connect(reports, HLA_EVOKED, configuration));
  REQUIRE_NOTHROW(rti->createFederationExecution(
      federationName,
      fomModule));
  REQUIRE_NOTHROW(rti->joinFederationExecution(
      L"process-ownership-acquisition-federate",
      L"publisher",
      federationName));

  auto const child = rti->getObjectClassHandle(
      fixture_hla::fom::attribute_fixture_child);
  auto const ownedAttribute = rti->getAttributeHandle(
      child,
      fixture_hla::fixture::reliable_base_a);
  auto const acquirableAttribute = rti->getAttributeHandle(
      child,
      fixture_hla::fixture::unowned_child);
  REQUIRE(child.isValid());
  REQUIRE(ownedAttribute.isValid());
  REQUIRE(acquirableAttribute.isValid());
  REQUIRE_NOTHROW(rti->publishObjectClassAttributes(
      child,
      AttributeHandleSet{ownedAttribute}));

  ObjectInstanceHandle objectInstance;
  REQUIRE_NOTHROW(objectInstance = rti->registerObjectInstance(child));
  REQUIRE(objectInstance.isValid());
  REQUIRE_NOTHROW(rti->publishObjectClassAttributes(
      child,
      AttributeHandleSet{acquirableAttribute}));

  unsigned char const tagBytes[] = {0x3C, 0xA1, 0x7E};
  VariableLengthData const tag(tagBytes, sizeof(tagBytes));
  REQUIRE_NOTHROW(rti->attributeOwnershipAcquisition(
      objectInstance,
      AttributeHandleSet{acquirableAttribute},
      tag));
  REQUIRE(reports.acquisitionReports.empty());
  // The process stream may publish the notification just after the service
  // response. A zero-duration Evoke need not wait for that future arrival.
  auto const notificationDeadline =
      std::chrono::steady_clock::now() + std::chrono::seconds(2);
  while (reports.acquisitionReports.empty() &&
         std::chrono::steady_clock::now() < notificationDeadline) {
    static_cast<void>(rti->evokeMultipleCallbacks(0.01, 0.02));
  }
  REQUIRE(reports.acquisitionReports.size() == 1U);
  auto const& report = reports.acquisitionReports.front();
  REQUIRE(report.kind ==
          ReportingFederateAmbassador::AcquisitionReport::Kind::notification);
  REQUIRE(report.objectInstance == objectInstance);
  REQUIRE(report.attributes == AttributeHandleSet{acquirableAttribute});
  REQUIRE(variableLengthDataBytes(report.userSuppliedTag) ==
          std::vector<unsigned char>(tagBytes, tagBytes + sizeof(tagBytes)));

  REQUIRE_NOTHROW(rti->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(rti->disconnect());
  if (listener) {
    listener.reset();
  }
  if (server.joinable()) {
    server.join();
  }
  REQUIRE_FALSE(serverError);
}

TEST_CASE(
    "RTIambassadors deliver the Attribute Ownership Acquisition release request through a configured process endpoint",
    "[integration][development-profile][federation-management][ownership-management]"
    "[transport][process-boundary][process-ownership-acquisition-release][public-endpoint]"
    "[attribute-ownership-acquisition]"
    "[federate.callback.request-attribute-ownership-release][2025]") {
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener != nullptr);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      ProcessFederationService service =
          umbra::test::makePreparedProcessFederationService<
              ProcessFederationService>(
              registry,
              composedProcessOwnershipDefinition(),
              ProcessFederationServiceOptions{});
      auto ownerConnection = listener->accept(
          nullptr,
          {"process-ownership-acquisition-release-server", 0xA705U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession ownerSession(ownerConnection);
      auto ownerHandler = service.handlerFor(ownerSession);
      auto serveExpected = [&](ProcessTransportSession& session,
                               auto const& handler,
                               umbra::detail::TransportServiceOperation operation,
                               char const* description,
                               bool allowReceivePolls = false) {
        bool servedExpected = false;
        std::size_t receivePollCount = 0U;
        while (!servedExpected) {
          if (!ProcessTransportServiceDispatcher::serveOne(
                  session,
                  [&](umbra::detail::TransportServiceMessage const& request) {
                    if (allowReceivePolls &&
                        (request.operation ==
                             umbra::detail::TransportServiceOperation::receive_interaction ||
                         request.operation ==
                             umbra::detail::TransportServiceOperation::claim_attribute_ownership_release)) {
                      if (++receivePollCount > 256U) {
                        throw std::runtime_error(
                            "The process ownership-acquisition release client exceeded the bounded callback poll allowance.");
                      }
                      return handler(request);
                    }
                    if (request.operation != operation) {
                      throw std::runtime_error(description);
                    }
                    servedExpected = true;
                    return handler(request);
                  })) {
            throw std::runtime_error(description);
          }
        }
      };

      using umbra::detail::TransportServiceOperation;
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::create_federation_execution,
          "The process ownership-acquisition release server lost Create.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::join_federation_execution,
          "The process ownership-acquisition release server lost owner Join.");

      auto requesterConnection = listener->accept(
          nullptr,
          {"process-ownership-acquisition-release-server", 0xA706U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession requesterSession(requesterConnection);
      auto requesterHandler = service.handlerFor(requesterSession);
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::join_federation_execution,
          "The process ownership-acquisition release server lost requester Join.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::get_object_class_handle,
          "The process ownership-acquisition release server lost requester class lookup.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::get_attribute_handle,
          "The process ownership-acquisition release server lost requester attribute lookup.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::subscribe_object_class_attributes,
          "The process ownership-acquisition release server lost requester Subscribe.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::get_object_class_handle,
          "The process ownership-acquisition release server lost owner class lookup.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::get_attribute_handle,
          "The process ownership-acquisition release server lost owner attribute lookup.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::publish_object_class_attributes,
          "The process ownership-acquisition release server lost owner Publish.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::register_object_instance,
          "The process ownership-acquisition release server lost owner Register.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::publish_object_class_attributes,
          "The process ownership-acquisition release server lost requester Publish.",
          true);
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::attribute_ownership_acquisition,
          "The process ownership-acquisition release server lost Acquisition.");
      // The owner may perform any bounded number of callback polls before
      // it reaches the explicit post-callback lookup fence.
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::get_object_class_handle,
          "The process ownership-acquisition release server lost the owner callback fence.",
          true);
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::resign_federation_execution,
          "The process ownership-acquisition release server lost requester Resign.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::resign_federation_execution,
          "The process ownership-acquisition release server lost owner Resign.");
      umbra::test::serveProcessSessionTermination(
          ownerSession,
          ownerHandler,
          "The process ownership-acquisition release server lost owner termination.");
      umbra::test::serveProcessSessionTermination(
          requesterSession,
          requesterHandler,
          "The process ownership-acquisition release server lost requester termination.");
      service.detach(ownerSession);
      service.detach(requesterSession);
      ownerConnection->close();
      requesterConnection->close();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  auto const federationName = nextFederationName() + L"-process-acquisition-release";
  auto const fomModule = resourcePath("attribute-update-passel-fom.xml").wstring();
  ReportingFederateAmbassador ownerReports;
  ReportingFederateAmbassador requesterReports;
  auto owner = makeRti();
  auto requester = makeRti();
  auto ownerConfiguration = rti1516_2025::RtiConfiguration::createConfiguration()
                                .withConfigurationName(
                                    L"process-ownership-acquisition-release-owner")
                                .withRtiAddress(
                                    L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto requesterConfiguration = rti1516_2025::RtiConfiguration::createConfiguration()
                                    .withConfigurationName(
                                        L"process-ownership-acquisition-release-requester")
                                    .withRtiAddress(
                                        L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool ownerJoined = false;
  bool requesterJoined = false;
  try {
    REQUIRE_NOTHROW(owner->connect(
        ownerReports, HLA_EVOKED, ownerConfiguration));
    REQUIRE_NOTHROW(owner->createFederationExecution(
        federationName,
        fomModule));
    REQUIRE_NOTHROW(owner->joinFederationExecution(
        L"process-ownership-acquisition-release-owner",
        L"publisher",
        federationName));
    ownerJoined = true;

    REQUIRE_NOTHROW(requester->connect(
        requesterReports, HLA_EVOKED, requesterConfiguration));
    REQUIRE_NOTHROW(requester->joinFederationExecution(
        L"process-ownership-acquisition-release-requester",
        L"publisher",
        federationName));
    requesterJoined = true;

    auto const requesterClass = requester->getObjectClassHandle(
        fixture_hla::fom::attribute_fixture_child);
    auto const requesterAttribute = requester->getAttributeHandle(
        requesterClass,
        fixture_hla::fixture::reliable_base_a);
    REQUIRE(requesterClass.isValid());
    REQUIRE(requesterAttribute.isValid());
    REQUIRE_NOTHROW(requester->subscribeObjectClassAttributes(
        requesterClass,
        AttributeHandleSet{requesterAttribute}));

    auto const ownerClass = owner->getObjectClassHandle(
        fixture_hla::fom::attribute_fixture_child);
    auto const ownerAttribute = owner->getAttributeHandle(
        ownerClass,
        fixture_hla::fixture::reliable_base_a);
    REQUIRE(ownerClass.isValid());
    REQUIRE(ownerAttribute.isValid());
    REQUIRE_NOTHROW(owner->publishObjectClassAttributes(
        ownerClass,
        AttributeHandleSet{ownerAttribute}));

    ObjectInstanceHandle objectInstance;
    REQUIRE_NOTHROW(objectInstance = owner->registerObjectInstance(ownerClass));
    REQUIRE(objectInstance.isValid());
    auto const discoveryDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (requesterReports.objectDiscoveryReports.empty() &&
           std::chrono::steady_clock::now() < discoveryDeadline) {
      static_cast<void>(requester->evokeMultipleCallbacks(0.01, 0.02));
    }
    REQUIRE(requesterReports.objectDiscoveryReports.size() == 1U);
    REQUIRE(requesterReports.objectDiscoveryReports.front().objectInstance ==
            objectInstance);
    REQUIRE_NOTHROW(requester->publishObjectClassAttributes(
        requesterClass,
        AttributeHandleSet{requesterAttribute}));

    unsigned char const tagBytes[] = {0xC2, 0x11, 0x6D, 0x09};
    VariableLengthData const tag(tagBytes, sizeof(tagBytes));
    REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
        objectInstance,
        AttributeHandleSet{requesterAttribute},
        tag));
    REQUIRE(ownerReports.releaseRequests.empty());
    auto const releaseDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (ownerReports.releaseRequests.empty() &&
           std::chrono::steady_clock::now() < releaseDeadline) {
      static_cast<void>(owner->evokeMultipleCallbacks(0.01, 0.02));
    }
    REQUIRE(ownerReports.releaseRequests.size() == 1U);
    auto const& releaseRequest = ownerReports.releaseRequests.front();
    REQUIRE(releaseRequest.objectInstance == objectInstance);
    REQUIRE(releaseRequest.attributes == AttributeHandleSet{ownerAttribute});
    REQUIRE(variableLengthDataBytes(releaseRequest.userSuppliedTag) ==
            std::vector<unsigned char>(tagBytes, tagBytes + sizeof(tagBytes)));
    REQUIRE(owner->getObjectClassHandle(
                fixture_hla::fom::attribute_fixture_child) == ownerClass);

    // The release request remains pending after the owner callback is
    // observed.  Resignation must therefore use the 2025 cancellation
    // directive; unconditional divestiture is correctly rejected while an
    // acquisition is outstanding.
    REQUIRE_NOTHROW(requester->resignFederationExecution(
        rti1516_2025::CANCEL_PENDING_OWNERSHIP_ACQUISITIONS));
    requesterJoined = false;
    REQUIRE_NOTHROW(owner->resignFederationExecution(
        rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
    ownerJoined = false;
    REQUIRE_NOTHROW(owner->disconnect());
    REQUIRE_NOTHROW(requester->disconnect());
  } catch (...) {
    clientError = std::current_exception();
    if (requesterJoined) {
      try {
        requester->resignFederationExecution(
            rti1516_2025::UNCONDITIONALLY_DIVEST_ATTRIBUTES);
      } catch (...) {
      }
    }
    if (ownerJoined) {
      try {
        owner->resignFederationExecution(
            rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST);
      } catch (...) {
      }
    }
    try {
      requester->disconnect();
    } catch (...) {
    }
    try {
      owner->disconnect();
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
    std::rethrow_exception(clientError);
  }
  REQUIRE_FALSE(serverError);
}

void runDeniedProcessAcquisitionCase(
    rti1516_2025::CallbackModel callbackModel) {
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener != nullptr);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  std::exception_ptr serverError;
  std::thread server([&] {
    std::shared_ptr<umbra::detail::ProcessTransportConnection> ownerConnection;
    std::shared_ptr<umbra::detail::ProcessTransportConnection> requesterConnection;
    try {
      EmbeddedFederationRegistry registry;
      ProcessFederationService service =
          umbra::test::makePreparedProcessFederationService<
              ProcessFederationService>(
              registry,
              composedProcessOwnershipDefinition(),
              ProcessFederationServiceOptions{
                  callbackModel == HLA_IMMEDIATE});
      ownerConnection = listener->accept(
          nullptr,
          {"process-ownership-acquisition-release-denied-server", 0xA707U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession ownerSession(ownerConnection);
      auto ownerHandler = service.handlerFor(ownerSession);
      auto serveExpected = [&](ProcessTransportSession& session,
                               auto const& handler,
                               umbra::detail::TransportServiceOperation operation,
                               char const* description,
                               bool allowCallbackProgress = false) {
        bool servedExpected = false;
        std::size_t progressCount = 0U;
        while (!servedExpected) {
          if (!ProcessTransportServiceDispatcher::serveOne(
                  session,
                  [&](umbra::detail::TransportServiceMessage const& request) {
                    if (allowCallbackProgress &&
                        (request.operation ==
                             umbra::detail::TransportServiceOperation::receive_interaction ||
                         request.operation ==
                             umbra::detail::TransportServiceOperation::claim_attribute_ownership_release ||
                         (callbackModel == HLA_IMMEDIATE &&
                          request.operation ==
                              umbra::detail::TransportServiceOperation::get_object_class_handle))) {
                      if (++progressCount > 256U) {
                        throw std::runtime_error(
                            "The process ownership-acquisition release-denied client exceeded the bounded callback progress allowance.");
                      }
                      return handler(request);
                    }
                    if (request.operation != operation) {
                      throw std::runtime_error(
                          std::string(description) + " (received operation " +
                          std::to_string(static_cast<unsigned>(request.operation)) +
                          ").");
                    }
                    servedExpected = true;
                    return handler(request);
                  })) {
            throw std::runtime_error(description);
          }
        }
      };

      using umbra::detail::TransportServiceOperation;
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::create_federation_execution,
          "The process ownership-acquisition release-denied server lost Create.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::join_federation_execution,
          "The process ownership-acquisition release-denied server lost owner Join.");

      requesterConnection = listener->accept(
          nullptr,
          {"process-ownership-acquisition-release-denied-server", 0xA708U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession requesterSession(requesterConnection);
      auto requesterHandler = service.handlerFor(requesterSession);
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::join_federation_execution,
          "The process ownership-acquisition release-denied server lost requester Join.");
      // Both federates may issue their next service independently after a
      // callback. Keep each scripted session in order without making progress
      // on one connection wait for an unrelated request on the other.
      std::exception_ptr ownerWorkerError;
      std::thread ownerWorker([&] {
        try {
          serveExpected(
              ownerSession, ownerHandler,
              TransportServiceOperation::get_object_class_handle,
              "The process ownership-acquisition release-denied server lost owner class lookup.");
          serveExpected(
              ownerSession, ownerHandler,
              TransportServiceOperation::get_attribute_handle,
              "The process ownership-acquisition release-denied server lost owner attribute lookup.");
          serveExpected(
              ownerSession, ownerHandler,
              TransportServiceOperation::publish_object_class_attributes,
              "The process ownership-acquisition release-denied server lost owner Publish.");
          serveExpected(
              ownerSession, ownerHandler,
              TransportServiceOperation::register_object_instance,
              "The process ownership-acquisition release-denied server lost owner Register.");
          serveExpected(
              ownerSession, ownerHandler,
              TransportServiceOperation::attribute_ownership_release_denied,
              "The process ownership-acquisition release-denied server lost Release Denied.",
              true);
          serveExpected(
              ownerSession, ownerHandler,
              TransportServiceOperation::resign_federation_execution,
              "The process ownership-acquisition release-denied server lost owner Resign.");
        } catch (...) {
          ownerWorkerError = std::current_exception();
          requesterConnection->close();
          ownerConnection->close();
        }
      });
      try {
        serveExpected(
            requesterSession, requesterHandler,
            TransportServiceOperation::get_object_class_handle,
            "The process ownership-acquisition release-denied server lost requester class lookup.");
        serveExpected(
            requesterSession, requesterHandler,
            TransportServiceOperation::get_attribute_handle,
            "The process ownership-acquisition release-denied server lost requester attribute lookup.");
        serveExpected(
            requesterSession, requesterHandler,
            TransportServiceOperation::subscribe_object_class_attributes,
            "The process ownership-acquisition release-denied server lost requester Subscribe.");
        serveExpected(
            requesterSession, requesterHandler,
            TransportServiceOperation::publish_object_class_attributes,
            "The process ownership-acquisition release-denied server lost requester Publish.",
            true);
        serveExpected(
            requesterSession, requesterHandler,
            TransportServiceOperation::attribute_ownership_acquisition,
            "The process ownership-acquisition release-denied server lost Acquisition.");
        serveExpected(
            requesterSession, requesterHandler,
            TransportServiceOperation::query_attribute_ownership,
            "The process ownership-acquisition release-denied server lost the post-denial owner query.",
            true);
        serveExpected(
            requesterSession, requesterHandler,
            TransportServiceOperation::report_successful_void_service_invocation,
            "The process ownership-acquisition release-denied server lost the query service report.");
        serveExpected(
            requesterSession, requesterHandler,
            TransportServiceOperation::resign_federation_execution,
            "The process ownership-acquisition release-denied server lost requester Resign.",
            true);
      } catch (...) {
        requesterConnection->close();
        ownerConnection->close();
        ownerWorker.join();
        if (ownerWorkerError) {
          std::rethrow_exception(ownerWorkerError);
        }
        throw;
      }
      ownerWorker.join();
      if (ownerWorkerError) {
        std::rethrow_exception(ownerWorkerError);
      }
      umbra::test::serveProcessSessionTermination(
          ownerSession,
          ownerHandler,
          "The process ownership-acquisition release-denied server lost owner termination.");
      umbra::test::serveProcessSessionTermination(
          requesterSession,
          requesterHandler,
          "The process ownership-acquisition release-denied server lost requester termination.");
      service.detach(ownerSession);
      service.detach(requesterSession);
      ownerConnection->close();
      requesterConnection->close();
    } catch (...) {
      serverError = std::current_exception();
      if (requesterConnection) {
        requesterConnection->close();
      }
      if (ownerConnection) {
        ownerConnection->close();
      }
    }
  });

  auto const federationName = nextFederationName() + L"-process-acquisition-release-denied";
  auto const fomModule = resourcePath("attribute-update-passel-fom.xml").wstring();
  ReportingFederateAmbassador ownerReports;
  ReportingFederateAmbassador requesterReports;
  auto owner = makeRti();
  auto requester = makeRti();
  auto ownerConfiguration = rti1516_2025::RtiConfiguration::createConfiguration()
                                .withConfigurationName(
                                    L"process-ownership-acquisition-release-denied-owner")
                                .withRtiAddress(
                                    L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto requesterConfiguration = rti1516_2025::RtiConfiguration::createConfiguration()
                                    .withConfigurationName(
                                        L"process-ownership-acquisition-release-denied-requester")
                                    .withRtiAddress(
                                        L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool ownerJoined = false;
  bool requesterJoined = false;
  try {
    REQUIRE_NOTHROW(owner->connect(
        ownerReports, callbackModel, ownerConfiguration));
    REQUIRE_NOTHROW(owner->createFederationExecution(
        federationName,
        fomModule));
    FederateHandle ownerHandle;
    REQUIRE_NOTHROW(ownerHandle = owner->joinFederationExecution(
        L"process-ownership-acquisition-release-denied-owner",
        L"publisher",
        federationName));
    ownerJoined = true;
    REQUIRE(ownerHandle.isValid());

    REQUIRE_NOTHROW(requester->connect(
        requesterReports, callbackModel, requesterConfiguration));
    REQUIRE_NOTHROW(requester->joinFederationExecution(
        L"process-ownership-acquisition-release-denied-requester",
        L"publisher",
        federationName));
    requesterJoined = true;

    auto const requesterClass = requester->getObjectClassHandle(
        fixture_hla::fom::attribute_fixture_child);
    auto const requesterAttribute = requester->getAttributeHandle(
        requesterClass,
        fixture_hla::fixture::reliable_base_a);
    REQUIRE(requesterClass.isValid());
    REQUIRE(requesterAttribute.isValid());
    REQUIRE_NOTHROW(requester->subscribeObjectClassAttributes(
        requesterClass,
        AttributeHandleSet{requesterAttribute}));

    auto const ownerClass = owner->getObjectClassHandle(
        fixture_hla::fom::attribute_fixture_child);
    auto const ownerAttribute = owner->getAttributeHandle(
        ownerClass,
        fixture_hla::fixture::reliable_base_a);
    REQUIRE(ownerClass.isValid());
    REQUIRE(ownerAttribute.isValid());
    REQUIRE_NOTHROW(owner->publishObjectClassAttributes(
        ownerClass,
        AttributeHandleSet{ownerAttribute}));

    ObjectInstanceHandle objectInstance;
    REQUIRE_NOTHROW(objectInstance = owner->registerObjectInstance(ownerClass));
    REQUIRE(objectInstance.isValid());
    // HLA_IMMEDIATE dispatches pending callbacks during ordinary public
    // service calls. It must not need an Evoke call.
    auto advanceCallbacks = [&](RTIambassador& client) {
      if (callbackModel == HLA_EVOKED) {
        static_cast<void>(client.evokeMultipleCallbacks(0.01, 0.02));
      } else {
        static_cast<void>(client.getObjectClassHandle(
            fixture_hla::fom::attribute_fixture_child));
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
      }
    };
    auto const discoveryDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (requesterReports.objectDiscoveryReports.empty() &&
           std::chrono::steady_clock::now() < discoveryDeadline) {
      advanceCallbacks(*requester);
    }
    REQUIRE(requesterReports.objectDiscoveryReports.size() == 1U);
    REQUIRE(requesterReports.objectDiscoveryReports.front().objectInstance ==
            objectInstance);

    REQUIRE_NOTHROW(requester->publishObjectClassAttributes(
        requesterClass,
        AttributeHandleSet{requesterAttribute}));

    unsigned char const acquisitionTagBytes[] = {0xC2, 0x11, 0x6D, 0x09};
    VariableLengthData const acquisitionTag(
        acquisitionTagBytes, sizeof(acquisitionTagBytes));
    REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
        objectInstance,
        AttributeHandleSet{requesterAttribute},
        acquisitionTag));
    if (callbackModel == HLA_EVOKED) {
      REQUIRE(ownerReports.releaseRequests.empty());
    }
    auto const releaseDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (ownerReports.releaseRequests.empty() &&
           std::chrono::steady_clock::now() < releaseDeadline) {
      advanceCallbacks(*owner);
    }
    REQUIRE(ownerReports.releaseRequests.size() == 1U);
    auto const& releaseRequest = ownerReports.releaseRequests.front();
    REQUIRE(releaseRequest.objectInstance == objectInstance);
    REQUIRE(releaseRequest.attributes == AttributeHandleSet{ownerAttribute});

    unsigned char const denialTagBytes[] = {0xDA, 0x7A, 0x01};
    VariableLengthData const denialTag(denialTagBytes, sizeof(denialTagBytes));
    REQUIRE_NOTHROW(owner->attributeOwnershipReleaseDenied(
        objectInstance,
        AttributeHandleSet{ownerAttribute},
        denialTag));
    if (callbackModel == HLA_EVOKED) {
      REQUIRE(requesterReports.acquisitionReports.empty());
    }
    auto const unavailableDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (requesterReports.acquisitionReports.empty() &&
           std::chrono::steady_clock::now() < unavailableDeadline) {
      advanceCallbacks(*requester);
    }
    REQUIRE(requesterReports.acquisitionReports.size() == 1U);
    auto const& unavailable = requesterReports.acquisitionReports.front();
    REQUIRE(unavailable.kind ==
            ReportingFederateAmbassador::AcquisitionReport::Kind::unavailable);
    REQUIRE(unavailable.objectInstance == objectInstance);
    REQUIRE(unavailable.attributes == AttributeHandleSet{requesterAttribute});
    REQUIRE(variableLengthDataBytes(unavailable.userSuppliedTag) ==
            std::vector<unsigned char>(
                denialTagBytes, denialTagBytes + sizeof(denialTagBytes)));

    REQUIRE_NOTHROW(requester->queryAttributeOwnership(
        objectInstance, AttributeHandleSet{requesterAttribute}));
    if (callbackModel == HLA_EVOKED) {
      REQUIRE(requesterReports.attributeOwnershipReports.empty());
    }
    auto const ownerQueryDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (requesterReports.attributeOwnershipReports.empty() &&
           std::chrono::steady_clock::now() < ownerQueryDeadline) {
      advanceCallbacks(*requester);
    }
    REQUIRE(requesterReports.attributeOwnershipReports.size() == 1U);
    auto const& ownership = requesterReports.attributeOwnershipReports.front();
    REQUIRE(ownership.kind ==
            ReportingFederateAmbassador::AttributeOwnershipReport::Kind::federate);
    REQUIRE(ownership.objectInstance == objectInstance);
    REQUIRE(ownership.attributes == AttributeHandleSet{requesterAttribute});
    REQUIRE(ownership.owner == ownerHandle);
    REQUIRE(requesterReports.acquisitionReports.size() == 1U);

    REQUIRE_NOTHROW(requester->resignFederationExecution(
        rti1516_2025::CANCEL_PENDING_OWNERSHIP_ACQUISITIONS));
    requesterJoined = false;
    REQUIRE_NOTHROW(owner->resignFederationExecution(
        rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
    ownerJoined = false;
    REQUIRE_NOTHROW(owner->disconnect());
    REQUIRE_NOTHROW(requester->disconnect());
  } catch (...) {
    clientError = std::current_exception();
    if (requesterJoined) {
      try {
        requester->resignFederationExecution(
            rti1516_2025::CANCEL_PENDING_OWNERSHIP_ACQUISITIONS);
      } catch (...) {
      }
    }
    if (ownerJoined) {
      try {
        owner->resignFederationExecution(
            rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST);
      } catch (...) {
      }
    }
    try {
      requester->disconnect();
    } catch (...) {
    }
    try {
      owner->disconnect();
    } catch (...) {
    }
  }
  if (listener) {
    listener.reset();
  }
  if (server.joinable()) {
    server.join();
  }
  if (serverError) {
    std::rethrow_exception(serverError);
  }
  if (clientError) {
    std::rethrow_exception(clientError);
  }
}

TEST_CASE(
    "RTIambassadors retain the queried owner after a denied process acquisition",
    "[integration][development-profile][federation-management][ownership-management]"
    "[transport][process-boundary][process-ownership-acquisition-release-denied][public-endpoint]"
    "[attribute-ownership-acquisition][federate.callback.attribute-ownership-unavailable]"
    "[query-attribute-ownership][federate.callback.inform-attribute-ownership][2025]") {
  runDeniedProcessAcquisitionCase(HLA_EVOKED);
}

TEST_CASE(
    "RTIambassadors push a denied process acquisition and retain its queried owner",
    "[integration][development-profile][federation-management][ownership-management]"
    "[transport][process-boundary][process-ownership-acquisition-release-denied-push]"
    "[public-endpoint][attribute-ownership-acquisition]"
    "[federate.callback.attribute-ownership-unavailable][query-attribute-ownership]"
    "[federate.callback.inform-attribute-ownership][2025]") {
  runDeniedProcessAcquisitionCase(HLA_IMMEDIATE);
}

TEST_CASE(
    "RTIambassadors deliver Attribute Ownership Acquisition Cancellation through a configured process endpoint",
    "[integration][development-profile][federation-management][ownership-management]"
    "[transport][process-boundary][process-ownership-acquisition-cancellation][public-endpoint]"
    "[attribute-ownership-acquisition][rti.service.cancel-attribute-ownership-acquisition]"
    "[federate.callback.confirm-attribute-ownership-acquisition-cancellation][2025]") {
  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener != nullptr);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      ProcessFederationService service =
          umbra::test::makePreparedProcessFederationService<
              ProcessFederationService>(
              registry,
              composedProcessOwnershipDefinition(),
              ProcessFederationServiceOptions{});
      auto ownerConnection = listener->accept(
          nullptr,
          {"process-ownership-acquisition-cancellation-server", 0xA709U},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession ownerSession(ownerConnection);
      auto ownerHandler = service.handlerFor(ownerSession);
      auto serveExpected = [&](ProcessTransportSession& processSession,
                               auto const& handler,
                               umbra::detail::TransportServiceOperation operation,
                               char const* description,
                               bool allowReceivePolls = false) {
        bool servedExpected = false;
        std::size_t receivePollCount = 0U;
        while (!servedExpected) {
          if (!ProcessTransportServiceDispatcher::serveOne(
                  processSession,
                  [&](umbra::detail::TransportServiceMessage const& request) {
                    if (allowReceivePolls &&
                        request.operation ==
                            umbra::detail::TransportServiceOperation::receive_interaction) {
                      if (++receivePollCount > 256U) {
                        throw std::runtime_error(
                            "The process ownership-acquisition cancellation client exceeded the bounded callback poll allowance.");
                      }
                      return handler(request);
                    }
                    if (request.operation != operation) {
                      throw std::runtime_error(
                          std::string(description) + " (received operation " +
                          std::to_string(static_cast<unsigned>(request.operation)) +
                          ").");
                    }
                    servedExpected = true;
                    return handler(request);
                  })) {
            throw std::runtime_error(description);
          }
        }
      };

      using umbra::detail::TransportServiceOperation;
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::create_federation_execution,
          "The process ownership-acquisition cancellation server lost Create.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::join_federation_execution,
          "The process ownership-acquisition cancellation server lost owner Join.");

      auto requesterConnection = listener->accept(
          nullptr,
          {"process-ownership-acquisition-cancellation-server", 0xA70AU},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession requesterSession(requesterConnection);
      auto requesterHandler = service.handlerFor(requesterSession);
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::join_federation_execution,
          "The process ownership-acquisition cancellation server lost requester Join.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::get_object_class_handle,
          "The process ownership-acquisition cancellation server lost requester class lookup.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::get_attribute_handle,
          "The process ownership-acquisition cancellation server lost requester attribute lookup.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::subscribe_object_class_attributes,
          "The process ownership-acquisition cancellation server lost requester Subscribe.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::get_object_class_handle,
          "The process ownership-acquisition cancellation server lost owner class lookup.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::get_attribute_handle,
          "The process ownership-acquisition cancellation server lost owner attribute lookup.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::publish_object_class_attributes,
          "The process ownership-acquisition cancellation server lost owner Publish.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::register_object_instance,
          "The process ownership-acquisition cancellation server lost owner Register.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::publish_object_class_attributes,
          "The process ownership-acquisition cancellation server lost requester Publish.",
          true);
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::attribute_ownership_acquisition,
          "The process ownership-acquisition cancellation server lost Acquisition.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::cancel_attribute_ownership_acquisition,
          "The process ownership-acquisition cancellation server lost Cancellation.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::report_successful_void_service_invocation,
          "The process ownership-acquisition cancellation server lost its successful service report.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::resign_federation_execution,
          "The process ownership-acquisition cancellation server lost requester Resign.",
          true);
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::resign_federation_execution,
          "The process ownership-acquisition cancellation server lost owner Resign.");
      umbra::test::serveProcessSessionTermination(
          ownerSession,
          ownerHandler,
          "The process ownership-acquisition cancellation server lost owner termination.");
      umbra::test::serveProcessSessionTermination(
          requesterSession,
          requesterHandler,
          "The process ownership-acquisition cancellation server lost requester termination.");
      service.detach(ownerSession);
      service.detach(requesterSession);
      ownerConnection->close();
      requesterConnection->close();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  auto const federationName =
      nextFederationName() + L"-process-acquisition-cancellation";
  auto const fomModule = resourcePath("attribute-update-passel-fom.xml").wstring();
  ReportingFederateAmbassador ownerReports;
  ReportingFederateAmbassador requesterReports;
  auto owner = makeRti();
  auto requester = makeRti();
  auto ownerConfiguration = rti1516_2025::RtiConfiguration::createConfiguration()
                                .withConfigurationName(
                                    L"process-ownership-acquisition-cancellation-owner")
                                .withRtiAddress(
                                    L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto requesterConfiguration = rti1516_2025::RtiConfiguration::createConfiguration()
                                    .withConfigurationName(
                                        L"process-ownership-acquisition-cancellation-requester")
                                    .withRtiAddress(
                                        L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool ownerJoined = false;
  bool requesterJoined = false;
  try {
    REQUIRE_NOTHROW(owner->connect(
        ownerReports, HLA_EVOKED, ownerConfiguration));
    REQUIRE_NOTHROW(owner->createFederationExecution(
        federationName,
        fomModule));
    REQUIRE_NOTHROW(owner->joinFederationExecution(
        L"process-ownership-acquisition-cancellation-owner",
        L"publisher",
        federationName));
    ownerJoined = true;

    REQUIRE_NOTHROW(requester->connect(
        requesterReports, HLA_EVOKED, requesterConfiguration));
    REQUIRE_NOTHROW(requester->joinFederationExecution(
        L"process-ownership-acquisition-cancellation-requester",
        L"publisher",
        federationName));
    requesterJoined = true;

    auto const requesterClass = requester->getObjectClassHandle(
        fixture_hla::fom::attribute_fixture_child);
    auto const requesterAttribute = requester->getAttributeHandle(
        requesterClass,
        fixture_hla::fixture::reliable_base_a);
    REQUIRE(requesterClass.isValid());
    REQUIRE(requesterAttribute.isValid());
    REQUIRE_NOTHROW(requester->subscribeObjectClassAttributes(
        requesterClass,
        AttributeHandleSet{requesterAttribute}));

    auto const ownerClass = owner->getObjectClassHandle(
        fixture_hla::fom::attribute_fixture_child);
    auto const ownerAttribute = owner->getAttributeHandle(
        ownerClass,
        fixture_hla::fixture::reliable_base_a);
    REQUIRE(ownerClass.isValid());
    REQUIRE(ownerAttribute.isValid());
    REQUIRE_NOTHROW(owner->publishObjectClassAttributes(
        ownerClass,
        AttributeHandleSet{ownerAttribute}));

    ObjectInstanceHandle objectInstance;
    REQUIRE_NOTHROW(objectInstance = owner->registerObjectInstance(ownerClass));
    REQUIRE(objectInstance.isValid());
    auto const discoveryDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (requesterReports.objectDiscoveryReports.empty() &&
           std::chrono::steady_clock::now() < discoveryDeadline) {
      static_cast<void>(requester->evokeMultipleCallbacks(0.01, 0.02));
    }
    REQUIRE(requesterReports.objectDiscoveryReports.size() == 1U);
    REQUIRE(requesterReports.objectDiscoveryReports.front().objectInstance ==
            objectInstance);
    REQUIRE_NOTHROW(requester->publishObjectClassAttributes(
        requesterClass,
        AttributeHandleSet{requesterAttribute}));

    unsigned char const tagBytes[] = {0xC2, 0x11, 0x6D, 0x09};
    VariableLengthData const tag(tagBytes, sizeof(tagBytes));
    REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
        objectInstance,
        AttributeHandleSet{requesterAttribute},
        tag));
    REQUIRE(ownerReports.releaseRequests.empty());
    REQUIRE_NOTHROW(requester->cancelAttributeOwnershipAcquisition(
        objectInstance,
        AttributeHandleSet{requesterAttribute}));
    REQUIRE(ownerReports.releaseRequests.empty());
    REQUIRE(requesterReports.acquisitionCancellationReports.empty());
    auto const confirmationDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (requesterReports.acquisitionCancellationReports.empty() &&
           std::chrono::steady_clock::now() < confirmationDeadline) {
      static_cast<void>(requester->evokeMultipleCallbacks(0.01, 0.02));
    }
    REQUIRE(requesterReports.acquisitionCancellationReports.size() == 1U);
    auto const& cancellation =
        requesterReports.acquisitionCancellationReports.front();
    REQUIRE(cancellation.objectInstance == objectInstance);
    REQUIRE(cancellation.attributes == AttributeHandleSet{requesterAttribute});
    REQUIRE(requesterReports.acquisitionReports.empty());

    REQUIRE_NOTHROW(requester->resignFederationExecution(
        rti1516_2025::CANCEL_PENDING_OWNERSHIP_ACQUISITIONS));
    requesterJoined = false;
    REQUIRE_NOTHROW(owner->resignFederationExecution(
        rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
    ownerJoined = false;
    REQUIRE_NOTHROW(owner->disconnect());
    REQUIRE_NOTHROW(requester->disconnect());
  } catch (...) {
    clientError = std::current_exception();
    if (requesterJoined) {
      try {
        requester->resignFederationExecution(
            rti1516_2025::CANCEL_PENDING_OWNERSHIP_ACQUISITIONS);
      } catch (...) {
      }
    }
    if (ownerJoined) {
      try {
        owner->resignFederationExecution(
            rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST);
      } catch (...) {
      }
    }
    try {
      requester->disconnect();
    } catch (...) {
    }
    try {
      owner->disconnect();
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
    std::rethrow_exception(clientError);
  }
  REQUIRE_FALSE(serverError);
}

void runProcessConfirmDivestitureServiceReportScenario(
    bool selectFileDestination,
    bool exerciseMixedConfirmation = false) {
  class ConfirmingFederateAmbassador final
      : public rti1516_2025::NullFederateAmbassador {
   public:
    struct RequestReport final {
      ObjectInstanceHandle objectInstance;
      AttributeHandleSet attributes;
      VariableLengthData userSuppliedTag;
    };

    struct AcquisitionReport final {
      ObjectInstanceHandle objectInstance;
      AttributeHandleSet attributes;
      VariableLengthData userSuppliedTag;
    };

    void requestDivestitureConfirmation(
        ObjectInstanceHandle const& objectInstance,
        AttributeHandleSet const& attributes,
        VariableLengthData const& userSuppliedTag) override {
      requests.push_back({objectInstance, attributes, userSuppliedTag});
      if (rti != nullptr) {
        unsigned char const confirmationTagBytes[] = {0xE1, 0x6A, 0xB4, 0x2D};
        VariableLengthData const confirmationTag(
            confirmationTagBytes, sizeof(confirmationTagBytes));
        if (exerciseMixedConfirmation) {
          AttributeHandleSet mixedAttributes{attributes};
          mixedAttributes.insert(unrequestedAttribute);
          try {
            rti->confirmDivestiture(
                objectInstance,
                mixedAttributes,
                confirmationTag);
          } catch (rti1516_2025::AttributeDivestitureWasNotRequested const&) {
            mixedConfirmationRejected = true;
          }
          return;
        }
        rti->confirmDivestiture(
            objectInstance, attributes, confirmationTag);
        confirmed = true;
      }
    }

    void attributeOwnershipAcquisitionNotification(
        ObjectInstanceHandle const& objectInstance,
        AttributeHandleSet const& attributes,
        VariableLengthData const& userSuppliedTag) override {
      acquisitions.push_back({objectInstance, attributes, userSuppliedTag});
    }

    RTIambassador* rti = nullptr;
    AttributeHandle unrequestedAttribute;
    bool exerciseMixedConfirmation = false;
    bool mixedConfirmationRejected = false;
    bool confirmed = false;
    std::vector<RequestReport> requests;
    std::vector<AcquisitionReport> acquisitions;
  } ownerReports;
  class ServiceReportObserver final
      : public rti1516_2025::NullFederateAmbassador {
   public:
    struct InteractionReport final {
      InteractionClassHandle interactionClass;
      ParameterHandleValueMap parameterValues;
      VariableLengthData userSuppliedTag;
      TransportationTypeHandle transportationType;
      FederateHandle producingFederate;
    };

    void receiveInteraction(
        InteractionClassHandle const& interactionClass,
        ParameterHandleValueMap const& parameterValues,
        VariableLengthData const& userSuppliedTag,
        TransportationTypeHandle const& transportationType,
        FederateHandle const& producingFederate,
        RegionHandleSet const*) override {
      interactionReports.push_back({
          interactionClass,
          parameterValues,
          userSuppliedTag,
          transportationType,
          producingFederate});
    }

    std::vector<InteractionReport> interactionReports;
  } observerReports;
  ReportingFederateAmbassador requesterReports;

  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener != nullptr);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);

  auto const reportDirectory = std::filesystem::temp_directory_path() /
      ("umbra-process-confirm-divestiture-report-" + std::to_string(
          std::chrono::steady_clock::now().time_since_epoch().count()));
  struct ReportDirectoryCleanup final {
    std::filesystem::path path;
    ~ReportDirectoryCleanup() {
      std::error_code ignored;
      std::filesystem::remove_all(path, ignored);
    }
  } reportDirectoryCleanup{reportDirectory};

  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      ProcessFederationServiceOptions serviceOptions;
      serviceOptions.serviceReportDirectory = reportDirectory;
      ProcessFederationService service =
          umbra::test::makePreparedProcessFederationService<
              ProcessFederationService>(
              registry,
              composedProcessOwnershipDefinition(),
              serviceOptions);
      auto ownerConnection = listener->accept(
          nullptr,
          {"process-confirm-divestiture-server", 0xA70DU},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession ownerSession(ownerConnection);
      auto ownerHandler = service.handlerFor(ownerSession);
      auto serveExpected = [&](ProcessTransportSession& processSession,
                               auto const& handler,
                               umbra::detail::TransportServiceOperation operation,
                               char const* description,
                               bool allowReceivePolls = false)
          -> umbra::detail::TransportServiceMessage {
        umbra::detail::TransportServiceMessage response;
        bool servedExpected = false;
        std::size_t receivePollCount = 0U;
        while (!servedExpected) {
          if (!ProcessTransportServiceDispatcher::serveOne(
                  processSession,
                  [&](umbra::detail::TransportServiceMessage const& request) {
                    if (allowReceivePolls &&
                        request.operation ==
                            umbra::detail::TransportServiceOperation::receive_interaction) {
                      if (++receivePollCount > 256U) {
                        throw std::runtime_error(
                            "The process Confirm Divestiture client exceeded the bounded callback poll allowance.");
                      }
                      return handler(request);
                    }
                    bool const isServiceInvocationReport =
                        request.operation == umbra::detail::
                            TransportServiceOperation::
                            report_successful_service_invocation ||
                        request.operation == umbra::detail::
                            TransportServiceOperation::
                            report_successful_void_service_invocation ||
                        request.operation == umbra::detail::
                            TransportServiceOperation::
                            report_service_exception;
                    if (request.operation != operation &&
                        isServiceInvocationReport) {
                      return handler(request);
                    }
                    if (request.operation != operation) {
                      throw std::runtime_error(description);
                    }
                    servedExpected = true;
                    response = handler(request);
                    return response;
                  })) {
            throw std::runtime_error(description);
          }
        }
        return response;
      };

      using umbra::detail::TransportServiceOperation;
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::create_federation_execution,
          "The process Confirm Divestiture server lost Create.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::join_federation_execution,
          "The process Confirm Divestiture server lost owner Join.");

      auto requesterConnection = listener->accept(
          nullptr,
          {"process-confirm-divestiture-server", 0xA70EU},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession requesterSession(requesterConnection);
      auto requesterHandler = service.handlerFor(requesterSession);
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::join_federation_execution,
          "The process Confirm Divestiture server lost requester Join.");
      auto observerConnection = listener->accept(
          nullptr,
          {"process-confirm-divestiture-server", 0xA70FU},
          [](std::wstring) {},
          [](std::wstring) { return false; });
      ProcessTransportSession observerSession(observerConnection);
      auto observerHandler = service.handlerFor(observerSession);
      serveExpected(
          observerSession,
          observerHandler,
          TransportServiceOperation::join_federation_execution,
          "The process Confirm Divestiture server lost observer Join.");
      serveExpected(
          observerSession,
          observerHandler,
          TransportServiceOperation::get_interaction_class_handle,
          "The process Confirm Divestiture server lost the report interaction lookup.");
      for (std::size_t index = 0U; index < 8U; ++index) {
        serveExpected(
            observerSession,
            observerHandler,
            TransportServiceOperation::get_parameter_handle,
            "The process Confirm Divestiture server lost a report parameter lookup.");
      }
      serveExpected(
          observerSession,
          observerHandler,
          TransportServiceOperation::subscribe_interaction_class,
          "The process Confirm Divestiture server lost the report subscription.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::get_object_class_handle,
          "The process Confirm Divestiture server lost requester class lookup.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::get_attribute_handle,
          "The process Confirm Divestiture server lost requester attribute lookup.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::subscribe_object_class_attributes,
          "The process Confirm Divestiture server lost requester Subscribe.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::get_object_class_handle,
          "The process Confirm Divestiture server lost owner class lookup.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::get_attribute_handle,
          "The process Confirm Divestiture server lost owner attribute lookup.");
      if (exerciseMixedConfirmation) {
        serveExpected(
            ownerSession,
            ownerHandler,
            TransportServiceOperation::get_attribute_handle,
            "The process Confirm Divestiture server lost the unrequested owner attribute lookup.");
      }
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::publish_object_class_attributes,
          "The process Confirm Divestiture server lost owner Publish.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::register_object_instance,
          "The process Confirm Divestiture server lost owner Register.");
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::publish_object_class_attributes,
          "The process Confirm Divestiture server lost requester Publish.",
          true);
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::attribute_ownership_acquisition,
          "The process Confirm Divestiture server lost Acquisition.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::negotiated_attribute_ownership_divestiture,
          "The process Confirm Divestiture server lost Negotiated Divestiture.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::set_service_reporting_switch,
          "The process Confirm Divestiture server lost the service-reporting switch.");
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::set_send_service_reports_to_file_switch,
          "The process Confirm Divestiture server lost the service-report-file switch.");
      if (exerciseMixedConfirmation) {
        serveExpected(
            ownerSession,
            ownerHandler,
            TransportServiceOperation::confirm_divestiture,
            "The process Confirm Divestiture server lost the mixed-set rejection request.",
            true);
        serveExpected(
            ownerSession,
            ownerHandler,
            TransportServiceOperation::report_service_exception,
            "The process Confirm Divestiture server lost the suppressed failure-report request.");
        serveExpected(
            ownerSession,
            ownerHandler,
            TransportServiceOperation::set_service_reporting_switch,
            "The process Confirm Divestiture server lost the reporting re-enable request.");
      }
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::confirm_divestiture,
          "The process Confirm Divestiture server lost Confirm Divestiture.",
          !exerciseMixedConfirmation);
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::report_successful_void_service_invocation,
          "The process Confirm Divestiture server lost its successful service report.");
      if (!selectFileDestination) {
        serveExpected(
            observerSession,
            observerHandler,
            TransportServiceOperation::get_interaction_class_handle,
            "The process Confirm Divestiture server lost the report observer callback fence.",
            true);
      }
      serveExpected(
          requesterSession,
          requesterHandler,
          TransportServiceOperation::resign_federation_execution,
          "The process Confirm Divestiture server lost requester Resign.",
          true);
      serveExpected(
          ownerSession,
          ownerHandler,
          TransportServiceOperation::resign_federation_execution,
          "The process Confirm Divestiture server lost owner Resign.");
      serveExpected(
          observerSession,
          observerHandler,
          TransportServiceOperation::resign_federation_execution,
          "The process Confirm Divestiture server lost observer Resign.");
      umbra::test::serveProcessSessionTermination(
          ownerSession,
          ownerHandler,
          "The process Confirm Divestiture server lost owner termination.");
      umbra::test::serveProcessSessionTermination(
          requesterSession,
          requesterHandler,
          "The process Confirm Divestiture server lost requester termination.");
      umbra::test::serveProcessSessionTermination(
          observerSession,
          observerHandler,
          "The process Confirm Divestiture server lost observer termination.");
      service.detach(ownerSession);
      service.detach(requesterSession);
      service.detach(observerSession);
      ownerConnection->close();
      requesterConnection->close();
      observerConnection->close();
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  auto const federationName =
      nextFederationName() + L"-process-confirm-divestiture";
  auto const fomModule = resourcePath("attribute-update-passel-fom.xml").wstring();
  auto owner = makeRti();
  auto requester = makeRti();
  auto observer = makeRti();
  auto ownerConfiguration = rti1516_2025::RtiConfiguration::createConfiguration()
                                .withConfigurationName(
                                    L"process-confirm-divestiture-owner")
                                .withRtiAddress(
                                    L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto requesterConfiguration = rti1516_2025::RtiConfiguration::createConfiguration()
                                    .withConfigurationName(
                                        L"process-confirm-divestiture-requester")
                                    .withRtiAddress(
                                        L"tcp://127.0.0.1:" + std::to_wstring(port));
  auto observerConfiguration = rti1516_2025::RtiConfiguration::createConfiguration()
                                   .withConfigurationName(
                                       L"process-confirm-divestiture-observer")
                                   .withRtiAddress(
                                       L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  try {
    REQUIRE_NOTHROW(owner->connect(
        ownerReports, HLA_EVOKED, ownerConfiguration));
    ownerReports.rti = owner.get();
    REQUIRE_NOTHROW(owner->createFederationExecution(
        federationName,
        fomModule));
    std::fflush(stdout);
    REQUIRE_NOTHROW(owner->joinFederationExecution(
        L"process-confirm-divestiture-owner",
        L"publisher",
        federationName));

    REQUIRE_NOTHROW(requester->connect(
        requesterReports, HLA_EVOKED, requesterConfiguration));
    REQUIRE_NOTHROW(requester->joinFederationExecution(
        L"process-confirm-divestiture-requester",
        L"publisher",
        federationName));

    REQUIRE_NOTHROW(observer->connect(
        observerReports, HLA_EVOKED, observerConfiguration));
    REQUIRE_NOTHROW(observer->joinFederationExecution(
        L"process-confirm-divestiture-observer",
        L"observer",
        federationName));
    auto const reportClass = observer->getInteractionClassHandle(
        umbra::test::hla::wide::standard::service_invocation);
    REQUIRE(reportClass.isValid());
    std::vector<ParameterHandle> reportParameters;
    for (auto const* name : {
             L"HLAservice",
             L"HLAserviceType",
             L"HLAsuccessIndicator",
             L"HLAsuppliedArguments",
             L"HLAreturnedArgument",
             L"HLAexception",
             L"HLAserialNumber",
             umbra::test::hla::wide::standard::federate}) {
      auto const parameter = observer->getParameterHandle(reportClass, name);
      REQUIRE(parameter.isValid());
      reportParameters.push_back(parameter);
    }
    REQUIRE_NOTHROW(observer->subscribeInteractionClass(reportClass));

    auto const requesterClass = requester->getObjectClassHandle(
        fixture_hla::fom::attribute_fixture_child);
    auto const requesterAttribute = requester->getAttributeHandle(
        requesterClass,
        fixture_hla::fixture::reliable_base_a);
    REQUIRE(requesterClass.isValid());
    REQUIRE(requesterAttribute.isValid());
    REQUIRE_NOTHROW(requester->subscribeObjectClassAttributes(
        requesterClass,
        AttributeHandleSet{requesterAttribute}));

    auto const ownerClass = owner->getObjectClassHandle(
        fixture_hla::fom::attribute_fixture_child);
    auto const ownerAttribute = owner->getAttributeHandle(
        ownerClass,
        fixture_hla::fixture::reliable_base_a);
    AttributeHandle unrequestedAttribute;
    if (exerciseMixedConfirmation) {
      unrequestedAttribute = owner->getAttributeHandle(
          ownerClass,
          fixture_hla::fixture::reliable_base_b);
    }
    REQUIRE(ownerClass.isValid());
    REQUIRE(ownerAttribute.isValid());
    if (exerciseMixedConfirmation) {
      REQUIRE(unrequestedAttribute.isValid());
      ownerReports.unrequestedAttribute = unrequestedAttribute;
      ownerReports.exerciseMixedConfirmation = true;
    }
    AttributeHandleSet const publishedAttributes = exerciseMixedConfirmation
        ? AttributeHandleSet{ownerAttribute, unrequestedAttribute}
        : AttributeHandleSet{ownerAttribute};
    REQUIRE_NOTHROW(owner->publishObjectClassAttributes(
        ownerClass,
        publishedAttributes));

    ObjectInstanceHandle objectInstance;
    REQUIRE_NOTHROW(objectInstance = owner->registerObjectInstance(ownerClass));
    REQUIRE(objectInstance.isValid());
    auto const discoveryDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (requesterReports.objectDiscoveryReports.empty() &&
           std::chrono::steady_clock::now() < discoveryDeadline) {
      static_cast<void>(requester->evokeMultipleCallbacks(0.01, 0.02));
    }
    REQUIRE(requesterReports.objectDiscoveryReports.size() == 1U);
    REQUIRE(requesterReports.objectDiscoveryReports.front().objectInstance ==
            objectInstance);
    REQUIRE_NOTHROW(requester->publishObjectClassAttributes(
        requesterClass,
        AttributeHandleSet{requesterAttribute}));

    unsigned char const negotiatedTagBytes[] = {0xC2, 0x11, 0x6D, 0x09};
    VariableLengthData const negotiatedTag(
        negotiatedTagBytes, sizeof(negotiatedTagBytes));
    REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
        objectInstance,
        AttributeHandleSet{requesterAttribute},
        negotiatedTag));
    REQUIRE(ownerReports.requests.empty());
    REQUIRE_NOTHROW(owner->negotiatedAttributeOwnershipDivestiture(
        objectInstance,
        AttributeHandleSet{ownerAttribute},
        negotiatedTag));
    REQUIRE_NOTHROW(owner->setServiceReportingSwitch(!exerciseMixedConfirmation));
    REQUIRE_NOTHROW(owner->setSendServiceReportsToFileSwitch(
        selectFileDestination));
    REQUIRE(ownerReports.requests.empty());
    auto const confirmationDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (ownerReports.requests.empty() &&
           std::chrono::steady_clock::now() < confirmationDeadline) {
      static_cast<void>(owner->evokeMultipleCallbacks(0.01, 0.02));
    }
    REQUIRE(ownerReports.requests.size() == 1U);
    REQUIRE(ownerReports.requests.front().objectInstance == objectInstance);
    REQUIRE(ownerReports.requests.front().attributes ==
            AttributeHandleSet{ownerAttribute});
    REQUIRE(variableLengthDataBytes(
                ownerReports.requests.front().userSuppliedTag) ==
            std::vector<unsigned char>(
                negotiatedTagBytes,
                negotiatedTagBytes + sizeof(negotiatedTagBytes)));
    if (exerciseMixedConfirmation) {
      REQUIRE(ownerReports.mixedConfirmationRejected);
      REQUIRE_FALSE(ownerReports.confirmed);
      REQUIRE_NOTHROW(owner->setServiceReportingSwitch(true));
      unsigned char const confirmationTagBytes[] = {0xE1, 0x6A, 0xB4, 0x2D};
      VariableLengthData const confirmationTag(
          confirmationTagBytes, sizeof(confirmationTagBytes));
      REQUIRE_NOTHROW(owner->confirmDivestiture(
          objectInstance,
          AttributeHandleSet{ownerAttribute},
          confirmationTag));
      ownerReports.confirmed = true;
    }
    REQUIRE(ownerReports.confirmed);
    REQUIRE(requesterReports.acquisitionReports.empty());

    if (!selectFileDestination) {
      auto const reportDeadline =
          std::chrono::steady_clock::now() + std::chrono::seconds(2);
      while (observerReports.interactionReports.empty() &&
             std::chrono::steady_clock::now() < reportDeadline) {
        static_cast<void>(observer->evokeMultipleCallbacks(0.01, 0.02));
      }
      REQUIRE(observerReports.interactionReports.size() == 1U);
      REQUIRE(observer->getInteractionClassHandle(
                  umbra::test::hla::wide::standard::service_invocation) ==
              reportClass);
      auto const& report = observerReports.interactionReports.front();
      REQUIRE(report.interactionClass == reportClass);
      REQUIRE(report.parameterValues.size() == 8U);
      REQUIRE(report.userSuppliedTag.size() == 0U);
      REQUIRE(report.transportationType.isValid());
      REQUIRE_FALSE(report.producingFederate.isValid());

      rti1516_2025::HLAunicodeString service;
      REQUIRE_NOTHROW(service.decode(
          report.parameterValues.at(reportParameters[0])));
      REQUIRE(service.get() == L"ConfirmDivestiture");
      rti1516_2025::HLAinteger16BE serviceType;
      REQUIRE_NOTHROW(serviceType.decode(
          report.parameterValues.at(reportParameters[1])));
      REQUIRE(serviceType.get() == 3);
      rti1516_2025::HLAboolean success;
      REQUIRE_NOTHROW(success.decode(
          report.parameterValues.at(reportParameters[2])));
      REQUIRE(success.get());

      rti1516_2025::HLAfixedRecord argumentPrototype;
      argumentPrototype.appendElement(rti1516_2025::HLAinteger32BE{})
          .appendElement(rti1516_2025::HLAunicodeString{})
          .appendElement(rti1516_2025::HLAunicodeString{});
      rti1516_2025::HLAvariableArray suppliedArguments{argumentPrototype};
      REQUIRE_NOTHROW(suppliedArguments.decode(
          report.parameterValues.at(reportParameters[3])));
      REQUIRE(suppliedArguments.size() == 3U);
      auto const& tagArgument =
          dynamic_cast<rti1516_2025::HLAfixedRecord const&>(
              suppliedArguments.get(2U));
      REQUIRE(dynamic_cast<rti1516_2025::HLAinteger32BE const&>(
                  tagArgument.get(0U))
                  .get() == 60);
      REQUIRE(dynamic_cast<rti1516_2025::HLAunicodeString const&>(
                  tagArgument.get(1U))
                  .get() == L"User-supplied tag");
      REQUIRE(dynamic_cast<rti1516_2025::HLAunicodeString const&>(
                  tagArgument.get(2U))
                  .get() == L"\"4Wq0LQ==\"");
    } else {
      REQUIRE(observerReports.interactionReports.empty());
    }

    auto const acquisitionDeadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (requesterReports.acquisitionReports.empty() &&
           std::chrono::steady_clock::now() < acquisitionDeadline) {
      static_cast<void>(requester->evokeMultipleCallbacks(0.01, 0.02));
    }
    REQUIRE(requesterReports.acquisitionReports.size() == 1U);
    REQUIRE(requesterReports.acquisitionReports.front().kind ==
            ReportingFederateAmbassador::AcquisitionReport::Kind::notification);
    REQUIRE(requesterReports.acquisitionReports.front().objectInstance ==
            objectInstance);
    REQUIRE(requesterReports.acquisitionReports.front().attributes ==
            AttributeHandleSet{requesterAttribute});
    unsigned char const confirmationTagBytes[] = {0xE1, 0x6A, 0xB4, 0x2D};
    REQUIRE(variableLengthDataBytes(
                requesterReports.acquisitionReports.front().userSuppliedTag) ==
            std::vector<unsigned char>(
                confirmationTagBytes,
                confirmationTagBytes + sizeof(confirmationTagBytes)));

    REQUIRE_NOTHROW(requester->resignFederationExecution(
        rti1516_2025::UNCONDITIONALLY_DIVEST_ATTRIBUTES));
    REQUIRE_NOTHROW(owner->resignFederationExecution(
        rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
    REQUIRE_NOTHROW(observer->resignFederationExecution(
        rti1516_2025::NO_ACTION));
    REQUIRE_NOTHROW(owner->disconnect());
    REQUIRE_NOTHROW(requester->disconnect());
    REQUIRE_NOTHROW(observer->disconnect());
  } catch (...) {
    clientError = std::current_exception();
    requester.reset();
    owner.reset();
    observer.reset();
  }
  if (listener) {
    listener.reset();
  }
  if (server.joinable()) {
    server.join();
  }
  if (serverError) {
    std::rethrow_exception(serverError);
  }
  if (clientError) {
    std::rethrow_exception(clientError);
  }

  if (selectFileDestination) {
    std::string confirmationRecord;
    for (auto const& entry : std::filesystem::directory_iterator(reportDirectory)) {
      if (!entry.is_regular_file()) {
        continue;
      }
      std::ifstream input(entry.path(), std::ios::binary);
      std::string const fileText{
          std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
      if (fileText.find("\"HLAservice\":\"ConfirmDivestiture\"") !=
          std::string::npos) {
        confirmationRecord = fileText;
        break;
      }
    }
    REQUIRE_FALSE(confirmationRecord.empty());
    REQUIRE(confirmationRecord.find("\"HLAsuccessIndicator\":true") !=
            std::string::npos);
    REQUIRE(confirmationRecord.find(
                "\"HLAargumentType\":63,\"HLAargumentName\":\"User-supplied tag\"") !=
            std::string::npos);
    REQUIRE(confirmationRecord.find("\"HLAargumentValue\":\"4Wq0LQ==\"") !=
            std::string::npos);
  } else {
    REQUIRE(observerReports.interactionReports.size() == 1U);
  }
}


TEST_CASE(
    "RTIambassadors deliver Confirm Divestiture through a configured process endpoint",
    "[integration][development-profile][federation-management][ownership-management]"
    "[transport][process-boundary][process-confirm-divestiture][public-endpoint]"
    "[mom][service-reporting][service-report-file][process-confirm-divestiture-service-report]"
    "[negotiated-attribute-ownership-divestiture][confirm-divestiture]"
    "[rti.service.negotiated-attribute-ownership-divestiture]"
    "[rti.service.confirm-divestiture]"
    "[federate.callback.request-divestiture-confirmation]"
    "[federate.callback.attribute-ownership-acquisition-notification][2025]") {
  runProcessConfirmDivestitureServiceReportScenario(true);
}

TEST_CASE(
    "RTIambassadors deliver Confirm Divestiture through process MOM interaction",
    "[integration][development-profile][federation-management][ownership-management]"
    "[transport][process-boundary][process-confirm-divestiture][public-endpoint]"
    "[mom][service-reporting][service-report-interaction]"
    "[process-confirm-divestiture-service-report-interaction]"
    "[negotiated-attribute-ownership-divestiture][confirm-divestiture]"
    "[rti.service.negotiated-attribute-ownership-divestiture]"
    "[rti.service.confirm-divestiture]"
    "[federate.callback.request-divestiture-confirmation]"
    "[federate.callback.attribute-ownership-acquisition-notification]"
    "[federate.callback.receive-interaction][2025]") {
  runProcessConfirmDivestitureServiceReportScenario(false);
}

TEST_CASE(
    "RTIambassadors reject mixed process Confirm Divestiture sets atomically",
    "[integration][development-profile][federation-management][ownership-management]"
    "[transport][process-boundary][public-endpoint]"
    "[process-confirm-divestiture-mixed-set-atomicity]"
    "[rti.service.confirm-divestiture]"
    "[federate.callback.request-divestiture-confirmation]"
    "[federate.callback.attribute-ownership-acquisition-notification][2025]") {
  runProcessConfirmDivestitureServiceReportScenario(false, true);
}


#endif

TEST_CASE(
    "Embedded regular acquisition requires the attribute published at the known class",
    "[integration][development-profile][ownership-management]"
    "[ownership-attribute-publication-eligibility]"
    "[rti.service.attribute-ownership-acquisition]"
    "[rti.service.attribute-ownership-divestiture-if-wanted]"
    "[federate.callback.attribute-ownership-acquisition-notification]") {
  ReportingFederateAmbassador ownerReports;
  ReportingFederateAmbassador requesterReports;
  auto owner = makeRti();
  auto requester = makeRti();
  auto const federationName = nextFederationName();
  auto const fomModule = resourcePath("attribute-update-passel-fom.xml").wstring();

  REQUIRE_NOTHROW(owner->connect(ownerReports, HLA_EVOKED));
  REQUIRE_NOTHROW(requester->connect(requesterReports, HLA_EVOKED));
  REQUIRE_NOTHROW(owner->createFederationExecution(
      federationName, fomModule, L"HLAinteger64Time"));
  REQUIRE_NOTHROW(owner->joinFederationExecution(
      L"publication-eligibility-owner", L"publisher", federationName));
  REQUIRE_NOTHROW(requester->joinFederationExecution(
      L"publication-eligibility-requester", L"publisher", federationName));

  auto const child = owner->getObjectClassHandle(
      fixture_hla::fom::attribute_fixture_child);
  auto const desiredAttribute = owner->getAttributeHandle(
      child, fixture_hla::fixture::reliable_base_a);
  auto const differentAttribute = owner->getAttributeHandle(
      child, fixture_hla::fixture::unowned_child);
  REQUIRE(child.isValid());
  REQUIRE(desiredAttribute.isValid());
  REQUIRE(differentAttribute.isValid());
  AttributeHandleSet const desiredAttributes{desiredAttribute};
  AttributeHandleSet const differentAttributes{differentAttribute};
  REQUIRE_NOTHROW(owner->publishObjectClassAttributes(
      child, desiredAttributes));
  REQUIRE_NOTHROW(requester->subscribeObjectClassAttributes(
      child, desiredAttributes));
  ObjectInstanceHandle objectInstance;
  REQUIRE_NOTHROW(objectInstance = owner->registerObjectInstance(child));
  REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(requesterReports.objectDiscoveryReports.size() == 1U);
  REQUIRE(requesterReports.objectDiscoveryReports.front().objectInstance ==
          objectInstance);
  REQUIRE(requester->getKnownObjectClassHandle(objectInstance) == child);

  unsigned char const acquisitionTagBytes[] = {0xA1, 0x00, 0x25};
  VariableLengthData const acquisitionTag(
      acquisitionTagBytes, sizeof(acquisitionTagBytes));
  REQUIRE_THROWS_AS(
      requester->attributeOwnershipAcquisition(
          objectInstance, desiredAttributes, acquisitionTag),
      rti1516_2025::ObjectClassNotPublished);
  REQUIRE(owner->isAttributeOwnedByFederate(
      objectInstance, desiredAttribute));
  REQUIRE_FALSE(requester->isAttributeOwnedByFederate(
      objectInstance, desiredAttribute));

  // The class is now published, but this ordinary attribute is not.
  REQUIRE_NOTHROW(requester->publishObjectClassAttributes(
      child, differentAttributes));
  REQUIRE_THROWS_AS(
      requester->attributeOwnershipAcquisition(
          objectInstance, desiredAttributes, acquisitionTag),
      rti1516_2025::AttributeNotPublished);
  REQUIRE(owner->isAttributeOwnedByFederate(
      objectInstance, desiredAttribute));
  REQUIRE_FALSE(requester->isAttributeOwnedByFederate(
      objectInstance, desiredAttribute));
  REQUIRE(requesterReports.acquisitionReports.empty());

  // Publication at the known child class admits the same request and lets
  // the owner transfer only the requested instance attribute.
  REQUIRE_NOTHROW(requester->publishObjectClassAttributes(
      child, desiredAttributes));
  REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
      objectInstance, desiredAttributes, acquisitionTag));
  AttributeHandleSet divestedAttributes;
  VariableLengthData const divestitureTag;
  REQUIRE_NOTHROW(owner->attributeOwnershipDivestitureIfWanted(
      objectInstance, desiredAttributes, divestitureTag, divestedAttributes));
  REQUIRE(divestedAttributes == desiredAttributes);
  REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(requesterReports.acquisitionReports.size() == 1U);
  auto const& acquired = requesterReports.acquisitionReports.front();
  REQUIRE(acquired.kind ==
          ReportingFederateAmbassador::AcquisitionReport::Kind::notification);
  REQUIRE(acquired.objectInstance == objectInstance);
  REQUIRE(acquired.attributes == desiredAttributes);
  REQUIRE_FALSE(owner->isAttributeOwnedByFederate(
      objectInstance, desiredAttribute));
  REQUIRE(requester->isAttributeOwnedByFederate(
      objectInstance, desiredAttribute));

  VariableLengthData const deletionTag;
  REQUIRE_NOTHROW(owner->deleteObjectInstance(objectInstance, deletionTag));
  REQUIRE_NOTHROW(requester->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(owner->resignFederationExecution(
      rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
  REQUIRE_NOTHROW(owner->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(requester->disconnect());
  REQUIRE_NOTHROW(owner->disconnect());
}

TEST_CASE(
    "Embedded divestiture if wanted returns only transferred attributes and concludes the rest",
    "[integration][development-profile][2025][ownership-management]"
    "[ownership-divestiture-if-wanted-return-set]"
    "[rti.service.attribute-ownership-acquisition]"
    "[rti.service.attribute-ownership-divestiture-if-wanted]"
    "[federate.callback.attribute-ownership-acquisition-notification]") {
  ReportingFederateAmbassador ownerReports;
  ReportingFederateAmbassador requesterReports;
  auto owner = makeRti();
  auto requester = makeRti();
  auto const federationName = nextFederationName();
  auto const fomModule = resourcePath("attribute-update-passel-fom.xml").wstring();
  unsigned char const acquisitionTagBytes[] = {0xD1U, 0xF2U};
  VariableLengthData const acquisitionTag(
      acquisitionTagBytes, sizeof(acquisitionTagBytes));

  REQUIRE_NOTHROW(owner->connect(ownerReports, HLA_EVOKED));
  REQUIRE_NOTHROW(requester->connect(requesterReports, HLA_EVOKED));
  REQUIRE_NOTHROW(owner->createFederationExecution(
      federationName, fomModule, L"HLAinteger64Time"));
  REQUIRE_NOTHROW(owner->joinFederationExecution(
      L"divestiture-return-set-owner", L"publisher", federationName));
  REQUIRE_NOTHROW(requester->joinFederationExecution(
      L"divestiture-return-set-requester", L"publisher", federationName));

  auto const child = owner->getObjectClassHandle(
      fixture_hla::fom::attribute_fixture_child);
  auto const acquiredIfWanted = owner->getAttributeHandle(
      child, fixture_hla::fixture::reliable_base_a);
  auto const notInitiallyWanted = owner->getAttributeHandle(
      child, fixture_hla::fixture::reliable_base_b);
  REQUIRE(child.isValid());
  REQUIRE(acquiredIfWanted.isValid());
  REQUIRE(notInitiallyWanted.isValid());
  AttributeHandleSet const bothAttributes{
      acquiredIfWanted, notInitiallyWanted};
  AttributeHandleSet const wantedFirstAttribute{acquiredIfWanted};
  AttributeHandleSet const wantedSecondAttribute{notInitiallyWanted};

  REQUIRE_NOTHROW(owner->publishObjectClassAttributes(child, bothAttributes));
  REQUIRE_NOTHROW(requester->subscribeObjectClassAttributes(child, bothAttributes));
  REQUIRE_NOTHROW(requester->publishObjectClassAttributes(child, bothAttributes));
  ObjectInstanceHandle objectInstance;
  REQUIRE_NOTHROW(objectInstance = owner->registerObjectInstance(child));
  REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(requesterReports.objectDiscoveryReports.size() == 1U);

  // With no acquisition pending, neither attribute is divested; the empty
  // return set is the complete result of this call.
  AttributeHandleSet divestedAttributes;
  VariableLengthData const divestitureTag;
  REQUIRE_NOTHROW(owner->attributeOwnershipDivestitureIfWanted(
      objectInstance, bothAttributes, divestitureTag, divestedAttributes));
  REQUIRE(divestedAttributes.empty());
  REQUIRE(owner->isAttributeOwnedByFederate(objectInstance, acquiredIfWanted));
  REQUIRE(owner->isAttributeOwnedByFederate(objectInstance, notInitiallyWanted));

  REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
      objectInstance, wantedFirstAttribute, acquisitionTag));
  REQUIRE(owner->isAttributeOwnedByFederate(objectInstance, acquiredIfWanted));
  REQUIRE_FALSE(requester->isAttributeOwnedByFederate(
      objectInstance, acquiredIfWanted));

  // The return set identifies precisely what was divested. The unreturned
  // attribute remains owned and was not kept as a deferred request.
  divestedAttributes.clear();
  REQUIRE_NOTHROW(owner->attributeOwnershipDivestitureIfWanted(
      objectInstance, bothAttributes, divestitureTag, divestedAttributes));
  REQUIRE(divestedAttributes == wantedFirstAttribute);
  REQUIRE_FALSE(owner->isAttributeOwnedByFederate(objectInstance, acquiredIfWanted));
  REQUIRE(owner->isAttributeOwnedByFederate(objectInstance, notInitiallyWanted));
  REQUIRE_FALSE(requester->isAttributeOwnedByFederate(
      objectInstance, notInitiallyWanted));
  REQUIRE(requester->isAttributeOwnedByFederate(objectInstance, acquiredIfWanted));
  REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(requesterReports.acquisitionReports.size() == 1U);
  REQUIRE(requesterReports.acquisitionReports.front().attributes ==
          wantedFirstAttribute);

  // The prior If Wanted call concluded its request for the unreturned
  // attribute: this later acquisition remains pending until a new call.
  REQUIRE_NOTHROW(requester->attributeOwnershipAcquisition(
      objectInstance, wantedSecondAttribute, acquisitionTag));
  REQUIRE(owner->isAttributeOwnedByFederate(objectInstance, notInitiallyWanted));
  REQUIRE_FALSE(requester->isAttributeOwnedByFederate(
      objectInstance, notInitiallyWanted));
  divestedAttributes.clear();
  REQUIRE_NOTHROW(owner->attributeOwnershipDivestitureIfWanted(
      objectInstance,
      wantedSecondAttribute,
      divestitureTag,
      divestedAttributes));
  REQUIRE(divestedAttributes == wantedSecondAttribute);
  REQUIRE_FALSE(owner->isAttributeOwnedByFederate(objectInstance, notInitiallyWanted));
  REQUIRE(requester->isAttributeOwnedByFederate(objectInstance, notInitiallyWanted));
  REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(requesterReports.acquisitionReports.size() == 2U);
  REQUIRE(requesterReports.acquisitionReports.back().attributes ==
          wantedSecondAttribute);

  REQUIRE_NOTHROW(owner->deleteObjectInstance(objectInstance, VariableLengthData{}));
  REQUIRE_NOTHROW(requester->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(owner->resignFederationExecution(
      rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
  REQUIRE_NOTHROW(owner->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(requester->disconnect());
  REQUIRE_NOTHROW(owner->disconnect());
}
