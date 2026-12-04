#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <thread>
#include <utility>

#ifndef UMBRA_SOURCE_DIRECTORY
#error "UMBRA_SOURCE_DIRECTORY must be defined for Restaurant FOM test fixtures."
#endif

namespace umbra::test::fom_fixture {

inline std::filesystem::path officialRestaurant2025ModulePath() {
  return std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "third_party" /
      "ieee1516.2-2025" / "resources" / "examples" /
      "RestaurantFOMmodule-2025.xml";
}

class ScopedRestaurant2025FomModule final {
 public:
  explicit ScopedRestaurant2025FomModule(std::filesystem::path path)
      : path_(std::move(path)) {}

  ScopedRestaurant2025FomModule(ScopedRestaurant2025FomModule const&) = delete;
  ScopedRestaurant2025FomModule& operator=(
      ScopedRestaurant2025FomModule const&) = delete;

  ~ScopedRestaurant2025FomModule() {
    std::error_code ignored;
    std::filesystem::remove(path_, ignored);
    ignored.clear();
    std::filesystem::remove(path_.parent_path(), ignored);
  }

  [[nodiscard]] std::filesystem::path const& path() const noexcept {
    return path_;
  }

 private:
  std::filesystem::path path_;
};

inline std::filesystem::path restaurant2025ModuleWithNaCapabilities() {
  static auto const fixture = [] {
    auto const source = officialRestaurant2025ModulePath();
    std::ifstream input(source, std::ios::binary);
    if (!input) {
      throw std::runtime_error(
          "Unable to read the pinned Restaurant FOM module test source.");
    }
    std::string fomText{
        std::istreambuf_iterator<char>(input),
        std::istreambuf_iterator<char>()};

    auto replaceCapabilities = [&](std::string_view oldValue,
                                   std::size_t expectedCount) {
      constexpr std::string_view newValue = "<capability>NA</capability>";
      std::size_t count = 0U;
      std::size_t position = 0U;
      while ((position = fomText.find(oldValue, position)) != std::string::npos) {
        fomText.replace(position, oldValue.size(), newValue);
        position += newValue.size();
        ++count;
      }
      if (count != expectedCount) {
        throw std::runtime_error(
            "The pinned Restaurant FOM module synchronization-capability "
            "fixture changed unexpectedly.");
      }
    };
    replaceCapabilities("<capability>Achieve</capability>", 3U);
    replaceCapabilities("<capability>RegisterAchieve</capability>", 1U);

    static std::atomic_uint64_t nextDirectory{0U};
    auto const ticks = static_cast<std::uint64_t>(
        std::chrono::steady_clock::now().time_since_epoch().count());
    auto const thread = static_cast<std::uint64_t>(
        std::hash<std::thread::id>{}(std::this_thread::get_id()));
    auto const processRun = ticks ^ (thread + (ticks << 6U) + (ticks >> 2U));
    auto const tempRoot = std::filesystem::temp_directory_path();
    std::filesystem::path modulePath;
    for (std::size_t attempt = 0U; attempt != 1024U; ++attempt) {
      auto const directory = tempRoot /
          ("umbra-restaurant-fom-na-" + std::to_string(processRun) + "-" +
           std::to_string(++nextDirectory) + "-" + std::to_string(attempt));
      std::error_code error;
      if (std::filesystem::create_directory(directory, error)) {
        modulePath = directory / "RestaurantFOMmodule-2025.xml";
        break;
      }
      if (error && error != std::errc::file_exists) {
        throw std::filesystem::filesystem_error(
            "Unable to reserve a temporary Restaurant FOM module directory",
            directory,
            error);
      }
    }
    if (modulePath.empty()) {
      throw std::runtime_error(
          "Unable to reserve a temporary Restaurant FOM module path.");
    }

    auto ownedFixture =
        std::make_unique<ScopedRestaurant2025FomModule>(modulePath);
    std::ofstream output(modulePath, std::ios::binary | std::ios::trunc);
    if (!output) {
      throw std::runtime_error(
          "Unable to write the standards-consistent Restaurant FOM test copy.");
    }
    output << fomText;
    if (!output.good()) {
      throw std::runtime_error(
          "Unable to finish writing the Restaurant FOM test copy.");
    }
    return ownedFixture;
  }();
  return fixture->path();
}

}  // namespace umbra::test::fom_fixture
