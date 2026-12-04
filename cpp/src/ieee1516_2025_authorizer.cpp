#include <RTI/auth/AuthorizerFactory.h>
#include <RTI/libauth/AuthorizerFactoryFactory.h>

#include <memory>
#include <string>
#include <utility>

#include "internal/runtime/authorizer_factory_provider.hpp"

namespace rti1516_2025 {

std::unique_ptr<AuthorizerFactory> AuthorizerFactoryFactory::getAuthorizerFactory(
    std::wstring const& authorizerName) {
  return umbra::detail::resolveAuthorizerFactoryForServiceName(authorizerName);
}

}  // namespace rti1516_2025
