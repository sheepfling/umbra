#pragma once

#include "ieee1516_2025_federation_management_test_support.hpp"
#include "restaurant_fom_test_fixture.hpp"

namespace {
std::wstring nextFederationName() {
  static std::atomic_uint64_t sequence{0U};
  return L"connection-loss-cancel-delete-divest-" +
      std::to_wstring(sequence.fetch_add(1U, std::memory_order_relaxed));
}

std::filesystem::path resourcePath(std::filesystem::path const& relativePath) {
  if (relativePath ==
      std::filesystem::path("examples/RestaurantFOMmodule-2025.xml")) {
    return umbra::test::fom_fixture::restaurant2025ModuleWithNaCapabilities();
  }
  return std::filesystem::path(UMBRA_SOURCE_DIRECTORY) / "third_party" /
      "ieee1516.2-2025" / "resources" / relativePath;
}
}  // namespace
