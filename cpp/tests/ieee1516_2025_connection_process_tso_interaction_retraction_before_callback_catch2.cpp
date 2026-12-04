#include <catch2/catch_test_macros.hpp>

#include <array>
#include <atomic>
#include <cstdint>
#include <exception>
#include <memory>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include <RTI/RTI1516.h>
#include <RTI/NullFederateAmbassador.h>
#include <RTI/time/HLAinteger64Interval.h>
#include <RTI/time/HLAinteger64Time.h>

#include <umbra/embedded_profile_configuration.hpp>

#if defined(UMBRA_ENABLE_EMBEDDED_FEDERATION_MANAGEMENT)
#include "ieee1516_2025_process_fom_test_support.hpp"
#include "internal/federation/federation_registry.hpp"
#include "internal/federation/process_federation_service.hpp"
#include "internal/federation/process_transport.hpp"
#include "internal/federation/process_transport_session.hpp"
#include "process_public_service_fixture.hpp"
#include "process_service_report_fixture.hpp"

namespace {

using namespace umbra::detail;
using namespace rti1516_2025;

class InteractionRetractionFederate final : public NullFederateAmbassador {
 public:
  void discoverObjectInstance(
      ObjectInstanceHandle const&, ObjectClassHandle const&,
      std::wstring const&, FederateHandle const&) override {
    ++discoveryCount;
  }

  void reflectAttributeValues(
      ObjectInstanceHandle const&, AttributeHandleValueMap const&,
      VariableLengthData const&, TransportationTypeHandle const&,
      FederateHandle const&, RegionHandleSet const*) override {
    ++attributeReflectionCount;
  }

  void removeObjectInstance(
      ObjectInstanceHandle const&, VariableLengthData const&,
      FederateHandle const&, LogicalTime const&, OrderType, OrderType,
      MessageRetractionHandle const*) override {
    ++objectRemovalCount;
  }

  void receiveInteraction(
      InteractionClassHandle const&, ParameterHandleValueMap const&,
      VariableLengthData const&, TransportationTypeHandle const&,
      FederateHandle const&, RegionHandleSet const*, LogicalTime const&,
      OrderType, OrderType, MessageRetractionHandle const*) override {
    std::scoped_lock lock(mutex);
    ++interactionCount;
  }

  void requestRetraction(MessageRetractionHandle const&) override {
    std::scoped_lock lock(mutex);
    ++requestRetractionCount;
  }

  void timeConstrainedEnabled(LogicalTime const&) override {
    std::scoped_lock lock(mutex);
    ++timeConstrainedEnabledCount;
  }

  void flushQueueGrant(LogicalTime const&, LogicalTime const&) override {
    std::scoped_lock lock(mutex);
    ++flushQueueGrantCount;
  }

  std::mutex mutex;
  unsigned interactionCount = 0;
  unsigned requestRetractionCount = 0;
  unsigned timeConstrainedEnabledCount = 0;
  unsigned flushQueueGrantCount = 0;
  std::atomic<unsigned> discoveryCount{0U};
  std::atomic<unsigned> attributeReflectionCount{0U};
  std::atomic<unsigned> objectRemovalCount{0U};
};

class ProcessFlushQueueFederate final : public NullFederateAmbassador {
 public:
  void timeRegulationEnabled(LogicalTime const&) override {
    ++timeRegulationEnabledCount;
  }

  void timeConstrainedEnabled(LogicalTime const&) override {
    ++timeConstrainedEnabledCount;
  }

  void receiveInteraction(
      InteractionClassHandle const&, ParameterHandleValueMap const&,
      VariableLengthData const&, TransportationTypeHandle const&,
      FederateHandle const&, RegionHandleSet const*, LogicalTime const& time,
      OrderType, OrderType, MessageRetractionHandle const*) override {
    auto const* integerTime = dynamic_cast<HLAinteger64Time const*>(&time);
    if (integerTime == nullptr) {
      throw std::runtime_error("FQR delivered a non-integer process time.");
    }
    interactionTimes.push_back(integerTime->getTime());
    callbackOrder.push_back('I');
  }

  void requestRetraction(MessageRetractionHandle const&) override {
    ++requestRetractionCount;
    callbackOrder.push_back('R');
  }

  void flushQueueGrant(
      LogicalTime const& time,
      LogicalTime const& optimisticTime) override {
    auto const* integerTime = dynamic_cast<HLAinteger64Time const*>(&time);
    auto const* integerOptimisticTime =
        dynamic_cast<HLAinteger64Time const*>(&optimisticTime);
    if (integerTime == nullptr || integerOptimisticTime == nullptr) {
      throw std::runtime_error("FQG delivered a non-integer process time.");
    }
    ++flushQueueGrantCount;
    grantTime = integerTime->getTime();
    optimisticTimeValue = integerOptimisticTime->getTime();
    callbackOrder.push_back('G');
  }

  unsigned timeRegulationEnabledCount = 0U;
  unsigned timeConstrainedEnabledCount = 0U;
  unsigned requestRetractionCount = 0U;
  unsigned flushQueueGrantCount = 0U;
  std::int64_t grantTime = -1;
  std::int64_t optimisticTimeValue = -1;
  std::vector<std::int64_t> interactionTimes;
  std::vector<char> callbackOrder;
};

ProcessFederationServiceOptions processServiceOptions(
    bool const pushReceiveOrderEvents) {
  ProcessFederationServiceOptions options;
  options.pushReceiveOrderEvents = pushReceiveOrderEvents;
  options.createFomPreparation = [](
      std::vector<std::wstring> const& fomModules,
      std::optional<std::wstring> const&,
      std::wstring const& logicalTimeImplementationName)
      -> std::optional<FederationDefinition> {
    if (fomModules.size() != 1U ||
        fomModules.front().find(L"server-owned-") == std::wstring::npos ||
        (!logicalTimeImplementationName.empty() &&
         logicalTimeImplementationName != L"HLAinteger64Time")) {
      return std::nullopt;
    }
    return umbra::test::process_fom_support_2025::composedProcessDefinition();
  };
  return options;
}

}  // namespace

TEST_CASE(
    "RTIambassadors handle pulled timestamped interaction retraction around callback entry",
    "[integration][interaction-management][time-management][retraction]"
    "[transport][process-boundary][public-endpoint]"
    "[process-tso-in-transit][process-tso-interaction-retraction-before-callback]"
    "[process-tso-in-transit-interaction-retraction-before-callback]"
    "[2025]") {
  constexpr wchar_t const* federationName =
      L"process-tso-interaction-retract-before-callback";
  constexpr wchar_t const* senderName = L"interaction-retract-sender";
  constexpr wchar_t const* receiverName = L"interaction-retract-receiver";
  constexpr wchar_t const* constrainedReceiverName =
      L"interaction-retract-constrained-receiver";
  constexpr wchar_t const* interactionWide =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
  constexpr wchar_t const* parameterWide = L"TimelinessOk";
  constexpr char const* interactionNarrow =
      "HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
  constexpr char const* parameterNarrow = "TimelinessOk";

  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);
  std::exception_ptr serverError;
  std::shared_ptr<ProcessTransportConnection> senderConnection;
  std::shared_ptr<ProcessTransportConnection> receiverConnection;
  std::shared_ptr<ProcessTransportConnection> constrainedReceiverConnection;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      ProcessFederationService service(
          registry,
          umbra::test::process_fom_support_2025::composedProcessDefinition(),
          processServiceOptions(true));
      std::array<std::exception_ptr, 3U> workerErrors{};
      std::array<std::thread, 3U> workers{};
      std::array<std::unique_ptr<ProcessTransportSession>, 3U> sessions{};

      auto startWorker = [&](std::size_t index,
                             std::shared_ptr<ProcessTransportConnection> connection) {
        sessions[index] = std::make_unique<ProcessTransportSession>(connection);
        auto handler = service.handlerFor(*sessions[index]);
        workers[index] = std::thread(
            [&, index, connection = std::move(connection),
             handler = std::move(handler)]() mutable {
              try {
                bool terminationReceived = false;
                while (ProcessTransportServiceDispatcher::serveOne(
                    *sessions[index], handler, &terminationReceived)) {
                }
                if (!terminationReceived ||
                    !sessions[index]->sendCloseAcknowledgement()) {
                  throw std::runtime_error(
                      "An interaction-retraction process session did not terminate cleanly.");
                }
                service.detach(*sessions[index]);
              } catch (...) {
                workerErrors[index] = std::current_exception();
                connection->close();
              }
            });
      };

      senderConnection = listener->accept(
          nullptr, {"interaction-retract-server", 0x9781U},
          [](std::wstring) {}, [](std::wstring) { return false; });
      startWorker(0U, senderConnection);
      receiverConnection = listener->accept(
          nullptr, {"interaction-retract-server", 0x9782U},
          [](std::wstring) {}, [](std::wstring) { return false; });
      startWorker(1U, receiverConnection);
      constrainedReceiverConnection = listener->accept(
          nullptr, {"interaction-retract-server", 0x9783U},
          [](std::wstring) {}, [](std::wstring) { return false; });
      startWorker(2U, constrainedReceiverConnection);

      try {
        for (auto& worker : workers) {
          if (worker.joinable()) {
            worker.join();
          }
        }
      } catch (...) {
        if (senderConnection) senderConnection->close();
        if (receiverConnection) receiverConnection->close();
        if (constrainedReceiverConnection) constrainedReceiverConnection->close();
        for (auto& worker : workers) {
          if (worker.joinable()) {
            worker.join();
          }
        }
        throw;
      }
      for (auto const& workerError : workerErrors) {
        if (workerError) {
          std::rethrow_exception(workerError);
        }
      }
      senderConnection->close();
      receiverConnection->close();
      constrainedReceiverConnection->close();
    } catch (...) {
      serverError = std::current_exception();
      if (senderConnection) senderConnection->close();
      if (receiverConnection) receiverConnection->close();
      if (constrainedReceiverConnection) constrainedReceiverConnection->close();
    }
  });

  InteractionRetractionFederate senderFederate;
  InteractionRetractionFederate receiverFederate;
  InteractionRetractionFederate constrainedReceiverFederate;
  RTIambassadorFactory factory;
  auto senderRti = factory.createRTIambassador();
  auto receiverRti = factory.createRTIambassador();
  auto constrainedReceiverRti = factory.createRTIambassador();
  auto configuration = RtiConfiguration::createConfiguration()
                           .withConfigurationName(L"interaction-retract-before-callback")
                           .withRtiAddress(
                               L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool senderJoined = false;
  bool receiverJoined = false;
  bool constrainedReceiverJoined = false;
  try {
    REQUIRE(senderRti->connect(senderFederate, HLA_IMMEDIATE, configuration)
                .addressUsed);
    REQUIRE_NOTHROW(senderRti->createFederationExecution(
        federationName, L"server-owned-interaction-retraction-fom.xml"));
    REQUIRE(senderRti->joinFederationExecution(
                senderName, L"interaction-retract-type", federationName)
                .isValid());
    senderJoined = true;
    REQUIRE(receiverRti->connect(receiverFederate, HLA_EVOKED, configuration)
                .addressUsed);
    REQUIRE(receiverRti->joinFederationExecution(
                receiverName, L"interaction-retract-type", federationName)
                .isValid());
    receiverJoined = true;
    REQUIRE(constrainedReceiverRti->connect(
                constrainedReceiverFederate, HLA_EVOKED, configuration)
                .addressUsed);
    REQUIRE(constrainedReceiverRti->joinFederationExecution(
                constrainedReceiverName,
                L"interaction-retract-type",
                federationName)
                .isValid());
    constrainedReceiverJoined = true;

    auto const senderClass = senderRti->getInteractionClassHandle(interactionWide);
    auto const senderParameter = senderRti->getParameterHandle(senderClass, parameterWide);
    auto const receiverClass = receiverRti->getInteractionClassHandle(interactionWide);
    auto const receiverParameter = receiverRti->getParameterHandle(receiverClass, parameterWide);
    auto const constrainedReceiverClass =
        constrainedReceiverRti->getInteractionClassHandle(interactionWide);
    auto const constrainedReceiverParameter =
        constrainedReceiverRti->getParameterHandle(
            constrainedReceiverClass, parameterWide);
    REQUIRE(senderClass == receiverClass);
    REQUIRE(senderParameter == receiverParameter);
    REQUIRE(senderClass == constrainedReceiverClass);
    REQUIRE(senderParameter == constrainedReceiverParameter);
    senderRti->publishInteractionClass(senderClass);
    receiverRti->subscribeInteractionClass(receiverClass);
    constrainedReceiverRti->subscribeInteractionClass(constrainedReceiverClass);
    senderRti->enableTimeRegulation(HLAinteger64Interval(1));
    constrainedReceiverRti->enableTimeConstrained();
    static_cast<void>(constrainedReceiverRti->evokeCallback(0.0));
    REQUIRE(constrainedReceiverFederate.timeConstrainedEnabledCount == 1U);
    receiverRti->disableCallbacks();

    std::array<std::uint8_t, 2U> const bytes{0x52U, 0x54U};
    VariableLengthData const value(bytes.data(), bytes.size());
    ParameterHandleValueMap parameters;
    parameters.emplace(senderParameter, value);
    auto const prePollRetraction = senderRti->sendInteraction(
        senderClass, parameters, value, HLAinteger64Time(5));
    REQUIRE(prePollRetraction.isValid());

    // Retract before the pull leaves the original event in the service queue.
    // The subsequent public poll must not expose it as an interaction callback.
    REQUIRE_NOTHROW(senderRti->retract(prePollRetraction));
    static_cast<void>(receiverRti->evokeCallback(0.0));
    static_cast<void>(receiverRti->getInteractionClassHandle(interactionWide));
    {
      std::scoped_lock lock(receiverFederate.mutex);
      REQUIRE(receiverFederate.interactionCount == 0U);
      REQUIRE(receiverFederate.requestRetractionCount == 0U);
    }

    auto const beforeStartRetraction = senderRti->sendInteraction(
        senderClass, parameters, value, HLAinteger64Time(6));
    REQUIRE(beforeStartRetraction.isValid());

    // Evoke polls the process endpoint and admits the interaction to the
    // callback queue while callbacks are disabled. Retraction therefore
    // lands after pull but before the public callback starts.
    REQUIRE(receiverRti->evokeCallback(0.0));
    REQUIRE(receiverFederate.interactionCount == 0U);
    REQUIRE_NOTHROW(senderRti->retract(beforeStartRetraction));
    static_cast<void>(receiverRti->getInteractionClassHandle(interactionWide));
    receiverRti->enableCallbacks();
    static_cast<void>(receiverRti->evokeCallback(0.0));
    // The canceled callback slot is consumed without starting either the
    // original interaction or a Request Retraction callback.
    static_cast<void>(receiverRti->getInteractionClassHandle(interactionWide));
    {
      std::scoped_lock lock(receiverFederate.mutex);
      REQUIRE(receiverFederate.interactionCount == 0U);
      REQUIRE(receiverFederate.requestRetractionCount == 0U);
    }

    auto const afterEntryRetraction = senderRti->sendInteraction(
        senderClass, parameters, value, HLAinteger64Time(7));
    REQUIRE(afterEntryRetraction.isValid());
    for (int attempt = 0; attempt != 4; ++attempt) {
      static_cast<void>(receiverRti->evokeCallback(0.05));
      std::scoped_lock lock(receiverFederate.mutex);
      if (receiverFederate.interactionCount == 1U) {
        break;
      }
    }
    {
      std::scoped_lock lock(receiverFederate.mutex);
      REQUIRE(receiverFederate.interactionCount == 1U);
      REQUIRE(receiverFederate.requestRetractionCount == 0U);
    }
    static_cast<void>(receiverRti->getInteractionClassHandle(interactionWide));
    REQUIRE_NOTHROW(senderRti->retract(afterEntryRetraction));
    static_cast<void>(receiverRti->evokeCallback(0.0));
    static_cast<void>(receiverRti->getInteractionClassHandle(interactionWide));
    {
      std::scoped_lock lock(receiverFederate.mutex);
      REQUIRE(receiverFederate.interactionCount == 1U);
      REQUIRE(receiverFederate.requestRetractionCount == 1U);
    }

    // Mixed fanout: the unconstrained evoked receiver pulls the event while a
    // constrained receiver keeps its TSO copy queued. Retract both before the
    // former callback starts, then force the constrained queue through FQR to
    // prove the canceled message was removed from both delivery lanes. An
    // unmatched Request Retraction callback is permitted, so only bound its
    // count rather than requiring a particular notification policy.
    receiverRti->disableCallbacks();
    unsigned requestRetractionsBeforeMixedFanout = 0U;
    {
      std::scoped_lock lock(receiverFederate.mutex);
      requestRetractionsBeforeMixedFanout =
          receiverFederate.requestRetractionCount;
    }
    auto const mixedFanoutRetraction = senderRti->sendInteraction(
        senderClass, parameters, value, HLAinteger64Time(8));
    REQUIRE(mixedFanoutRetraction.isValid());
    REQUIRE(receiverRti->evokeCallback(0.0));
    {
      std::scoped_lock lock(receiverFederate.mutex);
      REQUIRE(receiverFederate.interactionCount == 1U);
      REQUIRE(receiverFederate.requestRetractionCount >=
              requestRetractionsBeforeMixedFanout);
      REQUIRE(receiverFederate.requestRetractionCount <=
              requestRetractionsBeforeMixedFanout + 1U);
    }
    constrainedReceiverRti->disableCallbacks();
    REQUIRE_NOTHROW(
        constrainedReceiverRti->flushQueueRequest(HLAinteger64Time(8)));
    {
      std::scoped_lock lock(constrainedReceiverFederate.mutex);
      REQUIRE(constrainedReceiverFederate.interactionCount == 0U);
      REQUIRE(constrainedReceiverFederate.flushQueueGrantCount == 0U);
    }
    REQUIRE_NOTHROW(
        constrainedReceiverRti->resignFederationExecution(NO_ACTION));
    constrainedReceiverJoined = false;
    REQUIRE_NOTHROW(senderRti->retract(mixedFanoutRetraction));
    receiverRti->enableCallbacks();
    static_cast<void>(receiverRti->evokeCallback(0.0));
    static_cast<void>(receiverRti->getInteractionClassHandle(interactionWide));
    {
      std::scoped_lock lock(receiverFederate.mutex);
      REQUIRE(receiverFederate.interactionCount == 1U);
      REQUIRE(receiverFederate.requestRetractionCount >=
              requestRetractionsBeforeMixedFanout);
      REQUIRE(receiverFederate.requestRetractionCount <=
              requestRetractionsBeforeMixedFanout + 1U);
    }
    constrainedReceiverRti->enableCallbacks();
    static_cast<void>(constrainedReceiverRti->evokeCallback(0.0));
    {
      std::scoped_lock lock(constrainedReceiverFederate.mutex);
      REQUIRE(constrainedReceiverFederate.interactionCount == 0U);
      REQUIRE(constrainedReceiverFederate.requestRetractionCount == 0U);
    }

    REQUIRE_NOTHROW(senderRti->resignFederationExecution(NO_ACTION));
    senderJoined = false;
    REQUIRE_NOTHROW(receiverRti->resignFederationExecution(NO_ACTION));
    receiverJoined = false;
    REQUIRE_NOTHROW(senderRti->disconnect());
    REQUIRE_NOTHROW(receiverRti->disconnect());
    REQUIRE_NOTHROW(constrainedReceiverRti->disconnect());
  } catch (...) {
    clientError = std::current_exception();
    if (senderJoined) {
      try { senderRti->resignFederationExecution(DELETE_OBJECTS); } catch (...) {}
    }
    if (receiverJoined) {
      try { receiverRti->resignFederationExecution(NO_ACTION); } catch (...) {}
    }
    if (constrainedReceiverJoined) {
      try {
        constrainedReceiverRti->resignFederationExecution(NO_ACTION);
      } catch (...) {
      }
    }
    try { senderRti->disconnect(); } catch (...) {}
    try { receiverRti->disconnect(); } catch (...) {}
    try { constrainedReceiverRti->disconnect(); } catch (...) {}
  }
  listener.reset();
  if (server.joinable()) server.join();
  if (serverError) {
    try {
      std::rethrow_exception(serverError);
    } catch (std::exception const& error) {
      FAIL("Process interaction-retraction fixture failed: " << error.what());
    }
  }
  if (clientError) std::rethrow_exception(clientError);
  REQUIRE_FALSE(senderJoined);
  REQUIRE_FALSE(receiverJoined);
  REQUIRE_FALSE(constrainedReceiverJoined);
}

TEST_CASE(
    "RTIambassadors discard queued process attribute and removal callbacks when the recipient Resigns before Retract",
    "[integration][object-management][attribute-update][time-management][retraction]"
    "[transport][process-boundary][public-endpoint][process-tso-resign-retraction]"
    "[github-issue-5][2025]") {
  constexpr wchar_t const* federationName =
      L"process-tso-resign-attribute-removal-retraction";
  constexpr wchar_t const* senderName = L"resign-retraction-sender";
  constexpr wchar_t const* receiverName = L"resign-retraction-receiver";
  constexpr wchar_t const* objectClassName =
      L"HLAobjectRoot.Employee.Server";
  constexpr wchar_t const* attributeName = L"HomeNumber";

  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);
  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      ProcessFederationService service(
          registry,
          umbra::test::process_fom_support_2025::composedProcessDefinition(),
          processServiceOptions(true));
      auto senderConnection = listener->accept(
          nullptr, {"resign-retraction-server", 0x9784U},
          [](std::wstring) {}, [](std::wstring) { return false; });
      auto receiverConnection = listener->accept(
          nullptr, {"resign-retraction-server", 0x9785U},
          [](std::wstring) {}, [](std::wstring) { return false; });
      ProcessTransportSession sender(senderConnection);
      ProcessTransportSession receiver(receiverConnection);
      auto senderHandler = service.handlerFor(sender);
      auto receiverHandler = service.handlerFor(receiver);
      std::array<std::exception_ptr, 2U> workerErrors{};
      std::thread senderWorker([&] {
        try {
          bool terminationReceived = false;
          while (ProcessTransportServiceDispatcher::serveOne(
              sender, senderHandler, &terminationReceived)) {
          }
          if (!terminationReceived || !sender.sendCloseAcknowledgement()) {
            throw std::runtime_error(
                "The resign-retraction sender did not complete session termination.");
          }
          service.detach(sender);
        } catch (...) {
          workerErrors[0] = std::current_exception();
        }
        senderConnection->close();
      });
      std::thread receiverWorker([&] {
        try {
          bool terminationReceived = false;
          while (ProcessTransportServiceDispatcher::serveOne(
              receiver, receiverHandler, &terminationReceived)) {
          }
          if (!terminationReceived || !receiver.sendCloseAcknowledgement()) {
            throw std::runtime_error(
                "The resign-retraction receiver did not complete session termination.");
          }
          service.detach(receiver);
        } catch (...) {
          workerErrors[1] = std::current_exception();
        }
        receiverConnection->close();
      });
      senderWorker.join();
      receiverWorker.join();
      if (workerErrors[0]) {
        std::rethrow_exception(workerErrors[0]);
      }
      if (workerErrors[1]) {
        std::rethrow_exception(workerErrors[1]);
      }
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  InteractionRetractionFederate senderFederate;
  InteractionRetractionFederate receiverFederate;
  RTIambassadorFactory factory;
  auto senderRti = factory.createRTIambassador();
  auto receiverRti = factory.createRTIambassador();
  auto configuration = RtiConfiguration::createConfiguration()
                           .withConfigurationName(
                               L"process-tso-resign-family-retractions")
                           .withRtiAddress(
                               L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool senderJoined = false;
  bool receiverJoined = false;
  try {
    REQUIRE(senderRti->connect(senderFederate, HLA_EVOKED, configuration)
                .addressUsed);
    REQUIRE(receiverRti->connect(receiverFederate, HLA_EVOKED, configuration)
                .addressUsed);
    REQUIRE_NOTHROW(senderRti->createFederationExecution(
        federationName, L"server-owned-resign-retraction-fom.xml"));
    REQUIRE(senderRti->joinFederationExecution(
                senderName, L"resign-retraction-type", federationName)
                .isValid());
    senderJoined = true;
    REQUIRE(receiverRti->joinFederationExecution(
                receiverName, L"resign-retraction-type", federationName)
                .isValid());
    receiverJoined = true;

    auto const senderObjectClass =
        senderRti->getObjectClassHandle(objectClassName);
    auto const receiverObjectClass =
        receiverRti->getObjectClassHandle(objectClassName);
    auto const senderAttribute =
        senderRti->getAttributeHandle(senderObjectClass, attributeName);
    auto const receiverAttribute =
        receiverRti->getAttributeHandle(receiverObjectClass, attributeName);
    REQUIRE(senderObjectClass == receiverObjectClass);
    REQUIRE(senderAttribute == receiverAttribute);
    AttributeHandleSet const attributes{senderAttribute};
    senderRti->publishObjectClassAttributes(senderObjectClass, attributes);
    receiverRti->subscribeObjectClassAttributes(receiverObjectClass, attributes);
    auto const objectInstance =
        senderRti->registerObjectInstance(senderObjectClass);
    REQUIRE(objectInstance.isValid());

    for (unsigned attempt = 0U;
         attempt != 8U && receiverFederate.discoveryCount.load() == 0U;
         ++attempt) {
      static_cast<void>(receiverRti->evokeCallback(0.0));
    }
    REQUIRE(receiverFederate.discoveryCount.load() > 0U);
    REQUIRE_NOTHROW(senderRti->enableTimeRegulation(HLAinteger64Interval(1)));

    std::array<std::uint8_t, 2U> const valueBytes{0x34U, 0x32U};
    std::array<std::uint8_t, 3U> const tagBytes{0x52U, 0x45U, 0x46U};
    AttributeHandleValueMap attributeValues;
    attributeValues.emplace(
        senderAttribute,
        VariableLengthData(valueBytes.data(), valueBytes.size()));
    VariableLengthData const tag(tagBytes.data(), tagBytes.size());

    receiverRti->disableCallbacks();
    auto const updateRetraction = senderRti->updateAttributeValues(
        objectInstance,
        attributeValues,
        tag,
        HLAinteger64Time(5));
    REQUIRE(updateRetraction.isValid());
    static_cast<void>(receiverRti->getObjectClassHandle(objectClassName));
    REQUIRE(receiverRti->evokeMultipleCallbacks(0.0, 0.0));
    REQUIRE(receiverFederate.attributeReflectionCount.load() == 0U);
    REQUIRE_NOTHROW(receiverRti->resignFederationExecution(NO_ACTION));
    receiverJoined = false;
    REQUIRE(receiverFederate.attributeReflectionCount.load() == 0U);
    REQUIRE_NOTHROW(senderRti->retract(updateRetraction));

    REQUIRE(receiverRti->joinFederationExecution(
                receiverName, L"resign-retraction-type", federationName)
                .isValid());
    receiverJoined = true;
    receiverRti->enableCallbacks();
    for (unsigned attempt = 0U; attempt != 4U; ++attempt) {
      static_cast<void>(receiverRti->evokeCallback(0.0));
    }
    REQUIRE(receiverFederate.attributeReflectionCount.load() == 0U);

    receiverRti->subscribeObjectClassAttributes(receiverObjectClass, attributes);
    for (unsigned attempt = 0U; attempt != 4U; ++attempt) {
      static_cast<void>(receiverRti->evokeCallback(0.0));
    }
    receiverRti->disableCallbacks();
    auto const removalRetraction = senderRti->deleteObjectInstance(
        objectInstance, tag, HLAinteger64Time(6));
    REQUIRE(removalRetraction.isValid());
    REQUIRE(receiverRti->evokeCallback(0.0));
    REQUIRE(receiverFederate.objectRemovalCount.load() == 0U);
    REQUIRE_NOTHROW(receiverRti->resignFederationExecution(NO_ACTION));
    receiverJoined = false;
    REQUIRE(receiverFederate.objectRemovalCount.load() == 0U);
    REQUIRE_NOTHROW(senderRti->retract(removalRetraction));

    REQUIRE(receiverRti->joinFederationExecution(
                receiverName, L"resign-retraction-type", federationName)
                .isValid());
    receiverJoined = true;
    receiverRti->enableCallbacks();
    for (unsigned attempt = 0U; attempt != 4U; ++attempt) {
      static_cast<void>(receiverRti->evokeCallback(0.0));
    }
    REQUIRE(receiverFederate.objectRemovalCount.load() == 0U);

    REQUIRE_NOTHROW(receiverRti->resignFederationExecution(NO_ACTION));
    receiverJoined = false;
    REQUIRE_NOTHROW(senderRti->resignFederationExecution(DELETE_OBJECTS));
    senderJoined = false;
    REQUIRE_NOTHROW(senderRti->disconnect());
    REQUIRE_NOTHROW(receiverRti->disconnect());
  } catch (...) {
    clientError = std::current_exception();
    if (receiverJoined) {
      try { receiverRti->resignFederationExecution(NO_ACTION); } catch (...) {}
    }
    if (senderJoined) {
      try { senderRti->resignFederationExecution(DELETE_OBJECTS); } catch (...) {}
    }
    try { senderRti->disconnect(); } catch (...) {}
    try { receiverRti->disconnect(); } catch (...) {}
  }
  listener.reset();
  if (server.joinable()) server.join();
  if (serverError) {
    try {
      std::rethrow_exception(serverError);
    } catch (std::exception const& error) {
      FAIL("Process attribute/removal retraction fixture failed: " << error.what());
    }
  }
  if (clientError) std::rethrow_exception(clientError);
  REQUIRE_FALSE(senderJoined);
  REQUIRE_FALSE(receiverJoined);
}

TEST_CASE(
    "RTIambassadors preserve the bounded FQR arrival policy across the process callback boundary",
    "[integration][interaction-management][time-management][flush-queue-request]"
    "[transport][process-boundary][public-endpoint][process-tso-fqr-arrival-boundary]"
    "[github-issue-6][2025]") {
  constexpr wchar_t const* federationName =
      L"process-fqr-arrival-before-evoked-grant";
  constexpr wchar_t const* senderName = L"process-fqr-arrival-sender";
  constexpr wchar_t const* receiverName = L"process-fqr-arrival-receiver";
  constexpr wchar_t const* interactionWide =
      L"HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed";
  constexpr wchar_t const* parameterWide = L"TimelinessOk";

  auto listener = ProcessTransportListener::listen({"127.0.0.1", 0U});
  REQUIRE(listener);
  auto const port = listener->address().port;
  REQUIRE(port != 0U);
  std::exception_ptr serverError;
  std::thread server([&] {
    try {
      EmbeddedFederationRegistry registry;
      ProcessFederationService service(
          registry,
          umbra::test::process_fom_support_2025::composedProcessDefinition(),
          processServiceOptions(false));
      auto senderConnection = listener->accept(
          nullptr, {"fqr-arrival-server", 0x9786U},
          [](std::wstring) {}, [](std::wstring) { return false; });
      auto receiverConnection = listener->accept(
          nullptr, {"fqr-arrival-server", 0x9787U},
          [](std::wstring) {}, [](std::wstring) { return false; });
      ProcessTransportSession sender(senderConnection);
      ProcessTransportSession receiver(receiverConnection);
      auto senderHandler = service.handlerFor(sender);
      auto receiverHandler = service.handlerFor(receiver);
      std::array<std::exception_ptr, 2U> workerErrors{};
      std::thread senderWorker([&] {
        try {
          bool terminationReceived = false;
          while (ProcessTransportServiceDispatcher::serveOne(
              sender, senderHandler, &terminationReceived)) {}
          if (!terminationReceived || !sender.sendCloseAcknowledgement()) {
            throw std::runtime_error(
                "The FQR-arrival sender did not complete session termination.");
          }
          service.detach(sender);
        } catch (...) {
          workerErrors[0] = std::current_exception();
        }
        senderConnection->close();
      });
      std::thread receiverWorker([&] {
        try {
          bool terminationReceived = false;
          while (ProcessTransportServiceDispatcher::serveOne(
              receiver, receiverHandler, &terminationReceived)) {}
          if (!terminationReceived || !receiver.sendCloseAcknowledgement()) {
            throw std::runtime_error(
                "The FQR-arrival receiver did not complete session termination.");
          }
          service.detach(receiver);
        } catch (...) {
          workerErrors[1] = std::current_exception();
        }
        receiverConnection->close();
      });
      senderWorker.join();
      receiverWorker.join();
      if (workerErrors[0]) {
        std::rethrow_exception(workerErrors[0]);
      }
      if (workerErrors[1]) {
        std::rethrow_exception(workerErrors[1]);
      }
    } catch (...) {
      serverError = std::current_exception();
    }
  });

  ProcessFlushQueueFederate senderFederate;
  ProcessFlushQueueFederate receiverFederate;
  RTIambassadorFactory factory;
  auto senderRti = factory.createRTIambassador();
  auto receiverRti = factory.createRTIambassador();
  auto configuration = RtiConfiguration::createConfiguration()
                           .withConfigurationName(
                               L"process-fqr-arrival-before-evoked-grant")
                           .withRtiAddress(
                               L"tcp://127.0.0.1:" + std::to_wstring(port));
  std::exception_ptr clientError;
  bool senderJoined = false;
  bool receiverJoined = false;
  try {
    REQUIRE(senderRti->connect(senderFederate, HLA_EVOKED, configuration)
                .addressUsed);
    REQUIRE(receiverRti->connect(receiverFederate, HLA_EVOKED, configuration)
                .addressUsed);
    REQUIRE_NOTHROW(senderRti->createFederationExecution(
        federationName, L"server-owned-fqr-arrival-fom.xml"));
    REQUIRE(senderRti->joinFederationExecution(
                senderName, L"fqr-arrival-type", federationName)
                .isValid());
    senderJoined = true;
    REQUIRE(receiverRti->joinFederationExecution(
                receiverName, L"fqr-arrival-type", federationName)
                .isValid());
    receiverJoined = true;

    auto const senderClass =
        senderRti->getInteractionClassHandle(interactionWide);
    auto const receiverClass =
        receiverRti->getInteractionClassHandle(interactionWide);
    auto const senderParameter =
        senderRti->getParameterHandle(senderClass, parameterWide);
    auto const receiverParameter =
        receiverRti->getParameterHandle(receiverClass, parameterWide);
    REQUIRE(senderClass == receiverClass);
    REQUIRE(senderParameter == receiverParameter);
    senderRti->publishInteractionClass(senderClass);
    senderRti->changeInteractionOrderType(senderClass, TIMESTAMP);
    receiverRti->subscribeInteractionClass(receiverClass);
    REQUIRE_NOTHROW(receiverRti->enableTimeConstrained());
    static_cast<void>(receiverRti->evokeCallback(0.0));
    REQUIRE(receiverFederate.timeConstrainedEnabledCount == 1U);
    REQUIRE_NOTHROW(senderRti->enableTimeRegulation(HLAinteger64Interval(5)));
    static_cast<void>(senderRti->evokeCallback(0.0));
    REQUIRE(senderFederate.timeRegulationEnabledCount == 1U);

    std::array<std::uint8_t, 2U> const valueBytes{0x46U, 0x51U};
    std::array<std::uint8_t, 3U> const tagBytes{0x52U, 0x41U, 0x54U};
    VariableLengthData const value(valueBytes.data(), valueBytes.size());
    VariableLengthData const tag(tagBytes.data(), tagBytes.size());
    ParameterHandleValueMap parameters;
    parameters.emplace(senderParameter, value);

    // The process coordinator fixes this request's FQR input set when it
    // accepts FQR(10). These later transport arrivals are implementation
    // policy evidence: unlike the embedded dispatcher, the process route does
    // not add them to the already accepted grant, even before the HLA_EVOKED
    // grant callback starts. The second is retracted before callback entry.
    REQUIRE_NOTHROW(receiverRti->flushQueueRequest(HLAinteger64Time(10)));
    REQUIRE(receiverFederate.flushQueueGrantCount == 0U);
    auto const timestampNine = senderRti->sendInteraction(
        senderClass, parameters, tag, HLAinteger64Time(9));
    auto const timestampTwelve = senderRti->sendInteraction(
        senderClass, parameters, tag, HLAinteger64Time(12));
    REQUIRE(timestampNine.isValid());
    REQUIRE(timestampTwelve.isValid());
    REQUIRE_NOTHROW(senderRti->retract(timestampTwelve));
    REQUIRE(receiverFederate.interactionTimes.empty());
    REQUIRE(receiverFederate.flushQueueGrantCount == 0U);

    for (unsigned attempt = 0U;
         attempt != 8U && receiverFederate.flushQueueGrantCount == 0U;
         ++attempt) {
      static_cast<void>(receiverRti->evokeCallback(0.0));
    }
    REQUIRE(receiverFederate.interactionTimes.empty());
    REQUIRE(receiverFederate.flushQueueGrantCount == 1U);
    REQUIRE(receiverFederate.grantTime == 5);
    REQUIRE(receiverFederate.optimisticTimeValue == 10);
    std::vector<char> const deliveredCallbackOrder = [&] {
      std::vector<char> result;
      for (char const callback : receiverFederate.callbackOrder) {
        if (callback != 'R') {
          result.push_back(callback);
        }
      }
      return result;
    }();
    REQUIRE(deliveredCallbackOrder == std::vector<char>{'G'});

    // The grant is 5, so no later TSO input below 5 may be accepted. This
    // checks the producer-side time boundary without inventing a transport
    // arrival requirement for the earlier request.
    REQUIRE_THROWS_AS(
        senderRti->sendInteraction(
            senderClass, parameters, tag, HLAinteger64Time(4)),
        InvalidLogicalTime);
    REQUIRE(receiverFederate.interactionTimes.empty());
    REQUIRE(receiverFederate.flushQueueGrantCount == 1U);

    REQUIRE_NOTHROW(receiverRti->resignFederationExecution(NO_ACTION));
    receiverJoined = false;
    REQUIRE_NOTHROW(senderRti->resignFederationExecution(NO_ACTION));
    senderJoined = false;
    REQUIRE_NOTHROW(senderRti->disconnect());
    REQUIRE_NOTHROW(receiverRti->disconnect());
  } catch (...) {
    clientError = std::current_exception();
    if (receiverJoined) {
      try { receiverRti->resignFederationExecution(NO_ACTION); } catch (...) {}
    }
    if (senderJoined) {
      try { senderRti->resignFederationExecution(NO_ACTION); } catch (...) {}
    }
    try { senderRti->disconnect(); } catch (...) {}
    try { receiverRti->disconnect(); } catch (...) {}
  }
  listener.reset();
  if (server.joinable()) server.join();
  if (serverError) {
    try {
      std::rethrow_exception(serverError);
    } catch (std::exception const& error) {
      FAIL("Process FQR-arrival fixture failed: " << error.what());
    }
  }
  if (clientError) std::rethrow_exception(clientError);
  REQUIRE_FALSE(senderJoined);
  REQUIRE_FALSE(receiverJoined);
}

#endif
