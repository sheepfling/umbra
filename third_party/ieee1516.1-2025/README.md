# IEEE 1516.1-2025 C++ API and protocol sources

This directory contains the unmodified `RTI/` header tree from the official
HLA-4 C++ API distribution. It is a build dependency for Umbra's native 2025
API adapter, not an Umbra-authored API substitute.

The `protobuf/` subdirectory contains the three unmodified Federate Protocol
definition files from the same official 2025 API archive. These are normative
protocol source inputs, not generated C++ bindings; Umbra does not currently
compile them and this import adds no `protoc` or Protobuf runtime dependency.
Their source paths and SHA-256 digests are recorded in
[`protobuf/manifest.json`](protobuf/manifest.json).

Use [manifest.json](manifest.json) and
[header-digests.json](header-digests.json) to refresh and verify this tree:

```powershell
python tools/verify_ieee_headers.py
python tools/verify_ieee_headers.py --include-root <installed-prefix>/include
python tools/verify_ieee_headers.py --archive-root <1516_downloads-directory>
python tools/verify_ieee_protocol_definitions.py
python tools/verify_ieee_protocol_definitions.py --archive-root <1516_downloads-directory>
```

The optional archive check verifies the outer and nested upstream ZIP hashes,
then checks the nested C++ header file set and hashes against the pinned digest
manifest. The installed-package smoke runs the include-root check automatically;
it examines only `include/RTI/`, leaving other dependencies and the separate
2010 API boundary untouched.

Do not hand-edit files under `include/RTI/` or `protobuf/`; update them as one
reviewed upstream import and retain their IEEE notices.

The imported archive states the required attribution, reproduced in
[NOTICE](NOTICE). See the Requirements Lab lock for the semantic-contract
revision separately; the API headers, protocol definitions, and semantic
corpus are related but independently versioned inputs.
