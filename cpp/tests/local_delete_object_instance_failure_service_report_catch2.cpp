#include <catch2/catch_test_macros.hpp>

#include "internal/fom/hla_names.hpp"
#include "hla_test_names.hpp"
#include "restaurant_fom_test_fixture.hpp"

#include <RTI/NullFederateAmbassador.h>
#include <RTI/RTI1516.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#include <umbra/embedded_profile_configuration.hpp>

#ifndef UMBRA_SOURCE_DIRECTORY
#error "The failed Local Delete Object Instance service-report test requires the Umbra source directory."
#endif

namespace {

namespace standard_hla = umbra::detail::hla::wide;
namespace fixture_hla = umbra::test::hla::wide;

using rti1516_2025::AttributeHandleSet;
using rti1516_2025::HLA_EVOKED;
using rti1516_2025::ObjectClassHandle;
using rti1516_2025::ObjectInstanceHandle;
using rti1516_2025::RTIambassador;
using rti1516_2025::RTIambassadorFactory;
using rti1516_2025::VariableLengthData;

class ScopedTemporaryDirectory final {
 public:
  explicit ScopedTemporaryDirectory(std::filesystem::path path)
      : path_(std::move(path)) {}
  ScopedTemporaryDirectory(ScopedTemporaryDirectory const&) = delete;
  ScopedTemporaryDirectory& operator=(ScopedTemporaryDirectory const&) = delete;
  ~ScopedTemporaryDirectory() {
    std::error_code ignored;
    std::filesystem::remove_all(path_, ignored);
  }

  [[nodiscard]] std::filesystem::path const& path() const noexcept {
    return path_;
  }

 private:
  std::filesystem::path path_;
};

ScopedTemporaryDirectory temporaryServiceReportDirectory() {
  static std::atomic_uint64_t counter{0U};
  auto const parent = std::filesystem::temp_directory_path();
  for (std::size_t attempt = 0U; attempt != 1024U; ++attempt) {
    auto const path = parent /
        ("umbra-local-delete-failure-report-" + std::to_string(++counter) +
         "-" + std::to_string(attempt));
    std::error_code error;
    if (std::filesystem::create_directory(path, error)) {
      return ScopedTemporaryDirectory(path);
    }
    if (error && error != std::errc::file_exists) {
      throw std::filesystem::filesystem_error(
          "Unable to reserve temporary service-report directory", path, error);
    }
  }
  throw std::runtime_error(
      "Unable to reserve a unique temporary service-report directory.");
}

[[nodiscard]] rti1516_2025::RtiConfiguration
configurationForServiceReportDirectory(std::filesystem::path const& directory) {
  return umbra::embedded::makeEmbeddedRtiConfiguration(
      umbra::embedded::ServiceReportConfiguration{directory});
}

std::vector<std::filesystem::path> serviceReportFiles(
    std::filesystem::path const& directory) {
  std::vector<std::filesystem::path> files;
  for (auto const& entry : std::filesystem::directory_iterator(directory)) {
    if (entry.is_regular_file()) {
      files.push_back(entry.path());
    }
  }
  std::sort(files.begin(), files.end());
  return files;
}

std::string readTextFile(std::filesystem::path const& path) {
  std::ifstream input(path, std::ios::binary);
  REQUIRE(input.good());
  return {
      std::istreambuf_iterator<char>(input),
      std::istreambuf_iterator<char>()};
}

std::wstring nextFederationName() {
  static std::atomic_uint64_t sequence{0U};
  return L"local-delete-object-instance-failure-report-" +
      std::to_wstring(sequence.fetch_add(1U, std::memory_order_relaxed));
}

std::unique_ptr<RTIambassador> makeRti() {
  RTIambassadorFactory factory;
  return factory.createRTIambassador();
}

std::string ascii(std::wstring const& value) {
  std::string result;
  result.reserve(value.size());
  for (wchar_t const character : value) {
    REQUIRE(character >= L' ');
    REQUIRE(character <= L'~');
    result.push_back(static_cast<char>(character));
  }
  return result;
}

class ReportingFederateAmbassador final
    : public rti1516_2025::NullFederateAmbassador {
 public:
  void discoverObjectInstance(
      ObjectInstanceHandle const& objectInstance,
      ObjectClassHandle const& objectClass,
      std::wstring const& objectInstanceName,
      rti1516_2025::FederateHandle const& producingFederate) override {
    static_cast<void>(objectClass);
    static_cast<void>(objectInstanceName);
    static_cast<void>(producingFederate);
    discoveredObjects.push_back(objectInstance);
  }

  std::vector<ObjectInstanceHandle> discoveredObjects;
};

}  // namespace

TEST_CASE(
    "Embedded service reporting records failed local-delete object-instance invocations",
    "[integration][development-profile][federation-management][object-management]"
    "[mom][service-report-file][service-reporting][service-failure]"
    "[local-delete-failure][lane.local-delete-failure]"
    "[rti.service.local-delete-failure-matrix]") {
  using TestFederateAmbassador = rti1516_2025::NullFederateAmbassador;
  TestFederateAmbassador ownerReports;
  ReportingFederateAmbassador requesterReports;
  auto owner = makeRti();
  auto requester = makeRti();
  auto const federationName = nextFederationName();
  auto const restaurantFom =
      umbra::test::fom_fixture::restaurant2025ModuleWithNaCapabilities()
          .wstring();
  auto const switchFom =
      (std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "cpp" / "tests" / "data" /
       "switch-support-enabled-fom.xml")
          .wstring();
  auto directory = temporaryServiceReportDirectory();
  auto configuration = configurationForServiceReportDirectory(directory.path());
  configuration.withRtiAddress(L"in-process");

  REQUIRE_NOTHROW(owner->connect(ownerReports, HLA_EVOKED));
  REQUIRE_NOTHROW(requester->connect(requesterReports, HLA_EVOKED, configuration));
  try {
    owner->createFederationExecution(
        federationName,
        std::vector<std::wstring>{restaurantFom, switchFom},
        standard_hla::mom::integer64_time);
  } catch (rti1516_2025::Exception const& error) {
    auto const name = error.name();
    auto const message = error.what();
    FAIL("RTI exception " + std::string(name.begin(), name.end()) + ": " +
         std::string(message.begin(), message.end()));
  }
  REQUIRE_NOTHROW(owner->joinFederationExecution(
      L"local-delete-failure-owner", L"owner", federationName));
  REQUIRE_NOTHROW(requester->joinFederationExecution(
      L"local-delete-failure-requester", L"requester", federationName));

  auto const files = serviceReportFiles(directory.path());
  REQUIRE(files.size() == 1U);
  auto const reportFile = files.front();
  auto const initialText = readTextFile(reportFile);

  REQUIRE_NOTHROW(requester->setServiceReportingSwitch(false));
  REQUIRE_NOTHROW(requester->setSendServiceReportsToFileSwitch(false));
  auto const server = owner->getObjectClassHandle(
      fixture_hla::fom::employee_server);
  auto const efficiency = owner->getAttributeHandle(
      server,
      fixture_hla::fixture::efficiency);
  REQUIRE(server.isValid());
  REQUIRE(efficiency.isValid());
  AttributeHandleSet const attributes{efficiency};
  REQUIRE_NOTHROW(owner->publishObjectClassAttributes(server, attributes));
  REQUIRE_NOTHROW(requester->subscribeObjectClassAttributes(server, attributes));
  auto const objectInstance = owner->registerObjectInstance(server);
  REQUIRE_FALSE(requester->evokeMultipleCallbacks(0.0, 0.0));
  REQUIRE(requesterReports.discoveredObjects.size() == 1U);
  REQUIRE(requester->getKnownObjectClassHandle(objectInstance) == server);

  REQUIRE_NOTHROW(requester->setServiceReportingSwitch(true));
  REQUIRE_NOTHROW(requester->setSendServiceReportsToFileSwitch(true));

  auto const reportRecord = [](std::uint32_t serial,
                               std::string const& service,
                               std::string const& objectValue,
                               bool success,
                               std::string const& exception) {
    return std::string{"{\"HLAserialNumber\":"} + std::to_string(serial) +
        R"(,"HLAreturnedArgument":[null],"HLAservice":")" + service +
        R"(","HLAsuppliedArguments":[{"HLAargumentType":37,"HLAargumentName":"Object instance designator","HLAargumentValue":")" +
        objectValue + R"("}],"HLAsuccessIndicator":)" +
        (success ? "true" : "false") + R"(,"HLAexception":)" +
        (exception.empty() ? std::string{"null"}
                           : (std::string{"\""} + exception + "\"")) +
        "}";
  };
  auto const invalidObjectValue = ascii(ObjectInstanceHandle{}.toString());
  auto const validObjectValue = ascii(objectInstance.toString());
  auto const failedUnknown = reportRecord(
      0U,
      "LocalDeleteObjectInstance",
      invalidObjectValue,
      false,
      "ObjectInstanceNotKnown: Local Delete Object Instance requires a known ObjectInstanceHandle.");
  REQUIRE_THROWS_AS(
      requester->localDeleteObjectInstance(ObjectInstanceHandle{}),
      rti1516_2025::ObjectInstanceNotKnown);
  REQUIRE(readTextFile(reportFile) == initialText + failedUnknown);

  auto const successfulDelete = reportRecord(
      1U,
      "LocalDeleteObjectInstance",
      validObjectValue,
      true,
      {});
  REQUIRE_NOTHROW(requester->localDeleteObjectInstance(objectInstance));
  REQUIRE(readTextFile(reportFile) == initialText + failedUnknown + successfulDelete);

  auto const failedDeleted = reportRecord(
      2U,
      "LocalDeleteObjectInstance",
      validObjectValue,
      false,
      "ObjectInstanceNotKnown: The supplied ObjectInstanceHandle is not known to this federate.");
  REQUIRE_THROWS_AS(
      requester->localDeleteObjectInstance(objectInstance),
      rti1516_2025::ObjectInstanceNotKnown);
  REQUIRE(readTextFile(reportFile) ==
          initialText + failedUnknown + successfulDelete + failedDeleted);

  REQUIRE_NOTHROW(requester->setServiceReportingSwitch(false));
  REQUIRE_NOTHROW(requester->setSendServiceReportsToFileSwitch(false));
  REQUIRE_NOTHROW(owner->resignFederationExecution(
      rti1516_2025::CANCEL_THEN_DELETE_THEN_DIVEST));
  REQUIRE_NOTHROW(requester->resignFederationExecution(rti1516_2025::NO_ACTION));
  REQUIRE_NOTHROW(owner->destroyFederationExecution(federationName));
  REQUIRE_NOTHROW(owner->disconnect());
  REQUIRE_NOTHROW(requester->disconnect());
}
