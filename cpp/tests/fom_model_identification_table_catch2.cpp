#include <catch2/catch_test_macros.hpp>

#include <libxml/parser.h>
#include <libxml/tree.h>

#include <filesystem>
#include <memory>
#include <string>
#include <string_view>

#ifndef UMBRA_SOURCE_DIRECTORY
#error "UMBRA_SOURCE_DIRECTORY must be defined for FOM model-identification tests."
#endif

namespace {

struct XmlDocDeleter final {
  void operator()(xmlDoc* document) const noexcept {
    if (document != nullptr) {
      xmlFreeDoc(document);
    }
  }
};

struct XmlCharDeleter final {
  void operator()(xmlChar* value) const noexcept {
    if (value != nullptr) {
      xmlFree(value);
    }
  }
};

using XmlDocument = std::unique_ptr<xmlDoc, XmlDocDeleter>;
using XmlString = std::unique_ptr<xmlChar, XmlCharDeleter>;

xmlNode* childNamed(xmlNode* parent, char const* name) {
  for (xmlNode* child = parent == nullptr ? nullptr : parent->children;
       child != nullptr;
       child = child->next) {
    if (child->type == XML_ELEMENT_NODE &&
        xmlStrEqual(child->name, BAD_CAST name) != 0 &&
        ((parent->ns == nullptr && child->ns == nullptr) ||
         (parent->ns != nullptr && child->ns != nullptr &&
          xmlStrEqual(parent->ns->href, child->ns->href) != 0))) {
      return child;
    }
  }
  return nullptr;
}

std::string nodeContent(xmlNode* node) {
  XmlString content{xmlNodeGetContent(node)};
  if (content == nullptr) {
    return {};
  }
  std::string value{reinterpret_cast<char const*>(content.get())};
  auto const first = value.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) {
    return {};
  }
  auto const last = value.find_last_not_of(" \t\r\n");
  return value.substr(first, last - first + 1U);
}

std::string propertyValue(xmlNode* node, char const* name) {
  XmlString value{xmlGetProp(node, BAD_CAST name)};
  return value == nullptr
             ? std::string{}
             : std::string{reinterpret_cast<char const*>(value.get())};
}

std::filesystem::path modelIdentificationFixture(std::string_view relativePath) {
  return std::filesystem::path{UMBRA_SOURCE_DIRECTORY} / std::string{relativePath};
}

void requireNonemptyChild(xmlNode* parent, char const* name) {
  INFO("Model Identification entry: " << name);
  xmlNode* const child = childNamed(parent, name);
  REQUIRE(child != nullptr);
  REQUIRE_FALSE(nodeContent(child).empty());
}

void requireIdentificationTable(std::filesystem::path const& path) {
  INFO("FOM: " << path.string());
  XmlDocument const document{
      xmlReadFile(path.string().c_str(), nullptr,
                  XML_PARSE_NONET | XML_PARSE_NOBLANKS | XML_PARSE_NOERROR |
                      XML_PARSE_NOWARNING)};
  REQUIRE(document != nullptr);

  xmlNode* const root = xmlDocGetRootElement(document.get());
  REQUIRE(root != nullptr);
  REQUIRE(xmlStrEqual(root->name, BAD_CAST "objectModel") != 0);
  REQUIRE(root->ns != nullptr);
  REQUIRE(xmlStrEqual(root->ns->href, BAD_CAST "http://standards.ieee.org/IEEE1516-2025") != 0);

  xmlNode* const identification = childNamed(root, "modelIdentification");
  REQUIRE(identification != nullptr);

  constexpr char const* tableEntries[] = {
      "name", "type", "version", "modificationDate", "securityClassification",
      "copyright", "releaseRestriction", "purpose", "applicationDomain", "description",
      "useLimitation", "useHistory", "keyword", "poc", "reference", "other",
  };
  for (char const* entry : tableEntries) {
    requireNonemptyChild(identification, entry);
  }

  xmlNode* const keyword = childNamed(identification, "keyword");
  REQUIRE(keyword != nullptr);
  requireNonemptyChild(keyword, "taxonomy");
  requireNonemptyChild(keyword, "keywordValue");

  xmlNode* const pointOfContact = childNamed(identification, "poc");
  REQUIRE(pointOfContact != nullptr);
  for (char const* entry : {"pocType", "pocName", "pocOrg", "pocTelephone", "pocEmail"}) {
    requireNonemptyChild(pointOfContact, entry);
  }

  xmlNode* const reference = childNamed(identification, "reference");
  REQUIRE(reference != nullptr);
  requireNonemptyChild(reference, "type");
  requireNonemptyChild(reference, "identification");

  xmlNode* const glyph = childNamed(identification, "glyph");
  REQUIRE(glyph != nullptr);
  REQUIRE_FALSE(propertyValue(glyph, "href").empty());
  REQUIRE_FALSE(propertyValue(glyph, "alt").empty());
}

}  // namespace

TEST_CASE(
    "Positive FOM fixtures retain their Model Identification entries",
    "[unit][internal][fom-fixture][no-normative-mapping]") {
  SECTION("the C++ TCK fixture submitted through public Create") {
    requireIdentificationTable(modelIdentificationFixture(
        "packages/hla-rti-cpp-tck/fom/model-identification-name-valid-tck.xml"));
  }

  SECTION("the pinned 2025 Restaurant FOM example") {
    requireIdentificationTable(modelIdentificationFixture(
        "third_party/ieee1516.2-2025/resources/examples/RestaurantFOMmodule-2025.xml"));
  }
}
