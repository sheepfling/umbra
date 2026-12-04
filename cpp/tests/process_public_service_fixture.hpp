#pragma once

#include "internal/federation/process_transport_session.hpp"

#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace umbra::test {

// A choreographed multi-session fixture must finish the reporting handshake on
// the failing session before switching to the next client's public request.
inline void serveProcessExceptionReport(
    detail::ProcessTransportSession& session,
    detail::ProcessTransportServiceDispatcher::Handler const& serviceHandler) {
  if (!detail::ProcessTransportServiceDispatcher::serveOne(
          session, [&](detail::TransportServiceMessage const& request) {
            if (request.operation !=
                detail::TransportServiceOperation::report_service_exception) {
              throw std::runtime_error(
                  "The public-service fixture expected an exception report.");
            }
            auto response = serviceHandler(request);
            if (response.status != detail::TransportServiceStatus::ok) {
              throw std::runtime_error(
                  "The public-service fixture rejected an exception report.");
            }
            return response;
          })) {
    throw std::runtime_error(
        "The public-service fixture lost an exception report.");
  }
}

// Public C++ services can report an exception through a separate, synchronous
// private request. Fixed-order service fixtures must acknowledge those reports
// without counting them as, or weakening assertions on, the next public service.
// The actual service handler still validates the report and applies its switch.
inline bool servePrimaryProcessRequest(
    detail::ProcessTransportSession& session,
    detail::ProcessTransportServiceDispatcher::Handler const& serviceHandler,
    detail::ProcessTransportServiceDispatcher::Handler const& primaryHandler) {
  for (;;) {
    bool primaryServed = false;
    bool terminateSessionReceived = false;
    if (!detail::ProcessTransportServiceDispatcher::serveOne(
            session, [&](detail::TransportServiceMessage const& request) {
              if (request.operation ==
                  detail::TransportServiceOperation::report_service_exception) {
                auto response = serviceHandler(request);
                if (response.status != detail::TransportServiceStatus::ok) {
                  throw std::runtime_error(
                      "The public-service fixture rejected an exception report.");
                }
                return response;
              }
              primaryServed = true;
              return primaryHandler(request);
            },
            &terminateSessionReceived)) {
      if (terminateSessionReceived && !session.sendCloseAcknowledgement()) {
        throw std::runtime_error(
            "The public-service fixture could not acknowledge session termination.");
      }
      return false;
    }
    if (primaryServed) {
      return true;
    }
  }
}

// Some successful public services send a separate file/MOM report before
// returning their result. Fixed-order fixtures can service either successful
// report form without counting it as another primary operation.
inline bool servePrimaryProcessRequestWithSuccessfulInvocationReports(
    detail::ProcessTransportSession& session,
    detail::ProcessTransportServiceDispatcher::Handler const& serviceHandler,
    detail::ProcessTransportServiceDispatcher::Handler const& primaryHandler,
    std::optional<detail::TransportServiceOperation> expectedPrimaryOperation =
        std::nullopt) {
  for (;;) {
    bool primaryServed = false;
    bool terminateSessionReceived = false;
    if (!detail::ProcessTransportServiceDispatcher::serveOne(
            session, [&](detail::TransportServiceMessage const& request) {
              bool const isExpectedPrimary = expectedPrimaryOperation &&
                  request.operation == *expectedPrimaryOperation;
              if (!isExpectedPrimary && (request.operation ==
                      detail::TransportServiceOperation::report_service_exception ||
                  request.operation == detail::TransportServiceOperation::
                                           report_successful_service_invocation ||
                  request.operation == detail::TransportServiceOperation::
                                           report_successful_void_service_invocation)) {
                auto response = serviceHandler(request);
                if (response.status != detail::TransportServiceStatus::ok) {
                  throw std::runtime_error(
                      "The public-service fixture rejected a service report.");
                }
                return response;
              }
              primaryServed = true;
              return primaryHandler(request);
            },
            &terminateSessionReceived)) {
      if (terminateSessionReceived && !session.sendCloseAcknowledgement()) {
        throw std::runtime_error(
            "The public-service fixture could not acknowledge session termination.");
      }
      return false;
    }
    if (primaryServed) {
      return true;
    }
  }
}

inline bool servePrimaryProcessRequest(
    detail::ProcessTransportSession& session,
    detail::ProcessTransportServiceDispatcher::Handler const& serviceHandler) {
  return servePrimaryProcessRequest(session, serviceHandler, serviceHandler);
}

inline void serveProcessSessionTermination(
    detail::ProcessTransportSession& session,
    detail::ProcessTransportServiceDispatcher::Handler const& serviceHandler,
    char const* description) {
  bool terminateSessionReceived = false;
  while (detail::ProcessTransportServiceDispatcher::serveOne(
      session, serviceHandler, &terminateSessionReceived)) {
  }
  if (!terminateSessionReceived || !session.sendCloseAcknowledgement()) {
    throw std::runtime_error(description);
  }
}

template <typename Options, typename FederationDefinition>
void configureProcessFomPreparation(
    Options& options,
    FederationDefinition const& definition) {
  options.createFomPreparation = [definition](
          std::vector<std::wstring> const& fomModules,
          std::optional<std::wstring> const& mimModule,
          std::wstring const&) -> std::optional<FederationDefinition> {
    // This fixture returns a precomposed server-owned definition. A caller may
    // still identify an explicit MIM input; it is represented by the returned
    // definition rather than loaded by this transport test helper.
    if (fomModules.empty() || (mimModule && mimModule->empty())) {
      return std::nullopt;
    }
    return definition;
  };
}

template <
    typename Service,
    typename Registry,
    typename FederationDefinition,
    typename Options>
Service makePreparedProcessFederationService(
    Registry& registry,
    FederationDefinition definition,
    Options options) {
  configureProcessFomPreparation(options, definition);
  return Service(registry, std::move(definition), std::move(options));
}

template <typename ServeExpected>
inline void serveExpectedFailedInvocationReport(
    ServeExpected& serveExpected,
    detail::TransportServiceOperation operation,
    char const* description) {
  serveExpected(operation, description);
  serveExpected(
      detail::TransportServiceOperation::report_failed_service_invocation,
      "The public-service fixture lost a failed service report.");
}

template <typename ServeExpected, typename Session, typename Handler>
inline void serveExpectedFailedInvocationReport(
    ServeExpected& serveExpected,
    Session& session,
    Handler& handler,
    detail::TransportServiceOperation operation,
    char const* description) {
  serveExpected(session, handler, operation, description);
  serveExpected(
      session, handler,
      detail::TransportServiceOperation::report_failed_service_invocation,
      "The public-service fixture lost a failed service report.");
}

template <typename ServeExpected, typename Session, typename Handler>
inline void serveExpectedSuccessfulVoidInvocationReport(
    ServeExpected& serveExpected,
    Session& session,
    Handler& handler) {
  serveExpected(
      session, handler,
      detail::TransportServiceOperation::report_successful_void_service_invocation,
      "The public-service fixture lost a successful void service report.");
}

template <typename Session, typename Handler>
inline void serveExpectedSuccessfulServiceInvocationReport(
    Session& session,
    Handler const& serviceHandler) {
  bool reportReceived = false;
  if (!detail::ProcessTransportServiceDispatcher::serveOne(
          session,
          [&](detail::TransportServiceMessage const& request) {
            if (request.operation != detail::TransportServiceOperation::
                                         report_successful_service_invocation) {
              throw std::runtime_error(
                  "The public-service fixture expected a successful service report.");
            }
            auto response = serviceHandler(request);
            if (response.status != detail::TransportServiceStatus::ok) {
              throw std::runtime_error(
                  "The public-service fixture rejected a successful service report.");
            }
            reportReceived = true;
            return response;
          }) ||
      !reportReceived) {
    throw std::runtime_error(
        "The public-service fixture lost a successful service report.");
  }
}

}  // namespace umbra::test
