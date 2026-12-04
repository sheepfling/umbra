#include "tck_language_api_transparency.hpp"

#include "tck_harness.hpp"

#include <string>
#include <vector>

namespace hla_rti_cpp_tck::detail {
namespace {

std::vector<std::uint8_t> bytes(std::string const& text) {
  std::vector<std::uint8_t> result;
  result.reserve(text.size());
  for (char character : text) {
    result.push_back(static_cast<std::uint8_t>(character));
  }
  return result;
}

std::string encodeHex(std::vector<std::uint8_t> const& value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string encoded;
  encoded.reserve(value.size() * 2U);
  for (auto const byte : value) {
    encoded.push_back(digits[(byte >> 4U) & 0x0fU]);
    encoded.push_back(digits[byte & 0x0fU]);
  }
  return encoded;
}

int hexDigit(char value) {
  if (value >= '0' && value <= '9') {
    return value - '0';
  }
  if (value >= 'a' && value <= 'f') {
    return value - 'a' + 10;
  }
  if (value >= 'A' && value <= 'F') {
    return value - 'A' + 10;
  }
  return -1;
}

std::vector<std::uint8_t> decodeHex(std::string const& encoded) {
  require(
      encoded.size() % 2U == 0U,
      "Java API peer returned an odd-length handle encoding");
  std::vector<std::uint8_t> decoded;
  decoded.reserve(encoded.size() / 2U);
  for (std::size_t index = 0; index < encoded.size(); index += 2U) {
    auto const high = hexDigit(encoded[index]);
    auto const low = hexDigit(encoded[index + 1U]);
    require(
        high >= 0 && low >= 0,
        "Java API peer returned a non-hexadecimal handle encoding");
    decoded.push_back(static_cast<std::uint8_t>((high << 4) | low));
  }
  return decoded;
}

}  // namespace

void scenarioLanguageApiTransparency(
    Options const& options,
    rti::CallbackModel callbackModel) {
  auto const federation = federationName(options, "language-api-transparency");
  Session cppPeer(options, callbackModel, "language-transparency-cpp-peer");
  cppPeer.connect();
  cppPeer.join(
      L"cpp-tck-language-peer", options.federateType, federation);

  auto const interaction =
      cppPeer.rtiAmbassador().getInteractionClassHandle(
          options.interactionClassName);
  auto const parameter = cppPeer.rtiAmbassador().getParameterHandle(
      interaction, options.parameterName);
  auto const javaPeer = cppPeer.rtiAmbassador().getFederateHandle(
      L"java-tck-language-peer");
  auto const cppPeerHandle = cppPeer.rtiAmbassador().getFederateHandle(
      L"cpp-tck-language-peer");
  require(
      interaction.isValid() && parameter.isValid() && javaPeer.isValid() &&
          cppPeerHandle.isValid() &&
          cppPeer.rtiAmbassador().getInteractionClassName(interaction) ==
              options.interactionClassName &&
          cppPeer.rtiAmbassador().getParameterName(interaction, parameter) ==
              options.parameterName &&
          cppPeer.rtiAmbassador().getFederateName(javaPeer) ==
              L"java-tck-language-peer",
      "Java API peer did not resolve through the C++ API's standard federation lookups");

  auto const cppPeerEncoding = copyBytes(cppPeerHandle.encode());
  auto const javaPeerEncoding = copyBytes(javaPeer.encode());
  require(
      !cppPeerEncoding.empty() && !javaPeerEncoding.empty(),
      "The C++ API returned an empty encoding for a valid federate handle");

  cppPeer.rtiAmbassador().publishInteractionClass(interaction);
  cppPeer.rtiAmbassador().subscribeInteractionClass(interaction, true);

  std::string const model =
      callbackModel == rti::HLA_EVOKED ? "HLA_EVOKED" : "HLA_IMMEDIATE";
  std::string const request =
      "CPP-TO-JAVA:" + model + "|" + encodeHex(cppPeerEncoding) + "|" +
      encodeHex(javaPeerEncoding);
  std::string const requestTag = "cpp-tag:" + model;
  auto const requestBytes = bytes(request);
  auto const requestTagBytes = bytes(requestTag);
  rti::ParameterHandleValueMap parameters;
  parameters.emplace(
      parameter,
      rti::VariableLengthData(requestBytes.data(), requestBytes.size()));
  cppPeer.rtiAmbassador().sendInteraction(
      interaction,
      parameters,
      rti::VariableLengthData(requestTagBytes.data(), requestTagBytes.size()));

  waitFor(
      cppPeer,
      [&] { return cppPeer.recorder().interactions().size() == 1U; },
      options,
      "Java-to-C++ response in the mixed-language federation");
  auto const received = cppPeer.recorder().interactions();
  auto const expectedResponseTag = bytes("java-tag:" + model);
  require(
      received.size() == 1U && received.front().interaction == interaction &&
          received.front().parameters.size() == 1U &&
          received.front().parameters.count(parameter) == 1U &&
          received.front().tag == expectedResponseTag &&
          received.front().producer == javaPeer &&
          cppPeer.rtiAmbassador().getFederateName(received.front().producer) ==
              L"java-tck-language-peer",
      "Java API reply or its federate identity did not round-trip through the C++ API");

  auto const responseBytes =
      copyBytes(received.front().parameters.at(parameter));
  std::string const response(responseBytes.begin(), responseBytes.end());
  auto const firstSeparator = response.find('|');
  auto const secondSeparator = firstSeparator == std::string::npos
      ? std::string::npos
      : response.find('|', firstSeparator + 1U);
  auto const responsePrefix = "JAVA-TO-CPP:" + model;
  require(
      firstSeparator != std::string::npos &&
          secondSeparator != std::string::npos &&
          response.substr(0U, firstSeparator) == responsePrefix,
      "Java API peer returned a malformed handle-equality response");

  auto const encodedJavaPeer = decodeHex(response.substr(
      firstSeparator + 1U, secondSeparator - firstSeparator - 1U));
  auto const encodedCppPeer = decodeHex(response.substr(secondSeparator + 1U));
  require(
      !encodedJavaPeer.empty() && !encodedCppPeer.empty(),
      "Java API peer returned an empty encoded federate handle");
  rti::VariableLengthData const javaPeerValue(
      encodedJavaPeer.data(), encodedJavaPeer.size());
  rti::VariableLengthData const cppPeerValue(
      encodedCppPeer.data(), encodedCppPeer.size());
  auto const decodedJavaPeer =
      cppPeer.rtiAmbassador().decodeFederateHandle(javaPeerValue);
  auto const decodedCppPeer =
      cppPeer.rtiAmbassador().decodeFederateHandle(cppPeerValue);
  require(
      decodedJavaPeer == javaPeer && decodedCppPeer == cppPeerHandle,
      "FederateHandle equality did not survive Java-to-C++ encoding round trips");

  cppPeer.rtiAmbassador().unsubscribeInteractionClass(interaction);
  cppPeer.rtiAmbassador().unpublishInteractionClass(interaction);
  cppPeer.resign(rti::NO_ACTION);
  cppPeer.disconnect();
}

}  // namespace hla_rti_cpp_tck::detail
