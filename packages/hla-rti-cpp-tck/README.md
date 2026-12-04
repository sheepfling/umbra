# Portable C++ HLA TCK

`hla-rti-cpp-tck` is a vendor-neutral IEEE 1516.1-2025 C++ test executable.
The reusable source includes only the official `RTI` headers and the C++
standard library. It does not include a provider transport, private provider
headers, a provider test fixture, or a test framework.
The test logic calls services through `RTIambassador` and receives them through
a direct `FederateAmbassador` implementation; the standard factory and
configuration types are used only to construct and configure that boundary.
The cross-platform runner is `tools/run_cpp_tck.py`; it invokes CMake and CTest
with direct argument lists and does not require a shell, a private registry, or
provider-specific glue.

The provider adapter supplies the official API include directory, provider
libraries, compile definitions, and link options at configure time. The
reusable target has no provider include-directory input and no provider-specific
setting embedded in its source.

Three federation-MOM pairs passed against the installed package in both
callback models (12 executions): conditional federate roster updates, FOM
module designator updates after create/join, and federation content reports.
They use the IEEE 1516.2-2025 standard MIM. Focused C++ evidence validation and
Java catalog/source validation passed. Java parity IDs are
`java-tck.federation-mom-federates-in-federation`,
`java-tck.federation-mom-fom-module-designator-list`, and
`java-tck.federation-mom-content-reports`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-mom-roster-designators-content-reports-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The standalone Next Message Request Available service-report boundary scenario
passed against the installed package in both callback models (2 executions).
It verifies the supplied logical time in the standard service-invocation
report. Focused C++ evidence validation and Java catalog/source validation
passed; Java parity is `java-tck.service-report-next-message-request-available-boundary`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-next-message-request-available-boundary-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three timestamped custom-transport/MOM scenario/contract pairs passed against
the installed package in both callback models (12 executions): regional
attribute delivery using adapter-configured custom transportation, and joined-
federate MOM updated/reflected timestamped object-instance counters. Adapter
configuration supplies transportation, logical time, FOM, and MIM. Focused
C++ evidence validation and Java catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-custom-transport-mom-counters-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Five timestamped ordering/retraction scenario/contract pairs passed against
the installed package in both callback models (20 executions): cross-producer
interaction ordering, ordinary and directed interaction retraction fan-out,
queued attribute passel retraction, and mixed-order attribute passel
retraction. Focused C++ evidence validation and Java catalog/source validation
passed. The known timestamped equal-boundary case remains excluded from green
evidence. Results are
`out/mgw/tck-dse-ro-regional-20261016/timestamped-order-retraction-passel-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four timestamped delay-subscription-evaluation scenario/contract pairs passed
against the installed package in both callback models (16 executions):
interaction, attribute update, regional attribute update, and regional
interaction. The adapter supplies standard logical-time and DDM fixtures.
Focused C++ evidence validation and Java catalog/source validation passed.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/delay-subscription-timestamped-four-surfaces-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four timestamped-service scenario/contract pairs passed against the installed
package in both callback models (16 executions): preferred-receive conversion,
attribute update-rate reduction, regional timestamped auto-provide response,
and inherited interaction-class delivery. Logical time, FOM, and DDM inputs
remain adapter-supplied. Focused C++ evidence validation and Java
catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-conversion-rate-regional-inherited-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Two timed regional save/restore scenario/contract pairs passed against the
installed package in both callback models (8 executions): regional interaction
state and multi-recipient live TSO regional attribute ownership where the
negotiated regular candidate continues after restore. Region and logical-time
inputs remain adapter-supplied. Focused C++ evidence validation and Java
catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timed-regional-save-restore-candidate-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three timed save/restore scenario/contract pairs passed against the installed
package in both callback models (12 executions): timed federation save/restore
and timed default-region interaction and attribute state. The adapter selects
the logical-time implementation and supplies FOM/DDM inputs. Focused C++
evidence validation and Java catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timed-save-restore-core-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The standalone federate-save-initiation eligibility and
time-constrained-save-initiation eligibility scenarios passed against the
installed package in both callback models (4 executions total). These are
cataloged standalone scenarios, not contract-twin pairs. Focused C++ evidence
validation and Java catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-save-initiation-eligibility-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three federation save/restore scenario/contract pairs passed against the
installed package in both callback models (12 executions): lifecycle save and
restore, restore abort, and save/restore interlocks. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is linked
for all three cases. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-save-restore-lifecycle-interlocks-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four FOM/MIM composition scenario/contract pairs passed against the installed
package in both callback models (16 executions): explicit MIM creation,
valid FOM module composition, invalid-composite join atomicity, and
invalid-composite MIM-create atomicity. The adapter supplies the valid and
invalid FOM inputs; assertions remain standard API observations. Focused C++
evidence validation and Java catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/fom-explicit-composition-atomicity-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four FOM-composition scenario/contract pairs passed against the installed
package in both callback models (16 executions): transportation-handle,
dimension-handle, and update-rate-value stability, plus additional-module
join atomicity. The adapter supplies the FOM modules; the portable assertions
use only standard API observations. Focused C++ evidence validation and Java
catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/fom-composition-stability-atomicity-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three ownership save/restore scenario/contract pairs passed against the
installed package in both callback models (12 executions): ownership state,
pending negotiated ownership, and acquisition-cancellation state. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
linked for each case. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/ownership-save-restore-states-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four pending-acquisition resignation scenario/contract pairs passed against
the installed package in both callback models (16 executions): reject pending
acquisition, cancel ordinary acquisition, cancel-if-available, and cancel a
pending negotiated-divestiture request. Focused C++ evidence validation and
Java catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/resign-pending-acquisition-actions-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four negotiated-divestiture scenario/contract pairs passed against the
installed package in both callback models (16 executions): cancellation,
pre-delivery cancellation, partial acquisition cancellation, and
willing-to-acquire continuation. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is linked for these cases.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/negotiated-divestiture-cancellation-continuation-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four ownership acquisition/query/divestiture scenario/contract pairs passed
against the installed package in both callback models (16 executions):
acquisition-if-available, owner query reporting, unconditional divestiture,
and divestiture-if-wanted with mixed acquirers. Focused C++ evidence
validation and Java catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/ownership-acquisition-query-divestiture-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three ownership scenario/contract pairs passed against the installed package
in both callback models (12 executions): resign-time unconditional
divestiture, partial attribute-ownership transfer, and the acquisition
publication fence. Focused C++ evidence validation and Java catalog/source
validation passed. Java parity IDs are linked for all three. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/ownership-transfer-resign-fence-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The standard-order/transport-lookups-after-resignation scenario and contract,
and the transport-order scenario and contract, passed against the installed
package in both callback models (8 executions). These cover standard order
and transportation handle services, including their membership lifecycle
boundary. Focused C++ evidence validation and Java catalog/source validation
passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/standard-order-transport-service-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three declaration-management scenario/contract pairs passed against the
installed package in both callback models (12 executions): valid object-
attribute, interaction, and directed-interaction declaration inputs after
resignation. Focused C++ evidence validation and Java catalog/source
validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/declaration-valid-lookups-after-resign-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Six object-management lookup/deletion boundary scenario/contract pairs passed
against the installed package in both callback models (24 executions): foreign
object name and handle lookup, local-delete name lookup, remote-delete known
class and name boundaries, and lookup following resignation. Focused C++
evidence validation and Java catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/object-management-lookup-boundaries-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Five handle-lookup lifecycle scenario/contract pairs passed against the
installed package in both callback models (20 executions): interaction class,
object class, attribute, parameter, and dimension lookups. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is linked
for all five surfaces. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/standard-handle-lookup-lifecycle-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Five object-service scenario/contract pairs passed against the installed
package in both callback models (20 executions): attribute and object-class
attribute-value update request baselines, update response, object registration
service boundaries, and object deletion service boundaries. Focused C++
evidence validation and Java catalog/source validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/object-service-update-request-boundaries-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The federation service-listing, resign-delete-objects, and final-federate
resignation-cleanup scenario/contract pairs passed against the installed
package in both callback models (12 executions). The checks cover standard
federation service enumeration and final membership cleanup/resign effects.
Focused C++ evidence validation and Java catalog/source validation passed.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-list-resign-cleanup-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four ordinary interaction/object lifecycle scenario/contract pairs passed
against the installed package in both callback models (16 executions):
interaction publication/send transition, active/passive interaction
subscription modes, object registration/discovery, and named registration
reservation. Focused C++ evidence validation and Java catalog/source
validation passed; each pair has a Java parity link. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/interaction-object-lifecycle-core-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The connection-loss automatic unconditional-divestiture and delete-then-divest
scenario/contract pairs passed against the installed package in both callback
models (8 executions). Assertions cover standard resign-action effects after
adapter-controlled transport loss. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity IDs are
`java-tck.connection-loss-automatic-unconditional-divestiture` and
`java-tck.connection-loss-automatic-delete-then-divest`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/connection-loss-divestiture-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The connection-loss cleanup scenario/contract and automatic pending-ownership
acquisition cancellation scenario/contract passed against the installed
package in both callback models (8 executions). Transport failure remains
adapter-controlled; the assertions cover only the standard observable cleanup
and cancellation behavior. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity IDs are
`java-tck.connection-loss-cleanup` and
`java-tck.connection-loss-automatic-cancel-pending-acquisition`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/connection-loss-cleanup-cancel-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four lookup service-report scenario/contract pairs passed against the
installed package in both callback models (16 executions): update-rate lookup
success and failure, federate object-class lookup failure, and interaction
parameter lookup failure. They use the standard MIM. Focused C++ evidence
validation and Java catalog/source validation passed; Java parity is present
for each case. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-lookup-failures-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Six regional-interaction and lookup service-report scenario/contract pairs
passed against the installed package in both callback models (24 executions):
regional interaction send, regional subscription, regional send failure,
order/transportation lookup failures, federate object-class lookups, and
interaction parameter lookups. Adapter-supplied DDM is used for regional
coverage. Focused C++ evidence validation and Java catalog/source validation
passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-regional-lookups-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Five region service-report scenario/contract pairs passed against the
installed package in both callback models (20 executions): query and set
range bounds, commit region modifications, create a region, and delete a
region. DDM inputs remain adapter-supplied. Focused C++ evidence validation
and Java catalog/source validation passed; the cases have Java parity.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-region-mutations-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Six dimension/DDM service-report scenario/contract pairs passed against the
installed package in both callback models (24 executions): dimension name,
dimension handle, dimension upper bound, dimension-handle set, and object- and
interaction-class dimension queries. The adapter supplies the DDM FOM and
dimension configuration. Focused C++ evidence validation and Java
catalog/source validation passed; all six cases have Java parity. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-dimensions-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three coordination/lookup service-report scenario/contract pairs passed
against the installed package in both callback models (12 executions):
synchronization, interlock, and order/transportation lookups. They use the
standard MIM. Focused C++ evidence validation and Java catalog/source
validation passed. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-synchronization-interlock-order-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three ownership service-report scenario/contract pairs passed against the
installed package in both callback models (12 executions): cancel ownership
acquisition, query attribute ownership, and confirm divestiture. They use the
standard MIM. Focused C++ evidence validation and Java catalog/source
validation passed; Java parity is recorded for each service. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-ownership-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four failure/timestamp service-report scenario/contract pairs passed against
the installed package in both callback models (16 executions): interaction
failure, timestamped attribute update, timestamped object deletion, and
timestamped directed interaction. They use the standard MIM and configured
logical-time implementation. Focused C++ evidence validation and Java
catalog/source validation passed; each has its Java service-report parity ID.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-failure-timestamped-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Six lifecycle/name service-report scenario/contract pairs passed against the
installed package in both callback models (24 executions): reserve and release
object-instance names (including multiple-name release), resign federation
execution, local object deletion, and remote object deletion. They use the
standard MIM. Focused C++ evidence validation and Java catalog/source
validation passed; each pair has Java service-report parity. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-names-lifecycle-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Five declaration/publication/subscription service-report scenario/contract
pairs passed against the installed package in both callback models (20
executions): object-attribute declaration, ordinary interaction publication
and subscription, directed-interaction declaration, and directed-interaction
publication. They use the standard MIM. Focused C++ evidence validation and
Java catalog/source validation passed. Each pair has the corresponding
`java-tck.service-report-*` parity ID. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-declarations-publications-subscriptions-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Four object-service reporting pairs passed against the installed package in
both callback models (16 executions): ordinary attribute update, failed
attribute update, attribute-value update request, and object registration.
They use the IEEE 1516.2-2025 standard MIM. Focused C++ evidence validation
and Java catalog/source validation passed. Java parity IDs are
`java-tck.service-report-attribute-update`,
`java-tck.service-report-attribute-update-failure`,
`java-tck.service-report-request-attribute-value-update`, and
`java-tck.service-report-register-object-instance`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-attribute-update-request-register-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three interaction service-report scenario/contract pairs passed against the
installed package in both callback models (12 executions): ordinary
interaction, receive-order interaction, and timestamped interaction. They use
the IEEE 1516.2-2025 standard MIM and configured standard logical time.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity IDs are `java-tck.service-report-interaction`,
`java-tck.service-report-receive-order-interaction` (shared interaction parity),
and `java-tck.service-report-timestamped-interaction`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-interaction-order-timestamped-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The federation-MOM missing-FOM-module-indicator scenario and contract twin
passed against the installed package in both callback models (4 executions),
checking standard `HLAreportMOMexception` delivery for the omitted
`HLAFOMmoduleIndicator` condition using the IEEE 1516.2-2025 standard MIM.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is
`java-tck.federation-mom-exception-missing-fom-module-indicator`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-mom-exception-missing-fom-module-indicator-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three federation-MOM save/synchronization scenario/contract pairs also passed
against the installed package in both callback models (12 executions): save
conditionals, save status, and synchronization-point queries. They use the
IEEE 1516.2-2025 standard MIM. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity IDs are
`java-tck.federation-mom-save-conditionals`,
`java-tck.federation-mom-save-status`, and
`java-tck.federation-mom-synchronization-queries`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-mom-save-sync-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Three federation-MOM scenario/contract pairs passed against the installed
package in both callback models (12 executions): static federation identity,
static switch values, and current-FDD refresh after FOM composition. They use
the IEEE 1516.2-2025 standard MIM; the FOM extension is supplied through the
adapter for the current-FDD composition case. Focused C++ evidence validation
and Java catalog/source validation passed. Java parity IDs are
`java-tck.federation-mom-static-identity`,
`java-tck.federation-mom-static-switches`, and
`java-tck.federation-mom-current-fdd`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-mom-identity-switches-current-fdd-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The federate-application-multiple-executions scenario and contract twin passed
against the installed package in both callback models (4 executions), covering
standard application identity and federation membership across multiple
federation executions. Focused C++ evidence validation and Java catalog/source
validation passed. Java parity is `java-tck.federation-membership`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-application-multiple-executions-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The unnamed-join-overload scenario and contract twin passed against the
installed package in both callback models (4 executions), exercising the
standard Join Federation Execution overload that omits a federate name and
its resulting membership behavior. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is `java-tck.unnamed-join-overload`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/unnamed-join-overload-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The federate-lookup-lifecycle scenario and contract twin passed against the
installed package in both callback models (4 executions). This covers standard
federation execution and federate lookup queries across membership lifecycle
boundaries. Focused C++ evidence validation and Java catalog/source validation
passed. Java parity is `java-tck.federate-lookup-lifecycle`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-lookup-lifecycle-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The callback-reentrancy scenario and contract twin passed against the installed
package in both callback models (4 executions). They exercise standard
FederateAmbassador query reporting and callback servicing, including rejection
of service re-entry from a callback. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is
`java-tck.callback-reentrancy`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-reentrancy-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The federate time-manager-state MIM-attribute scenario and contract twin passed
against the installed package in both callback models (4 executions). Coverage
observes standard time-manager state through TAR, TAR-available, NMR,
NMR-available, and flush-queue grants, using the IEEE 1516.2-2025 standard MIM.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is `java-tck.federate-time-manager-state-mim-attribute`. Evidence
is `out/mgw/tck-dse-ro-regional-20261016/federate-time-manager-state-mim-attribute-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The federate time-regulating MIM-attribute scenario and contract twin passed
against the installed package in both callback models (4 executions). They
exercise the standard time-regulating enable/disable callbacks and conditional
MOM attribute using the IEEE 1516.2-2025 standard MIM. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is
`java-tck.federate-time-regulating-mim-attribute`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-time-regulating-mim-attribute-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The federate time-constrained MIM-attribute scenario and contract twin passed
against the installed package in both callback models (4 executions). They
exercise the standard time-constrained enable/disable callbacks and conditional
MOM attribute using the IEEE 1516.2-2025 standard MIM. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is
`java-tck.federate-time-constrained-mim-attribute`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-time-constrained-mim-attribute-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The federate asynchronous-delivery MIM-attribute scenario and contract twin
passed against the installed package in both callback models (4 executions).
The checks exercise the standard enable/disable services and conditional MOM
attribute through the IEEE 1516.2-2025 standard MIM. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is
`java-tck.federate-asynchronous-delivery-mim-attribute`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-asynchronous-delivery-mim-attribute-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The federate automatic-resign-action MIM-attribute scenario and contract twin
and the MOM-switch scenario and contract twin passed against the installed
package in both callback models (8 executions total). These check the standard
MOM attribute and switch interfaces using the IEEE 1516.2-2025 standard MIM.
Focused C++ evidence validation and Java catalog/source validation passed.
Evidence files are
`out/mgw/tck-dse-ro-regional-20261016/federate-automatic-resign-action-mim-attribute-verified-20261016.json`
and
`out/mgw/tck-dse-ro-regional-20261016/federate-automatic-resign-action-mom-switch-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

## P0–P6 ordinary-service, time, FOM, DDM, synchronization, callback, and save/restore coverage

The executable covers these ordinary public-API workflows, under both
`HLA_EVOKED` and `HLA_IMMEDIATE` callback models by default:

| Scenario | Standard surface exercised |
| --- | --- |
| `java-tck.factory-discovery` | Standard C++ `RTIambassadorFactory` creation plus official `HLAinteger32BE` encode/decode availability |
| `java-tck.api-surface-inventory` | Official C++ ambassador, callback, `NullFederateAmbassador`, authorization extension, logical-time, configuration, authorization, credential, exception, handle, enum, `RangeBounds`, federation-record, `DataElement`, `EncoderException`, and `VariableLengthData` types plus factory, configuration-builder copy/assignment/independence, all standard enum-family distinctness, credential and authorization-result copy/assignment, local `Authorizer`/`AuthorizerFactory` polymorphism, all 109 official derived HLA exception constructors with name/message/copy/assignment/polymorphic/stream semantics, every standard null-callback overload invocation, pure `DataElement` clone/type/encoding/boundary/hash/decode semantics, local abstract `LogicalTime`/`LogicalTimeInterval`/`LogicalTimeFactory` contract coverage, copied-storage, borrowed-storage, official handle sets and handle/value maps with copy/assignment/lookup/erase/deep-independence semantics, federation-record and pair/vector copy/assignment/deep-independence checks, collection, and replacement checks |
| `cpp-tck.variable-length-data-contract` | Provider- and FOM-independent `VariableLengthData` ownership and storage contract: caller-owned copies, copy/assignment independence, borrowed storage, custom-deleter adoption and replacement, empty construction, and the standard array-deleter `takeDataPointer` overload |
| `cpp-tck.logical-time-contract` | Provider- and FOM-independent integer64/float64 logical-time value and factory contract: standard reference values, exact encodings, direct-buffer decode, initial/final/epsilon boundaries, arithmetic, copy independence, invalid-value boundaries, and factory selection; focused value evidence maps to 2025 clause 8, not conformance |
| `cpp-tck.logical-time-header-layout` | Installed-package check of the portable-boundary Annex C headers, a separate C++14-only header compile, selected RTI factory symbols, and (for shared packages) the three HLA library basenames against SISO-REF-080-2023; excludes three bundled support headers and does not claim cross-provider or cross-platform conformance |
| `cpp-tck.logical-time-factory-factory-contract` | Provider- and FOM-independent official logical-time factory-factory contract: standard default and integer selection, reference-factory forwarding, unknown-name rejection, and initial-value construction |
| `cpp-tck.logical-time-data-elements-contract` | Standard `HLAlogicalTime` and `HLAlogicalTimeInterval` DataElement wrappers: selected-factory round trips, nested-buffer encode/decode, clone and copy independence, type compatibility, boundaries, and truncation failures; provider, FOM, endpoint, callback model, and time implementation are supplied by the adapter |
| `cpp-tck.exception-hierarchy-contract` | Provider- and FOM-independent official C++ exception hierarchy contract: every standard derived exception constructor, name/message accessors, copy/assignment, polymorphic base behavior, and stream output |
| `cpp-tck.standard-exception-boundaries` | Adapter-backed standard service-level exception outcomes: invalid resign actions and lookahead, joined-member disconnect, ownership cancellation and confirmation boundaries, delete privilege, and duplicate named registration |
| `cpp-tck.standard-exception-boundaries-contract` | Pure standard C++ contract twin for deterministic service-level exception boundaries, using only adapter-supplied provider, baseline FOM, endpoint, logical-time, and callback configuration |
| `cpp-tck.enum-contract` | Provider- and FOM-independent official C++ enumeration contract: distinct standard values for settings, callback, order, resign, save, restore, service-group, synchronization, and authorization-result families |
| `cpp-tck.handle-and-collection-contract` | Provider- and FOM-independent official C++ handle and collection contract: invalid-handle identity, hashing/order, handle sets, handle-value maps, `RangeBounds`, region-pair vectors, and federation/restore record vectors |
| `cpp-tck.configuration-and-authorization-contract` | Provider- and FOM-independent official C++ configuration, federation-record, credential, authorization, and local `Authorizer`/`AuthorizerFactory` contract: builder/accessor behavior, copy/assignment independence, ASCII and BMP Unicode plaintext-password encoding/decoding, authorization results, and polymorphic dispatch |
| `cpp-tck.authorizer-factory-factory-contract` | Provider- and FOM-independent official C++ `HLAauthorizerFactoryFactory` contract: standard-authorizer selection, factory and authorizer naming/creation, and unsupported-name rejection |
| `cpp-tck.runtime-identity-contract` | Provider-neutral official C++ `rtiName()`/`rtiVersion()` contract: callable, non-empty, process-stable runtime identity without asserting vendor-specific strings |
| `cpp-tck.rti-ambassador-factory-contract` | Provider- and FOM-independent official C++ `RTIambassadorFactory` construction contract: repeatable creation of usable standard `RTIambassador` objects without provider, endpoint, or FOM assumptions |
| `cpp-tck.null-federate-ambassador-contract` | Provider- and FOM-independent official C++ `NullFederateAmbassador` callback contract: every standard no-op callback family and each ordinary/timestamped callback overload used by the portable TCK |
| `cpp-tck.data-element-contract` | Provider- and FOM-independent official C++ `DataElement` base contract: clone/type identity, encoded length and boundary, hashing, complete append encoding, direct decode, and offset decode |
| `cpp-tck.basic-data-elements-contract` | Provider- and FOM-independent scalar `BasicDataElements` contract: exact standard wire encodings and decode/validation boundaries for integer, Boolean, octet/byte, floating-point, ASCII/Unicode, opaque-data, and octet-pair types |
| `cpp-tck.composite-data-elements-contract` | Provider- and FOM-independent composite `DataElement` contract: fixed/variable arrays, aligned fixed records, nested record arrays, mapped and unknown variant alternatives, extendable variants, typed forms, and malformed padding/length boundaries |
| `cpp-tck.connection-callback-contract` | Standard adapter-backed connection and callback-control contract: all four `connect` overloads, callback-model rejection, pre-connect boundaries, duplicate-connect handling, callback enable/disable and servicing, disconnect, and reconnect |
| `cpp-tck.connection-service-boundaries` | Standard connect overloads, callback-model validation, pre-connect service boundaries, callback controls, disconnect, and reconnect |
| `cpp-tck.connection-service-boundaries-contract` | Pure standard C++ contract for connection and callback-service boundaries |
| `cpp-tck.federation-lifecycle-contract` | Standard adapter-backed federation lifecycle contract: create/join/resign/destroy, automatic-resign directives, federation/member reports, federate handle lookups, duplicate-membership failures, and missing-federation boundaries |
| `cpp-tck.duplicate-federate-name-join-boundary` | Named join rejects a name already used by an active member, then allows that federate to retry with a distinct name; parity-linked to `java-tck.duplicate-federate-name-join-boundary` |
| `cpp-tck.duplicate-federate-name-join-boundary-contract` | Standard contract twin for duplicate federate-name rejection and distinct-name retry |
| `cpp-tck.repeated-join-by-member-boundary` | Repeating the named join through an already joined ambassador returns `FederateAlreadyExecutionMember`; the original member can still resign; parity-linked to `java-tck.repeated-join-by-member-boundary` |
| `cpp-tck.repeated-join-by-member-boundary-contract` | Standard contract twin for the repeated membership join boundary |
| `cpp-tck.foreign-federate-name-lookup-boundary` | Each federate name resolves within its own execution; querying a name from a different execution returns `NameNotFound` (§10.2) |
| `cpp-tck.foreign-federate-name-lookup-boundary-contract` | Standard contract twin for the foreign federate-name lookup boundary |
| `cpp-tck.foreign-object-instance-name-lookup-boundary` | Each named object resolves in its own execution; querying the other execution's object name returns `ObjectInstanceNotKnown` (§10.7) |
| `cpp-tck.foreign-object-instance-name-lookup-boundary-contract` | Standard contract twin for the foreign object-instance name lookup boundary |
| `cpp-tck.foreign-object-instance-handle-lookup-boundary` | A handle known in another execution is rejected by `getObjectInstanceName` with `ObjectInstanceNotKnown` (§10.8), with unequal opaque values used to avoid cross-execution alias ambiguity |
| `cpp-tck.foreign-object-instance-handle-lookup-boundary-contract` | Standard contract twin for the foreign object-instance handle lookup boundary |
| `cpp-tck.local-delete-object-instance-name-lookup-boundary` | A subscriber's handle-to-name lookup returns `ObjectInstanceNotKnown` after local deletion, while the publisher still resolves the object (§6.18, §10.8) |
| `cpp-tck.local-delete-object-instance-name-lookup-boundary-contract` | Standard contract twin for handle-to-name lookup after local object forgetting |
| `cpp-tck.remote-delete-known-object-class-lookup-boundary` | The deleting federate and, after `removeObjectInstance`, a subscriber both get `ObjectInstanceNotKnown` from known-class lookup (§6.16, §6.17, §10.6) |
| `cpp-tck.remote-delete-known-object-class-lookup-boundary-contract` | Standard contract twin for known-class lookup after remote removal |
| `cpp-tck.remote-delete-object-instance-name-lookup-boundary` | The deleting federate's name-to-handle and the subscriber's handle-to-name lookups both return `ObjectInstanceNotKnown` after remote deletion (§6.16–6.17, §10.7–10.8) |
| `cpp-tck.remote-delete-object-instance-name-lookup-boundary-contract` | Standard contract twin for both object-name lookup directions after remote deletion |
| `cpp-tck.resign-delete-object-lookup-boundary` | After resign-time `DELETE_OBJECTS` and the removal callback, the surviving federate gets `ObjectInstanceNotKnown` for name-to-handle, handle-to-name, and known-class lookup (§4.12, §6.17, §§10.6–10.8) |
| `cpp-tck.resign-delete-object-lookup-boundary-contract` | Standard contract twin for all three object lookups after resign-time deletion |
| `cpp-tck.resign-no-action-owned-attributes-rejection-boundary` | `NO_ACTION` resignation returns `FederateOwnsAttributes` while an object attribute is still owned; the federate remains joined and can then resign with `DELETE_OBJECTS` (§4.12) |
| `cpp-tck.resign-no-action-owned-attributes-rejection-boundary-contract` | Standard contract twin for the owned-attributes resignation rejection |
| `cpp-tck.resign-delete-objects-then-divest-cross-object-effects` | `DELETE_OBJECTS_THEN_DIVEST` removes the departing member's registered object, releases its attribute on another member's object, and leaves that other object registered (§4.12, §6.17, §§7.2, 7.7, 7.9, 10.7–10.8) |
| `cpp-tck.resign-delete-objects-then-divest-cross-object-effects-contract` | Standard contract twin for the cross-object deletion and divestiture effects |
| `cpp-tck.resign-unconditionally-divest-attributes-preserves-objects` | `UNCONDITIONALLY_DIVEST_ATTRIBUTES` leaves another member's registered object known and releases its attribute for acquisition by a remaining federate (§4.12, §§6.8–6.9, 7.2, 7.7, 7.9, 10.7–10.8) |
| `cpp-tck.resign-unconditionally-divest-attributes-preserves-objects-contract` | Standard contract twin for resignation divestiture with retained objects |
| `cpp-tck.resign-cancel-pending-ownership-acquisitions-action` | Cancels a pending ordinary ownership request on resignation; after the owner divests, another member successfully acquires the attribute with no stale requester reservation (§4.12, §§7.2, 7.7–7.9) |
| `cpp-tck.resign-cancel-pending-ownership-acquisitions-action-contract` | Standard contract twin for pending-acquisition cleanup on resignation |
| `cpp-tck.resign-cancel-then-delete-then-divest-cross-object-effects` | Checks compound resignation cancellation, divestiture on a retained object, and removal of the departing member's separate object (§4.12, §§6.8–6.9, 6.17, 7.2, 7.7–7.9, 10.7–10.8) |
| `cpp-tck.resign-cancel-then-delete-then-divest-cross-object-effects-contract` | Standard contract twin for all three compound resignation effects |
| `cpp-tck.automatic-resign-directive-delete-objects` | Promoted standard automatic-resign contract after a joined federate is lost: `DELETE_OBJECTS`, `connectionLost`, ordinary object removal, and object-name lookup cleanup |
| `cpp-tck.automatic-resign-directive-delete-objects-contract` | Promoted adapter-backed contract for automatic resignation on connection loss using only standard callbacks, lookups, and lifecycle calls |
| `java-tck.overloads-and-exceptions` | Pre-connect `NotConnected` boundaries for listing, lookup, name reservation, and disconnect; all four official Connect overloads, unsupported callback-model rejection, duplicate-connect handling, reconnect-after-disconnect, empty-queue callback servicing, Disable/Enable Callbacks, and Disconnect |
| `java-tck.encoder-round-trip` | Official 16/32/64-bit integer, boolean, floating-point, UTF-16BE text, opaque, array, fixed-record, variant-record, and extendable-variant-record encodings, including alignment, signed element counts, caller-owned opaque storage, copied/borrowed storage, type-shape, custom boundary, and malformed-value boundaries |
| `java-tck.malformed-inputs` | Missing/malformed FOM sources and malformed encoded values |
| `cpp-tck.malformed-inputs-contract` | Standard adapter-backed malformed FOM and encoded-value input contract |
| `java-tck.federation-membership` | Create/Join/Resign/Destroy, automatic-resign directive pre-connect/pre-join boundaries and round trips, duplicate-create/join and destroy-while-joined failures, federation/member reports, federate handle lookups, missing-federation report, and the standard boundary that ordinary self-resignation does not synthesize `federateResigned` |
| `cpp-tck.unnamed-join-overload` | Standard unnamed Join overload, generated federate-name and handle round trip, named-join control membership, and member-list reporting |
| `cpp-tck.unnamed-join-overload-contract` | Standard adapter-backed unnamed federation join overload contract for generated-name identity, member reporting, federate lookup, and cleanup |
| `cpp-tck.federation-list-services` | Focused federation-execution and member-list reports, missing-execution reporting, callback-boundary behavior, and stale evoked-report cleanup |
| `cpp-tck.federation-list-services-contract` | Standard adapter-backed federation-execution and member-list reporting contract across callback boundaries, resignation, disconnect, and destruction |
| `cpp-tck.federate-lookup-lifecycle` | Federate handle/name lookup boundaries before membership, across active members, foreign handles, and resignation |
| `cpp-tck.federate-lookup-lifecycle-contract` | Standard adapter-backed federate handle/name lookup contract across membership, invalid inputs, foreign handles, and resignation |
| `cpp-tck.explicit-mim-creation` | Adapter-supplied standard MIM composition during federation creation, shared MOM declaration handles, and ordinary FOM preservation |
| `cpp-tck.explicit-mim-creation-contract` | Pure standard C++ contract for adapter-supplied MIM composition, reserved standard designators, shared MOM declarations, and ordinary FOM preservation |
| `cpp-tck.federation-mom-current-fdd` | Standard federation MOM discovery, `HLAcurrentFDD` request/reflection, reliable transportation reporting, and refresh after an additional-FOM join |
| `cpp-tck.federation-mom-current-fdd-contract` | Pure standard C++ contract for federation-MOM `HLAcurrentFDD` discovery, request/reflection, transportation reporting, and additional-FOM refresh |
| `cpp-tck.federation-mom-fom-module-designator-list` | Standard `HLAFOMmoduleDesignatorList` initial request and conditional refresh after an additional-module join, compared without list-order assumptions |
| `cpp-tck.federation-mom-fom-module-designator-list-contract` | Pure standard C++ contract for federation FOM-module designator reflection and composition |
 | `cpp-tck.federation-mom-content-reports` | Standard federation MOM FOM-module and MIM content requests/reports, typed data decoding, callback-boundary behavior, and malformed-request failure |
 | `cpp-tck.federation-mom-content-reports-contract` | Pure standard C++ contract for federation MOM FOM-module and MIM content reports using adapter-supplied provider, FOM, endpoint, and callback configuration |
| `cpp-tck.federation-mom-save-status` | Standard federation MOM save-status response for every joined federate under both callback models |
| `cpp-tck.federation-mom-save-status-contract` | Pure standard C++ contract for federation MOM save-status lookup and callback delivery |
 | `cpp-tck.federation-mom-synchronization-queries` | Standard federation MOM synchronization-point list and per-federate status queries across pending, partial, missing, and completed states |
 | `cpp-tck.federation-mom-synchronization-queries-contract` | Pure standard C++ contract for federation MOM synchronization-point list/status queries using adapter-supplied MIM, FOM, endpoint, and callbacks |
 | `cpp-tck.service-report-order-transportation-lookups` | Standard MOM service reports for order and transportation lookup return values, typed arguments, reliable metadata, and serial progression |
 | `cpp-tck.service-report-order-transportation-lookups-contract` | Standard adapter-backed order/transportation lookup service-report contract using the official MIM and public APIs |
| `cpp-tck.service-report-confirm-divestiture` | Standard MOM report for successful negotiated ownership confirmation, typed tag argument, and confirmed ownership transfer |
| `cpp-tck.service-report-confirm-divestiture-contract` | Adapter-backed standard contract for ConfirmDivestiture report and ownership-transfer behavior |
| `cpp-tck.service-report-order-transportation-lookup-failures` | Standard MOM failure reports for invalid order and transportation lookups, including typed null returns, exception classes, and serial progression |
| `cpp-tck.service-report-order-transportation-lookup-failures-contract` | Standard adapter-backed order/transportation lookup failure-report contract using provider-neutral invalid inputs |
| `cpp-tck.service-report-dimension-handle` | Standard-MIM `GetDimensionHandle` result and typed success report, including reliable delivery and reporter identity |
| `cpp-tck.service-report-dimension-handle-contract` | Adapter-backed standard C++ contract for dimension-handle lookup and its standard-MIM success report |
| `cpp-tck.service-report-dimension-handle-set` | Standard-MIM `GetDimensionHandleSet` result and success report; verifies the single callback-scoped report region, its two MOM dimensions, and normalized point ranges |
| `cpp-tck.service-report-dimension-handle-set-contract` | Adapter-backed standard C++ contract for region dimension-set lookup, typed report, and callback-region routing |
| `cpp-tck.service-report-range-bounds` | Standard-MIM `GetRangeBounds` returns and reports the latest of two committed range values, plus `InvalidRegion` and `RegionDoesNotContainSpecifiedDimension` failure reports; mapped to §§10.27 and 11.5.1 (Table 5 Record form only) |
| `cpp-tck.service-report-range-bounds-contract` | Adapter-backed C++ contract for latest committed range lookup/report and supplemental invalid-region/dimension failure reports; mapped to §§10.27 and 11.5.1 (Table 5 Record form only) |
| `cpp-tck.service-report-set-range-bounds` | Standard-MIM `SetRangeBounds` success, `InvalidRangeBound`, `InvalidRegion`, absent-dimension, and foreign-owned-region reports plus exact committed-range readback; direct mappings remain §§10.28 and 11.5.1 (tested argument shape only) |
| `cpp-tck.service-report-set-range-bounds-contract` | Adapter-backed C++ contract for committed-range readback and success/`InvalidRangeBound`/`InvalidRegion`/absent-dimension/foreign-owner `SetRangeBounds` reports; direct mappings remain §§10.28 and 11.5.1 |
| `cpp-tck.service-report-commit-region-modifications` | Successful two-region array report plus `RegionNotCreatedByThisFederate` rejection/report for a foreign-owned region; direct Table 5 p.299 r011 mapping is limited to §11.5.1 |
| `cpp-tck.service-report-commit-region-modifications-contract` | Adapter-backed contract twin for the successful two-region report and foreign-region failure report; both time implementations are exercised |
| `cpp-tck.service-report-delete-region` | Standard-MIM successful deletion plus `InvalidRegion` and foreign-owner failure reports, serial progression, caller identity, and disabled-report boundary; direct mapping remains §11.5.1 Table 5 argument encoding |
| `cpp-tck.service-report-delete-region-contract` | Adapter-backed standard C++ contract for successful, `InvalidRegion`, and `RegionNotCreatedByThisFederate` deletion reports; failure paths are supplemental to the existing §11.5.1 mapping |
| `cpp-tck.service-report-create-region` | Successful `CreateRegion` report plus `InvalidDimensionHandle` exception/failure report; direct Table 5 p.299 r010 mapping remains limited to the returned `RegionHandle` |
| `cpp-tck.service-report-create-region-contract` | Adapter-backed contract twin for successful region creation and the invalid-dimension failure/report path |
| `cpp-tck.region-range-validation` | Standard `SetRangeBounds` accepts the inclusive dimension upper bound and rejects equal and reversed ranges with `InvalidRangeBound` |
| `cpp-tck.region-range-validation-contract` | Adapter-backed standard C++ contract for region range-bound validation |
| `cpp-tck.region-range-dimension-validation` | Standard `GetRangeBounds` and `SetRangeBounds` reject a dimension absent from the region with `RegionDoesNotContainSpecifiedDimension` |
| `cpp-tck.region-range-dimension-validation-contract` | Adapter-backed standard C++ contract for region range dimension membership |
| `cpp-tck.service-report-dimension-name` | Standard-MIM `GetDimensionName` result and typed success report, including reliable delivery and reporter identity |
| `cpp-tck.service-report-dimension-name-contract` | Adapter-backed standard C++ contract for dimension-name lookup and its standard-MIM success report |
| `cpp-tck.service-report-dimension-upper-bound` | Standard-MIM `GetDimensionUpperBound` result and typed success report |
| `cpp-tck.service-report-dimension-upper-bound-contract` | Adapter-backed standard C++ contract for dimension upper-bound lookup and its standard-MIM success report |
| `cpp-tck.service-report-interaction-dimensions` | Standard-MIM available interaction dimensions and typed success report |
| `cpp-tck.service-report-interaction-dimensions-contract` | Adapter-backed standard C++ contract for available interaction dimensions and their typed report |
| `cpp-tck.service-report-object-dimensions` | Standard-MIM available object-class dimensions and typed success report |
| `cpp-tck.service-report-object-dimensions-contract` | Adapter-backed standard C++ contract for available object-class dimensions and their typed report |
| `cpp-tck.service-report-federate-object-class-lookups` | Standard MOM service reports for federate and object-class lookup return values, typed arguments, reliable metadata, and serial progression |
 | `cpp-tck.service-report-federate-object-class-lookups-contract` | Standard adapter-backed federate/object-class lookup service-report contract using the official MIM and public APIs |
 | `cpp-tck.service-report-interaction-parameter-lookups` | Standard MOM service reports for interaction-class and parameter lookup return values, typed arguments, reliable metadata, and serial progression |
 | `cpp-tck.service-report-interaction-parameter-lookups-contract` | Standard adapter-backed interaction/parameter lookup service-report contract using the official MIM and public APIs |
 | `cpp-tck.service-report-object-attribute-update-rate-lookups` | Standard MOM service reports for object, attribute, and update-rate lookup return values, typed arguments, reliable metadata, and serial progression |
 | `cpp-tck.service-report-object-attribute-update-rate-lookups-contract` | Standard adapter-backed object/attribute/update-rate lookup service-report contract using the official MIM and public APIs |
 | `cpp-tck.service-report-federate-object-class-lookup-failures` | Standard MOM failure reports for invalid federate and object-class lookups, including typed Null returns, exception classes, recovery, and serial progression |
 | `cpp-tck.service-report-federate-object-class-lookup-failures-contract` | Standard adapter-backed federate/object-class lookup failure-report contract using provider-neutral invalid inputs |
 | `cpp-tck.service-report-interaction-parameter-lookup-failures` | Standard MOM failure reports for invalid interaction-class and parameter lookups, including typed Null returns, exception classes, recovery, and serial progression |
 | `cpp-tck.service-report-interaction-parameter-lookup-failures-contract` | Standard adapter-backed interaction/parameter lookup failure-report contract using provider-neutral invalid inputs |
 | `cpp-tck.service-report-object-attribute-update-rate-lookup-failures` | Standard MOM failure reports for invalid object, attribute, and update-rate lookups, including typed Null returns, exception classes, recovery, and serial progression |
 | `cpp-tck.service-report-object-attribute-update-rate-lookup-failures-contract` | Standard adapter-backed object/attribute/update-rate lookup failure-report contract using provider-neutral invalid inputs |
 | `cpp-tck.federation-mom-save-conditionals-contract` | Pure standard C++ contract for federation MOM save-conditionals, timed save initiation/completion, and adapter-supplied logical-time/MIM inputs |
 | `cpp-tck.joined-federate-mom-federate-state-save-restore` | Standard joined-federate MOM `HLAfederateState` transitions across save initiation/completion and restore initiation/completion, with callback and reflection metadata checks |
 | `cpp-tck.joined-federate-mom-federate-state-save-restore-contract` | Pure standard C++ contract for joined-federate MOM save/restore state transitions using adapter-supplied provider, FOM, endpoint, callback, and logical-time configuration |
 | `cpp-tck.joined-federate-mom-galt-lits-periodic-contract` | Pure standard C++ contract for joined-federate MOM `HLAGALT`/`HLALITS` direct and periodic reporting, active-regulator values, and undefined-value cleanup |
 | `cpp-tck.joined-federate-mom-tso-length-periodic-contract` | Pure standard C++ contract for joined-federate MOM `HLATSOlength` reporting around queued timestamped delivery, periodic reporting, and post-grant cleanup |
 | `cpp-tck.joined-federate-mom-ro-length-periodic` | Standard MOM test for direct and periodic `HLAROlength` values while receive-order interactions remain queued in both callback models |
 | `cpp-tck.joined-federate-mom-ro-length-periodic-contract` | Pure standard C++ contract for direct/periodic receive-order queue counts and post-delivery cleanup |
 | `cpp-tck.joined-federate-mom-removed-object-count` | Direct and `HLAsetTiming`-periodic joined-federate `HLAobjectInstancesRemoved` values after receive-order object removal, plus RTI ownership and service-report behavior |
 | `cpp-tck.joined-federate-mom-removed-object-count-contract` | Pure standard C++ contract for direct and periodic RTI-owned joined-federate removal counts, object-removal callbacks, service reporting, and cleanup |
 | `cpp-tck.joined-federate-mom-registered-object-count` | Direct and periodic joined-federate MOM `HLAobjectInstancesRegistered` counts after zero, one, and two successful adapter-supplied registrations |
 | `cpp-tck.joined-federate-mom-registered-object-count-contract` | Pure standard C++ contract for direct/periodic registration counts, reliable reflections, and standard teardown |
 | `cpp-tck.joined-federate-mom-object-lifecycle` | Standard `HLAmanager.HLAfederate` discovery/removal, identity/module values, and requests for all 42 Table 8 P-designated attributes on two joined-federate objects |
 | `cpp-tck.joined-federate-mom-object-lifecycle-contract` | Pure standard C++ contract for joined-federate MOM lifecycle and all 42 Table 8 P-attribute values; `HLAreportServiceFile` update timing remains excluded under RL-041 |
 | `cpp-tck.joined-federate-mom-added-attribute-same-rti-instance` | Acquire and update a FOM-added `HLAfederate` attribute on the RTI-registered MOM instance, then observe the update from a third federate |
 | `cpp-tck.joined-federate-mom-added-attribute-same-rti-instance-contract` | Contract twin for the FOM-added attribute acquisition and same-instance update path |
  | `cpp-tck.joined-federate-mom-object-instances-that-can-be-deleted-report` | Standard joined-federate MOM request/report for deletable object-instance counts grouped by object class, verified at two, one, and zero live instances |
  | `cpp-tck.joined-federate-mom-object-instances-that-can-be-deleted-report-contract` | Pure standard C++ contract for the joined-federate MOM deletable-object report, including public data-element decoding and standard teardown |
  | `cpp-tck.joined-federate-mom-object-instances-updated-report` | Standard joined-federate MOM request/report for updated object-instance counts, with repeated updates counted once per instance |
  | `cpp-tck.joined-federate-mom-object-instances-updated-report-contract` | Pure standard C++ contract for decoding the MIM's class-grouped update-count records |
  | `cpp-tck.joined-federate-mom-updated-object-count-periodic` | Direct and periodic MOM counts for successful object registrations, distinct updated instances, and update invocations |
  | `cpp-tck.joined-federate-mom-updated-object-count-periodic-contract` | Pure standard contract for direct and periodic registration/update-count values and MOM reflection metadata |
  | `cpp-tck.joined-federate-mom-updates-sent-mim-attribute` | Portable direct and periodic `HLAupdatesSent` count, including repeated updates to one object |
  | `cpp-tck.joined-federate-mom-updates-sent-mim-attribute-contract` | Pure standard contract for successful update invocations, callback delivery, and periodic values |
  | `cpp-tck.joined-federate-mom-object-instances-updated-mim-attribute` | Direct and periodic `HLAobjectInstancesUpdated` count, proving repeated updates count once per distinct object |
  | `cpp-tck.joined-federate-mom-object-instances-updated-mim-attribute-contract` | Pure standard contract for distinct-object counts and periodic MOM reflection |
  | `cpp-tck.joined-federate-mom-object-instances-reflected-mim-attribute` | Direct and periodic `HLAobjectInstancesReflected` count once per distinct application object receiving a reflection |
  | `cpp-tck.joined-federate-mom-object-instances-reflected-mim-attribute-contract` | Pure standard contract for distinct reflected-object counts, callback delivery, and periodic MOM reflection |
   | `cpp-tck.joined-federate-mom-reflections-received-mim-attribute` | Direct and periodic `HLAreflectionsReceived` increments once per ordinary reflection callback, including repeated updates to one object |
   | `cpp-tck.joined-federate-mom-reflections-received-mim-attribute-contract` | Pure standard contract for baseline-relative invocation counts, callback metadata, and periodic MOM reflection |
  | `cpp-tck.joined-federate-mom-object-instances-discovered-mim-attribute` | Direct and periodic `HLAobjectInstancesDiscovered` counts, including rediscovery after local deletion |
  | `cpp-tck.joined-federate-mom-object-instances-discovered-mim-attribute-contract` | Pure-standard contract for discovery-count deltas, local-delete rediscovery, and reflection metadata |
  | `cpp-tck.joined-federate-mom-object-instances-removed-mim-attribute` | Recipient `HLAobjectInstancesRemoved` counts correlated with committed receive-order removal callbacks and periodic reporting |
  | `cpp-tck.joined-federate-mom-object-instances-removed-mim-attribute-contract` | Pure-standard contract for recipient removal-count deltas, callback metadata, and periodic reflection |
  | `cpp-tck.joined-federate-mom-object-instances-deleted-mim-attribute` | Direct and periodic `HLAobjectInstancesDeleted` counts correlated with receive-order removal callbacks |
  | `cpp-tck.joined-federate-mom-object-instances-deleted-mim-attribute-contract` | Pure standard contract for deletion-call counts, periodic reflection, and exact removal metadata |
  | `cpp-tck.joined-federate-mom-discovered-object-count-periodic` | Direct and periodic MOM discovery count deltas, including rediscovery after local deletion |
  | `cpp-tck.joined-federate-mom-discovered-object-count-periodic-contract` | Pure standard contract for discovery-count delta, local-delete rediscovery, typed values, and reflection metadata |
  | `cpp-tck.joined-federate-mom-deleted-object-count-periodic` | Direct and periodic MOM Delete Object Instance invocation counts correlated with receiver-side removals |
  | `cpp-tck.joined-federate-mom-deleted-object-count-periodic-contract` | Pure standard contract for direct and periodic deletion counts, removal callbacks, typed values, and reflection metadata |
  | `cpp-tck.joined-federate-mom-object-instances-updated-timestamped-report` | Standard MOM updated-instance count after two timestamped updates are reflected to a constrained observer |
  | `cpp-tck.joined-federate-mom-object-instances-updated-timestamped-report-contract` | Pure standard contract for timestamped update/reflect metadata, time grants, and class-grouped updated-object report decoding |
  | `cpp-tck.joined-federate-mom-object-instances-reflected-report` | Standard MOM reflected-instance count query from a distinct requester targeting an active subscriber, with repeated reflections counted once per instance |
  | `cpp-tck.joined-federate-mom-object-instances-reflected-report-contract` | Pure standard C++ contract for target-handle selection, reflection callbacks, and class-grouped reflected-instance count decoding |
  | `cpp-tck.joined-federate-mom-object-instances-reflected-timestamped-report` | Standard MOM reflected-instance count after three timestamped reflections to two instances |
  | `cpp-tck.joined-federate-mom-object-instances-reflected-timestamped-report-contract` | Pure standard contract for timestamped reflection metadata, time-grant ordering, and class-grouped report decoding |
  | `cpp-tck.joined-federate-mom-deletable-object-count` | Direct and periodic `HLAobjectInstancesThatCanBeDeleted` counts at zero, one, and two live objects and after deletion |
  | `cpp-tck.joined-federate-mom-deletable-object-count-contract` | Pure standard C++ contract for direct/periodic deletable-object counts, typed decoding, reflection metadata, and teardown |
  | `cpp-tck.joined-federate-mom-updates-sent-counts-contract` | Pure standard C++ contract for joined-federate `HLArequestUpdatesSent`/`HLAreportUpdatesSent` buckets, nested counts, and transportation-change confirmation |
 | `cpp-tck.joined-federate-mom-interactions-received-counts-contract` | Pure standard C++ contract for joined-federate `HLArequestInteractionsReceived`/`HLAreportInteractionsReceived` buckets, nested counts, and transportation-change confirmation |
 | `cpp-tck.joined-federate-mom-interactions-received-mim-attribute` | Direct and periodic standard MIM `HLAinteractionsReceived` values tied to exact application interaction callback counts in both callback models |
 | `cpp-tck.joined-federate-mom-interactions-received-mim-attribute-contract` | Pure standard contract for initial, direct, periodic, and post-disable joined-federate interactions-received attribute values |
 | `cpp-tck.joined-federate-mom-interactions-sent-mim-attribute` | Direct and periodic standard MIM `HLAinteractionsSent` values; three accepted ordinary application sends add exactly three without claiming DDM coverage |
 | `cpp-tck.joined-federate-mom-interactions-sent-mim-attribute-contract` | Pure standard contract for initial, baseline-relative direct, and periodic joined-federate interactions-sent values |
 | `cpp-tck.joined-federate-mom-directed-interactions-received-mim-attribute` | Direct and periodic `HLAdirectedInteractionsReceived` checks distinguish an ordinary callback from directed callbacks and cross-check `HLAinteractionsReceived` |
 | `cpp-tck.joined-federate-mom-directed-interactions-received-mim-attribute-contract` | Pure standard contract for the directed receive subset, total interaction count, ordinary exclusion, periodic values, and teardown |
 | `cpp-tck.joined-federate-mom-directed-interactions-sent-mim-attribute` | Direct and periodic `HLAdirectedInteractionsSent` values distinguish ordinary from directed sends and cross-check `HLAinteractionsSent` |
 | `cpp-tck.joined-federate-mom-directed-interactions-sent-mim-attribute-contract` | Pure standard contract for the directed-send scalar, total-send cross-check, periodic reports, and no-region scope |
 | `cpp-tck.joined-federate-mom-directed-interactions-received-counts-contract` | Pure standard C++ contract for joined-federate `HLArequestDirectedInteractionsReceived`/`HLAreportDirectedInteractionsReceived` buckets, directed-versus-ordinary filtering, nested counts, and transportation-change confirmation |
 | `cpp-tck.joined-federate-mom-directed-interactions-sent-counts-contract` | Pure standard C++ contract for joined-federate `HLArequestDirectedInteractionsSent`/`HLAreportDirectedInteractionsSent` buckets, directed-versus-ordinary filtering, nested counts, and transportation-change confirmation |
 | `cpp-tck.joined-federate-mom-reflections-received-counts-contract` | Pure standard C++ contract for joined-federate `HLArequestReflectionsReceived`/`HLAreportReflectionsReceived` buckets, nested counts, and attribute-transportation confirmation |
 | `cpp-tck.joined-federate-mom-reflection-counts-contract` | Pure standard C++ contract for joined-federate direct and periodic `HLAobjectInstancesReflected`/`HLAreflectionsReceived` counts, timestamped reflections, and time-advance callbacks |
 | `cpp-tck.joined-federate-mom-time-state-durations-contract` | Pure standard C++ contract for joined-federate direct and periodic `HLAtimeGrantedTime`/`HLAtimeAdvancingTime` durations, `HLAinteger32BE` decoding, and MOM reflection metadata |
 | `cpp-tck.joined-federate-mom-interactions-sent-counts-contract` | Pure standard C++ contract for joined-federate `HLArequestInteractionsSent`/`HLAreportInteractionsSent` buckets, nested counts, and transportation-change confirmation |
  | `cpp-tck.service-report-interaction-failure` | Standard MOM failure reports for invalid ordinary interaction class, parameter, and publication inputs, including typed report arguments and no application callback |
  | `cpp-tck.service-report-interaction-failure-contract` | Standard adapter-backed ordinary interaction service-report failure contract using the official MIM and interaction callbacks |
  | `cpp-tck.service-report-interaction-contract` | Standard adapter-backed ordinary interaction service-report contract using the official MIM and interaction callbacks |
   | `cpp-tck.service-report-receive-order-interaction` | Standard MOM service report paired with ordinary receive-order interaction delivery, including callback-model timing and application metadata |
   | `cpp-tck.service-report-receive-order-interaction-contract` | Standard adapter-backed receive-order interaction service-report contract using the official MIM and separate application/report callbacks |
    | `cpp-tck.service-report-timestamped-directed-interaction` | Standard MOM service report paired with time-regulated timestamped directed-interaction delivery, typed retraction identity, target routing, and callback-before-grant ordering |
    | `cpp-tck.service-report-timestamped-directed-interaction-contract` | Standard adapter-backed timestamped directed-interaction service-report contract using the official MIM, logical-time API, and separate application/report callbacks |
    | `cpp-tck.service-report-timestamped-attribute-update` | Standard MOM service report paired with time-regulated timestamped `UpdateAttributeValues`, type-62 `MessageRetractionReturn`, supplied type-33 `Retract` handle, and reflection-before-grant ordering |
    | `cpp-tck.service-report-timestamped-attribute-update-contract` | Standard adapter-backed timestamped attribute-update service-report contract using the official MIM, logical-time API, and separate application/report callbacks |
    | `cpp-tck.service-report-timestamped-delete-object-instance` | Standard MOM service report paired with time-regulated timestamped `DeleteObjectInstance`, typed timestamp/retraction arguments, and removal-before-grant ordering |
    | `cpp-tck.service-report-timestamped-delete-object-instance-contract` | Standard adapter-backed timestamped object-deletion service-report contract using the official MIM, logical-time API, and separate application/report callbacks |
   | `cpp-tck.service-report-interlock` | Standard MOM service-reporting switch and HLAreportServiceInvocation active/passive subscription interlocks, including recovery after unsubscribe |
  | `cpp-tck.service-report-interlock-contract` | Standard adapter-backed service-reporting interlock contract using the official MIM and public switch/subscription APIs |
  | `cpp-tck.federate-service-reporting-mom-switch` | Standard federate-level HLAsetSwitches changes for Service Reporting, read back through the public switch getter |
  | `cpp-tck.federate-service-reporting-mom-switch-contract` | Pure standard C++ contract for the federate MOM Service Reporting switch |
  | `cpp-tck.federate-service-reporting-mim-attribute` | Direct requests and conditional MOM reflections for `HLAserviceReporting` after standard API change and restoration |
  | `cpp-tck.federate-service-reporting-mim-attribute-contract` | Pure standard contract for typed switch values and conditional reflection metadata |
  | `cpp-tck.federate-object-class-relevance-advisory-mim-attribute` | Direct requests and conditional MOM reflections for `HLAobjectClassRelevanceAdvisory` after standard API change and restoration |
  | `cpp-tck.federate-object-class-relevance-advisory-mim-attribute-contract` | Pure standard contract for typed object-class advisory values and conditional reflection metadata |
  | `cpp-tck.federate-attribute-relevance-advisory-mim-attribute` | Direct requests and conditional MOM reflections for `HLAattributeRelevanceAdvisory` after standard API change and restoration |
  | `cpp-tck.federate-attribute-relevance-advisory-mim-attribute-contract` | Pure standard contract for typed attribute advisory values and conditional reflection metadata |
  | `cpp-tck.federate-attribute-scope-advisory-mim-attribute` | Direct requests and conditional MOM reflections for `HLAattributeScopeAdvisory` after standard API change and restoration |
  | `cpp-tck.federate-attribute-scope-advisory-mim-attribute-contract` | Pure standard contract for typed scope advisory values and conditional reflection metadata |
  | `cpp-tck.federate-interaction-relevance-advisory-mim-attribute` | Direct requests and conditional MOM reflections for `HLAinteractionRelevanceAdvisory` after standard API change and restoration |
  | `cpp-tck.federate-interaction-relevance-advisory-mim-attribute-contract` | Pure standard contract for typed interaction advisory values and conditional reflection metadata |
  | `cpp-tck.federate-exception-reporting-mom-switch` | Standard federate-level HLAsetSwitches changes for Exception Reporting, with neighboring switch isolation |
  | `cpp-tck.federate-exception-reporting-mom-switch-contract` | Pure standard C++ contract for the federate MOM Exception Reporting switch |
  | `cpp-tck.federate-exception-reporting-mim-attribute` | Direct requests and conditional MOM reflections for `HLAexceptionReporting` after standard API change and restoration |
  | `cpp-tck.federate-exception-reporting-mim-attribute-contract` | Pure standard contract for typed switch values and conditional reflection metadata |
  | `cpp-tck.federate-exception-report-delivery` | Standard HLAreportException callback when enabled, suppression when disabled, exact member handle, typed payloads, and reliable RTI origin |
  | `cpp-tck.federate-exception-report-delivery-contract` | Pure standard C++ contract for standard MIM Exception Reporting delivery and switch gating |
  | `cpp-tck.federate-mom-exception-report-delivery` | Malformed HLAresignAction and HLAswitch values each report through standard HLAreportMOMexception with HLAparameterError true |
  | `cpp-tck.federate-mom-exception-report-delivery-contract` | Pure standard C++ contract for malformed-parameter HLAreportMOMexception cases |
  | `cpp-tck.federate-mom-exception-missing-parameter` | Omission of HLAsyncPointName from HLArequestSynchronizationPointStatus produces HLAreportMOMexception with HLAparameterError true |
  | `cpp-tck.federate-mom-exception-missing-parameter-contract` | Pure standard C++ contract for missing-parameter HLAreportMOMexception delivery |
  | `cpp-tck.federation-mom-exception-missing-fom-module-indicator` | Omission of HLAFOMmoduleIndicator from federation-level HLArequestFOMmoduleData produces HLAreportMOMexception with HLAparameterError true |
  | `cpp-tck.federation-mom-exception-missing-fom-module-indicator-contract` | Pure standard C++ contract for missing-indicator HLAreportMOMexception delivery |
  | `cpp-tck.federate-mom-fom-module-content-report` | Requests an adapter-supplied FOM module from a distinct joined federate and verifies the standard module indicator, XML content, and reliable report |
  | `cpp-tck.federate-mom-fom-module-content-report-contract` | Pure standard C++ contract for federate-scoped HLArequestFOMmoduleData/HLAreportFOMmoduleData |
  | `cpp-tck.federate-mom-object-instance-information` | Verifies owned, known-but-unowned, and NULL HLAreportObjectInstanceInformation response shapes, including nested attribute-handle-list decoding |
  | `cpp-tck.federate-mom-object-instance-information-contract` | Pure standard C++ contract for object-information MOM reports before and after local deletion |
  | `cpp-tck.federate-mom-publication-query` | Verifies published object class/attribute and interaction class reports plus the required empty directed-interaction publication report |
  | `cpp-tck.federate-mom-publication-query-contract` | Pure standard C++ contract for federate MOM publication reports and the directed-publication NULL response |
  | `cpp-tck.federate-mom-multiple-directed-publication-query` | Verifies one MIM directed-publication report per adapter-selected object class and the aggregate class count |
  | `cpp-tck.federate-mom-multiple-directed-publication-query-contract` | Pure standard C++ contract for directed-publication reports across object classes |
  | `cpp-tck.federate-mom-multiple-directed-publication-partial-unpublish-query` | Uses a 2025 FDD-valid derived object class with one inherited and one class-specific directed interaction; removes the inherited interaction and verifies the class-specific interaction and distinct base-class publication remain |
  | `cpp-tck.federate-mom-multiple-directed-publication-partial-unpublish-query-contract` | Pure IEEE 1516.1-2025 C++ contract for standard MIM publication reports after set-based partial unpublication across an inherited directed interaction |
  | `cpp-tck.federate-mom-interaction-class-whole-unpublication-query` | Unpublishes the adapter-selected ordinary interaction class and verifies the exact MIM empty-list response |
  | `cpp-tck.federate-mom-interaction-class-partial-unpublication-query` | Unpublishes one of two adapter-selected ordinary interaction classes and verifies the one-class report |
  | `cpp-tck.federate-mom-multiple-interaction-class-full-unpublication-query` | Unpublishes both adapter-selected ordinary interaction classes and verifies the exact IEEE 1516.2-2025 NULL response |
  | `cpp-tck.federate-mom-multiple-interaction-class-full-unpublication-query-contract` | Pure IEEE 1516.1-2025 C++ contract for full ordinary interaction unpublication and the standard MIM empty-list response |
  | `cpp-tck.interaction-publication-send-transition` | Delivers an ordinary interaction while published, requires the exact 2025 `InteractionClassNotPublished` exception after unpublication, then verifies delivery recovers after republishing |
  | `cpp-tck.interaction-publication-send-transition-contract` | Pure IEEE 1516.1-2025 contract for send delivery, withdrawal rejection, and republish recovery |
  | `cpp-tck.federate-mom-multiple-directed-publication-full-unpublish-query` | Removes every remaining directed publication after the populated and partial states, then verifies the exact IEEE 1516.2-2025 zero-class NULL response while ordinary publications remain |
  | `cpp-tck.federate-mom-multiple-directed-publication-full-unpublish-query-contract` | Pure IEEE 1516.1-2025 C++ contract for class-scoped full unpublish and the standard MIM directed-publication NULL response |
  | `cpp-tck.federate-mom-multiple-directed-subscription-full-unsubscribe-query` | Removes the remaining directed subscription after populated and partial states, then verifies the exact IEEE 1516.2-2025 zero-class NULL response while ordinary subscription reports remain |
  | `cpp-tck.federate-mom-multiple-directed-subscription-full-unsubscribe-query-contract` | Pure IEEE 1516.1-2025 C++ contract for class-scoped full unsubscribe and the standard MIM directed-subscription NULL response |
  | `cpp-tck.federate-mom-subscription-query` | Verifies an active object-attribute subscription, active interaction subscriptions, and the required empty directed-interaction subscription report |
  | `cpp-tck.federate-mom-subscription-query-contract` | Pure standard C++ contract for federate MOM subscription reports |
  | `cpp-tck.federate-mom-passive-subscription-query` | Verifies a passive object-attribute subscription, active interaction subscription, and required empty directed-interaction report |
  | `cpp-tck.federate-mom-passive-subscription-query-contract` | Pure standard C++ contract for passive federate MOM subscription reporting |
  | `cpp-tck.federate-mom-passive-interaction-subscription-query` | Verifies an active object-attribute subscription, passive interaction subscription, and required empty directed-interaction report |
  | `cpp-tck.federate-mom-passive-interaction-subscription-query-contract` | Pure standard C++ contract for passive interaction subscription reporting |
  | `cpp-tck.federate-mom-passive-interaction-subscription-activation-query` | Verifies the standard MIM reports a passive interaction subscription as inactive, then active after the standard service changes its state |
  | `cpp-tck.federate-mom-passive-interaction-subscription-activation-query-contract` | Pure IEEE 1516.1-2025 C++ contract for interaction-subscription state transition reporting |
  | `cpp-tck.federate-mom-multiple-interaction-subscription-query` | Verifies the MIM reports exactly two interaction classes with distinct active and passive states |
  | `cpp-tck.federate-mom-multiple-interaction-subscription-query-contract` | Pure IEEE 1516.1-2025 C++ contract for mixed active/passive interaction-subscription reports |
  | `cpp-tck.federate-mom-multiple-interaction-subscription-unsubscribe-query` | Removes the passive MIM interaction subscription, then verifies the MIM retains only the active application interaction |
  | `cpp-tck.federate-mom-multiple-interaction-subscription-unsubscribe-query-contract` | Pure IEEE 1516.1-2025 C++ contract for partial interaction unsubscription reporting |
  | `cpp-tck.federate-mom-multiple-interaction-subscription-full-unsubscribe-query` | Unsubscribes the remaining active interaction and verifies the standard MIM empty-list NULL response |
  | `cpp-tck.federate-mom-multiple-interaction-subscription-full-unsubscribe-query-contract` | Pure IEEE 1516.1-2025 C++ contract for the final interaction-subscription NULL report |
  | `cpp-tck.federate-mom-exception-report-service-precondition` | Service Reporting enablement failure while subscribed to HLAreportServiceInvocation reports HLAparameterError false |
  | `cpp-tck.federate-mom-exception-report-service-precondition-contract` | Pure standard C++ contract for the Service Reporting MOM precondition report |
  | `cpp-tck.federate-send-service-reports-to-file-mom-switch` | Standard federate-level HLAsetSwitches changes for the service-report destination switch without activating report emission |
  | `cpp-tck.federate-send-service-reports-to-file-mom-switch-contract` | Pure standard C++ contract for the federate MOM Send Service Reports to File switch |
  | `cpp-tck.federate-automatic-resign-action-mom-switch` | Standard federate-level HLAsetSwitches updates for HLAautomaticResignAction using official enum encoding and restoring the initial directive |
  | `cpp-tck.federate-automatic-resign-action-mom-switch-contract` | Pure standard C++ contract for the federate MOM Automatic Resign Action switch |
  | `cpp-tck.federate-automatic-resign-action-mim-attribute` | Direct requests and conditional MOM reflections for `HLAautomaticResignAction` after standard API change and restoration |
  | `cpp-tck.federate-automatic-resign-action-mim-attribute-contract` | Pure standard contract for typed resign-action values and conditional reflection metadata |
  | `cpp-tck.service-report-synchronization` | Standard MOM service reports for synchronization-point registration, confirmation, announcement, achievement, and completion callbacks |
| `cpp-tck.service-report-synchronization-contract` | Standard adapter-backed synchronization service-report contract using the official MIM and synchronization callbacks |
| `cpp-tck.service-report-regional-interaction` | Standard MOM service-report callback for regional `SendInteractionWithRegions`, paired with overlap-qualified regional application delivery and conveyed source-region metadata |
| `cpp-tck.service-report-regional-interaction-contract` | Pure standard C++ contract for successful regional interaction service reporting, typed MOM invocation metadata, and overlap-qualified delivery using adapter-supplied MIM/DDM inputs |
| `cpp-tck.service-report-regional-interaction-subscription` | Standard MOM service-report callbacks for regional `SubscribeInteractionClassWithRegions` and `UnsubscribeInteractionClassWithRegions`, including the passive-subscription indicator, typed association arguments, serial progression, and standard MIM/DDM setup |
| `cpp-tck.service-report-regional-interaction-subscription-contract` | Pure standard C++ contract for regional interaction subscription/unsubscription reports, passive state, typed associations, serial progression, and adapter-supplied MIM/DDM inputs |
| `cpp-tck.service-report-object-attribute-declaration` | Standard MOM service reports for ordinary object-attribute publish/subscribe/unsubscribe calls; includes Table 5 r008's two-handle `AttributeHandleSet` array encoding |
| `cpp-tck.service-report-object-attribute-declaration-contract` | Standard C++ contract twin for object-attribute publication/declaration service reports, including typed handle-set arguments and serial progression |
| `cpp-tck.service-report-associate-regions-for-updates` | Successful Associate and Unassociate reports encode the same two ordered `AttributeRegionAssociation` records; a foreign-owned region also checks the declared exception and failure report. Direct §11.5.1 mappings remain limited to Table 5 rows r007 and r010 |
| `cpp-tck.service-report-associate-regions-for-updates-contract` | Standard API contract twin for the two-association list and foreign-owned-region failure-report checks; direct mappings remain limited to Table 5 rows r007 and r010 |
| `cpp-tck.service-report-directed-interaction-declaration` | Standard MOM service reports for failed and successful directed `SubscribeObjectClassDirectedInteractions` and `UnsubscribeObjectClassDirectedInteractions` declarations, including whole-class unsubscribe |
| `cpp-tck.service-report-directed-interaction-declaration-contract` | Pure standard C++ contract for typed directed object-class interaction declaration service reports, including invalid-handle failures, universal indicators, null returns, exceptions, and serial progression |
| `cpp-tck.service-report-directed-interaction-publication` | Standard MOM service reports for failed and successful directed `PublishObjectClassDirectedInteractions` and `UnpublishObjectClassDirectedInteractions` declarations, including whole-class unpublish |
| `cpp-tck.service-report-directed-interaction-publication-contract` | Pure standard C++ contract for typed directed object-class interaction publication service reports, including invalid-handle failures, selective sets, null returns, exceptions, and serial progression |
| `cpp-tck.service-report-interaction-publication` | Standard MOM service reports for failed and successful ordinary `PublishInteractionClass` and `UnpublishInteractionClass` declarations |
| `cpp-tck.service-report-interaction-publication-contract` | Pure standard C++ contract for typed ordinary interaction-class publication service reports, including invalid-handle failures, null returns, exceptions, and serial progression |
| `cpp-tck.service-report-interaction-subscription` | Standard MOM service reports for failed and successful ordinary `SubscribeInteractionClass` and `UnsubscribeInteractionClass` declarations; its passive-subscription Boolean is directly mapped only to Table 5 row r012 (§11.5.1) |
| `cpp-tck.service-report-interaction-subscription-contract` | Pure standard C++ contract for typed ordinary interaction-class subscription service reports, including invalid-handle failures, passive indicators, null returns, exceptions, and serial progression |
| `cpp-tck.service-report-regional-interaction-failure` | Standard MOM failure reports for invalid regional interaction class, parameter, and region inputs, including typed report arguments and no application callback |
| `cpp-tck.service-report-regional-interaction-failure-contract` | Standard adapter-backed regional interaction service-report failure contract using the official MIM, DDM, and interaction callbacks |
| `cpp-tck.service-report-attribute-update` | Standard MOM report for successful `UpdateAttributeValues`; asserts Table 5 row r011’s binary attribute payload as Base64 `AQI=` (directly mapped only to §11.5.1 row r011) |
| `cpp-tck.service-report-attribute-update-contract` | Standard adapter-backed ordinary attribute-update service-report contract using the official MIM and object callbacks |
| `cpp-tck.service-report-attribute-update-failure` | Standard MOM failure reports for unknown-object and undefined-attribute `UpdateAttributeValues`, including typed arguments, serial progression, and no reflection callback |
| `cpp-tck.service-report-attribute-update-failure-contract` | Standard adapter-backed ordinary attribute-update service-report failure contract using the official MIM and object callbacks |
| `cpp-tck.service-report-timestamped-attribute-update-failure` | Standard MOM failure reports for unknown-object, undefined-attribute, and invalid-logical-time timestamped `UpdateAttributeValues`, including the optional timestamp argument and no reflection callback |
| `cpp-tck.service-report-timestamped-attribute-update-failure-contract` | Standard adapter-backed timestamped attribute-update service-report failure contract using the official MIM, logical-time, and object callbacks |
| `cpp-tck.service-report-timestamped-interaction` | Standard MOM service-report callback for successful timestamped ordinary interaction delivery, paired with constrained time advancement and retraction metadata |
| `cpp-tck.service-report-timestamped-interaction-contract` | Standard adapter-backed timestamped interaction service-report contract using the official MIM, logical-time, and interaction callbacks |
| `cpp-tck.service-report-timestamped-interaction-failure` | Standard MOM failure reports for invalid timestamped interaction class, parameter, and logical-time inputs, including the optional timestamp argument and no application callback |
| `cpp-tck.service-report-timestamped-interaction-failure-contract` | Standard adapter-backed timestamped interaction service-report failure contract using the official MIM, logical-time, and interaction callbacks |
| `cpp-tck.service-report-timestamped-delete-object-instance-failure` | Standard MOM failure reports for unknown-object and invalid-logical-time timestamped `DeleteObjectInstance`, including the optional timestamp argument and no removal callback |
| `cpp-tck.service-report-timestamped-delete-object-instance-failure-contract` | Standard adapter-backed timestamped object-deletion service-report failure contract using the official MIM, logical-time, and object callbacks |
| `cpp-tck.service-report-request-attribute-value-update` | Standard MOM service-report callback for successful known-object and object-class attribute-value requests, paired with the standard provider callbacks |
| `cpp-tck.service-report-request-attribute-value-update-contract` | Standard adapter-backed RequestAttributeValueUpdate service-report contract using the official MIM, object, attribute, and provider callbacks |
| `cpp-tck.service-report-release-multiple-object-instance-names` | Standard MOM service-report callback for successful multiple object-name release after a standard multiple-reservation-success callback |
| `cpp-tck.service-report-release-multiple-object-instance-names-contract` | Standard adapter-backed multiple object-name release service-report contract using the official MIM and reservation callbacks |
| `cpp-tck.service-report-release-object-instance-name` | Standard MOM service-report callback for successful object-name release after a standard reservation-success callback |
| `cpp-tck.service-report-release-object-instance-name-contract` | Standard adapter-backed object-name release service-report contract using the official MIM and reservation callbacks |
| `cpp-tck.service-report-reserve-object-instance-name` | Standard MOM service-report callback for successful object-name reservation, paired with the standard reservation-success callback and seven-parameter report contract |
| `cpp-tck.service-report-reserve-object-instance-name-contract` | Standard adapter-backed object-name reservation service-report contract using the official MIM and reservation callbacks |
| `cpp-tck.service-report-register-object-instance` | Standard MOM service-report callback for successful object registration, paired with ordinary discovery delivery and the seven-parameter report contract |
| `cpp-tck.service-report-register-object-instance-contract` | Standard adapter-backed ordinary object-registration service-report contract using the official MIM and discovery callback |
| `cpp-tck.service-report-local-delete-object-instance` | Standard MOM service-report callback for successful local object deletion, including service identity, type, success, exception, serial, transport, and callback metadata |
| `cpp-tck.service-report-local-delete-object-instance-contract` | Standard adapter-backed local object-deletion service-report contract using the official MIM and object callbacks |
| `cpp-tck.service-report-local-delete-object-instance-failure` | Standard MOM failure reports for invalid and stale local object deletion, including failure status, exception, returned-argument encoding, serial progression, and cleanup |
| `cpp-tck.service-report-local-delete-object-instance-failure-contract` | Standard adapter-backed local object-deletion failure-report contract using the official MIM, object, and standard data-element callbacks |
| `cpp-tck.attribute-value-update-request-baseline` | Ordinary object-instance Request Attribute Value Update solicitation, exact current-owner callback metadata, request-tag propagation, and requester-owned/unowned suppression |
| `cpp-tck.attribute-value-update-request-baseline-contract` | Standard adapter-backed object-instance Request Attribute Value Update contract for ordinary publication, subscription, registration, provider solicitation, and cleanup |
| `cpp-tck.object-class-attribute-value-update-request-baseline` | Object-class Request Attribute Value Update expansion over concrete subclass instances, exact per-object owner callbacks, inherited-attribute filtering, and requester-owned suppression |
| `cpp-tck.object-class-attribute-value-update-request-baseline-contract` | Standard adapter-backed object-class Request Attribute Value Update contract over concrete subclass instances and provider callbacks |
| `cpp-tck.attribute-value-update-response` | Ordinary attribute-value request/response metadata, provider callback ordering, returned value/tag, reliable transport, producer identity, and empty region metadata |
| `cpp-tck.attribute-value-update-response-contract` | Standard adapter-backed ordinary attribute-value request, provider response, Update/Reflect metadata, transportation identity, and cleanup contract |
| `cpp-tck.attribute-value-update-request-multi-requester` | Two active requesters preserve independent Request Attribute Value Update tags, receive separate provider callbacks without loopback, and receive the provider response fan-out |
| `cpp-tck.attribute-value-update-request-multi-requester-contract` | Standard adapter-backed contract for independent ordinary value requests and response fan-out across two active subscribers |
| `cpp-tck.service-report-delete-object-instance` | Standard MOM service-report callback for successful object deletion, paired with ordinary removal delivery and the same seven-parameter report contract |
| `cpp-tck.service-report-delete-object-instance-contract` | Standard adapter-backed ordinary object-deletion service-report contract using the official MIM and removal callback |
| `cpp-tck.service-report-delete-object-instance-failure` | Standard MOM failure reports for invalid and stale object deletion, including failure status, exception, returned-argument encoding, serial progression, and removal cleanup |
| `cpp-tck.service-report-delete-object-instance-failure-contract` | Standard adapter-backed object-deletion failure-report contract using the official MIM, object, and standard data-element callbacks |
| `java-tck.logical-time-factory` | Pre-connect and pre-join `getTimeFactory` lifecycle boundaries, standard `HLAinteger64Time`/`HLAfloat64Time` value and factory checks, concrete time/interval copy and assignment independence, zero/epsilon mutators, interval differences, direct interval encoding, default/named/unknown logical-time factory selection, adapter-selected logical-time values and zero/epsilon intervals, public `HLAlogicalTime`/`HLAlogicalTimeInterval` data-element round trips, nested-buffer boundaries, clone/copy independence, incompatible-type rejection, variable-length and direct-buffer encode/decode parity, encoded-length checks, truncated-buffer rejection, boundary transitions, comparison, interval arithmetic/order, and logical-time lower-bound behavior |
| `java-tck.time-advance` | Time-service `NotConnected`/`FederateNotExecutionMember` boundaries, Time Regulation/Constrained roles, pre-membership lookahead boundaries, logical-time and lookahead queries, deferred lookahead decrease, all alternate advance entry points, asynchronous-delivery controls, Time Advance Request/Grant, standard duplicate-role, in-progress, backward-time, and duplicate-disable failure boundaries, and role shutdown |
| `cpp-tck.time-advance-contract` | Standard adapter-backed time-role, logical-time query, advance, asynchronous-delivery, grant, and negative-boundary contract; under `HLA_EVOKED`, verifies both federates retain their prior logical time while their advance requests are pending, until Time Advance Grant is dispatched |
| `cpp-tck.modify-lookahead` | Query and modify the standard time-regulation lookahead, including pre-regulation failures, valid increase, incompatible-interval rejection, evoked-mode rejection during a pending advance, deferred decrease, and post-grant application |
| `cpp-tck.modify-lookahead-contract` | Pure standard C++ contract for Query Lookahead and Modify Lookahead, including per-grant gradual decrease and the zero-lookahead boundary |
| `cpp-tck.modify-lookahead-service-report-contract` | Standard MOM report of an accepted deferred Modify Lookahead request; the observer receives it through `HLAreportServiceInvocation` |
| `java-tck.support-services` | Full public federate, object, attribute, interaction, parameter, object-instance, and dimension name/handle lookup in both directions with pre-connect/pre-join lifecycle boundaries, standard invalid-name/handle boundaries, order/transport/update-rate/normalization lookup lifecycle boundaries, all public handle decoder lifecycle boundaries, ordinary handle encode/decode, direct-buffer and `VariableLengthData&` handle encoding, encoded-length and truncated-buffer checks, copied-handle equality/hash/ordering stability, valid `AttributeHandleSet` copy/assignment/lookup/erase semantics, independent `AttributeHandleValueMap` and `ParameterHandleValueMap` value storage, normalization stability, available-dimension boundaries, and order/transportation handles |
| `cpp-tck.support-services-contract` | Standard adapter-backed support-service contract for public lookup, normalization, handle encoding/decoding, available dimensions, order, transportation, update-rate, and lifecycle-boundary behavior |
| `cpp-tck.handle-normalization-membership-boundaries` | For the standard service-group normalizer and all four handle-normalization services, checks `NotConnected` before connect and `FederateNotExecutionMember` before join and after resignation while connected; peer handles are valid (§§10.29–10.33) |
| `cpp-tck.handle-normalization-membership-boundaries-contract` | Standard contract twin for the five normalization-service call-state boundaries; does not assert provider-specific normalized values or encodings |
| `cpp-tck.standard-order-and-transportation-lookups` | Independently selectable portable mandatory order and transportation lookup lifecycle, round-trip, cross-federate stability, invalid-input, and cleanup slice |
| `cpp-tck.standard-order-and-transportation-lookups-contract` | Standard adapter-backed mandatory order and transportation lookup contract across lifecycle admission, round trips, invalid inputs, and cleanup |
| `java-tck.declaration-management` | Pre-connect and pre-join lifecycle boundaries for object and interaction declarations, ordinary object publication/subscription, active and passive declarations, interaction publication/subscription, withdrawal, and invalid-class/attribute failure boundaries |
| `cpp-tck.declaration-management-contract` | Standard adapter-backed declaration-management contract for object and interaction publication, active/passive subscription, withdrawal, lifecycle boundaries, and invalid-handle failures |
| `cpp-tck.base-subscription-rejects-derived-only-attribute` | Reject a derived-only attribute in a base-class subscription with `AttributeNotDefined` (§5.8); Java parity: `java-tck.base-subscription-rejects-derived-only-attribute`; installed-package MinGW/Ninja gate passed under both callback models |
| `cpp-tck.base-subscription-rejects-derived-only-attribute-contract` | Positive controls for valid base/derived subscriptions, followed by the same §5.8 rejection; installed-package MinGW/Ninja gate passed under both callback models |
| `cpp-tck.base-publication-rejects-derived-only-attribute` | IEEE 1516.1-2025 §5.1.2(a): valid base/derived publication controls, then reject the derived-only attribute on the base class; `AttributeNotDefined` is the official C++ API exception assertion, not an exception type prescribed by that clause; Java parity: `java-tck.base-publication-rejects-derived-only-attribute`; installed-package evidence is not a conformance claim |
| `java-tck.object-management` | Pre-connect and pre-join registration, deletion, and object-name reservation lifecycle boundaries, ordinary and named registration/discovery, invalid-class/unreserved-name boundaries, unknown-object deletion, single and multiple name reservation lifecycle, value requests/responses with invalid class/attribute boundaries, local deletion, remote removal, and resign-time cleanup |
| `cpp-tck.object-management-contract` | Standard adapter-backed ordinary object-management contract for registration/discovery, single and multiple name reservation, named registration, identity lookups, value requests/responses, local/remote deletion, and negative boundaries |
| `cpp-tck.resign-delete-objects` | Resign-time deletion of a delete-privileged object, `NO_ACTION` ownership rejection, ordinary removal delivery, producer/tag metadata, and post-removal name invalidation |
| `cpp-tck.resign-delete-objects-contract` | Standard adapter-backed resign-time object deletion contract for ownership failure, removal delivery, metadata, and cleanup |
| `cpp-tck.resign-unconditional-divestiture` | Unconditional resign-time divestiture of the value and delete-privilege attributes, ownership-assumption delivery, surviving-federate acquisition, and acquisition metadata |
| `cpp-tck.resign-unconditional-divestiture-contract` | Standard adapter-backed resign-time unconditional-divestiture contract for ownership transfer, acquisition, metadata, and cleanup |
| `cpp-tck.ownership-acquisition-while-owner-waits-for-new-owner` | In both callback models, verify exactly-once ownership confirmation and transfer after the old owner enters Waiting for a New Owner to be Found, plus terminal denial/cancellation outcomes (§7.8) |
| `cpp-tck.object-name-reservation-lifecycle` | Single and multiple object-name reservation and release, standard name validation, asynchronous contention results, atomic mixed-set release, reuse after release, and resignation cleanup |
| `cpp-tck.object-name-reservation-lifecycle-contract` | Standard adapter-backed object-instance name reservation lifecycle contract for single and multiple reservation/release, contention, reuse, callbacks, and resignation cleanup |
| `cpp-tck.final-federate-resignation-cleanup` | Final-federate `NO_ACTION` resignation cleanup, object-name release, rejoin, reservation success, and named-registration reuse |
| `cpp-tck.final-federate-resignation-cleanup-contract` | Standard adapter-backed final-federate resignation cleanup contract for name release, rejoin, and named-registration reuse |
| `cpp-tck.object-registration-discovery-lifecycle` | Rich-FOM hierarchy-aware registration/discovery, exact and superclass subscription identity, evoked callback cancellation, late subscription discovery, stable identity lookup, and duplicate-discovery suppression |
| `cpp-tck.object-registration-discovery-lifecycle-contract` | Standard adapter-backed object registration/discovery contract for declaration, registration, discovery, class/name/instance lookups, callback servicing, and lifecycle boundaries |
| `cpp-tck.object-registration-service-boundaries` | Object-registration pre-connect and pre-join failures, standard discovery identity, local deletion, and post-deletion lookup boundaries |
| `cpp-tck.object-registration-service-boundaries-contract` | Pure standard C++ contract for object-registration service boundaries, discovery identity, local deletion, and lookup cleanup |
| `cpp-tck.object-registration-discovery-multi-recipient` | Two active subscribers discover two ordinary registered objects, preserve object name/handle/class identity, and exclude the registering owner from discovery callbacks |
| `cpp-tck.object-registration-discovery-multi-recipient-contract` | Standard adapter-backed ordinary object registration/discovery fan-out contract across two active subscribers with owner loopback suppression |
| `cpp-tck.named-registration` | Standard object-name reservation/release, multiple-name reservation, named registration, discovery and identity lookup, reservation contention, failed-registration reuse, and callback-model parity |
| `cpp-tck.named-registration-contract` | Standard adapter-backed named object-registration contract for reservation/release and reuse, multiple-name lifecycle, discovery and identity lookup, contention, and invalid-name boundaries |
| `cpp-tck.named-registration-multi-recipient` | Two active subscribers discover two explicitly reserved/named objects, preserve object name/handle/class identity, and exclude the registering owner from discovery callbacks |
| `cpp-tck.named-registration-multi-recipient-contract` | Standard adapter-backed named object-registration fan-out contract across two active subscribers with owner loopback suppression |
| `cpp-tck.object-attribute-subscription-lifecycle-contract` | Standard adapter-backed ordinary object-attribute subscription lifecycle for passive/active discovery, reflection, downgrade/reactivation, unsubscription, and stable identity lookups |
| `cpp-tck.local-delete-object-instance` | Standard local object deletion boundaries, ownership protection, pending-acquisition protection, fresh-session deletion, rediscovery, and continued ordinary attribute reflection |
| `cpp-tck.local-delete-object-instance-contract` | Standard adapter-backed local object deletion contract for service boundaries, ownership protection, fresh-session deletion, rediscovery, stable identity, and continued ordinary reflection |
| `java-tck.attribute-interaction` | Pre-connect and pre-join ordinary interaction-send boundaries plus active and passive attribute Update/Reflect and interaction Send/Receive, values, parameters, tags, producer, and transportation |
| `cpp-tck.attribute-interaction-contract` | Standard adapter-backed ordinary attribute Update/Reflect and interaction Send/Receive contract with values, parameters, tags, producer identity, transportation, and lifecycle boundaries |
| `cpp-tck.attribute-multi-recipient-fifo` | Two active subscribers each receive ordinary attribute updates in producer send order, with owner exclusion and preserved object, attribute, tag, producer, and transportation metadata |
| `cpp-tck.attribute-multi-recipient-fifo-contract` | Standard adapter-backed ordinary attribute fan-out and receive-order FIFO contract across two active subscribers |
| `cpp-tck.ordinary-multi-attribute-subscription-projection` | One ordinary update containing two attributes is projected to both-, first-only-, and second-only subscribers, with selective updates, values, tags, producer, transportation, and owner-loopback checks |
| `cpp-tck.ordinary-multi-attribute-subscription-projection-contract` | Standard adapter-backed ordinary multi-attribute subscription projection contract using only the official API and an adapter-supplied FOM |
| `cpp-tck.ordinary-multi-attribute-value-update-request-response` | Full and selective ordinary multi-attribute value requests reach the provider with exact request tags and return exact reflected values with producer and transportation metadata |
| `cpp-tck.ordinary-multi-attribute-value-update-request-response-contract` | Standard adapter-backed ordinary multi-attribute Request Attribute Value Update and provider response contract using only the official API and an adapter-supplied FOM |
| `cpp-tck.receive-order-multi-attribute-update-callback-cancellation` | Promoted internal API-contract probe: a queued ordinary multi-attribute reflection is withdrawn before evoked callback servicing; no direct 2025 subsection mapping or conformance claim |
| `cpp-tck.receive-order-multi-attribute-update-callback-cancellation-contract` | Promoted internal API-contract twin using the official API and adapter-supplied FOM; no direct 2025 subsection mapping or conformance claim |
| `cpp-tck.object-removal-multi-recipient-fifo` | Two active subscribers each receive the owner’s ordinary object removal with preserved object, tag, and producer metadata, while the owner receives no loopback removal |
| `cpp-tck.object-removal-multi-recipient-fifo-contract` | Standard adapter-backed ordinary object-removal fan-out and owner-exclusion contract across two active subscribers |
| `cpp-tck.receive-order-object-removal-subscription-withdrawal` | A queued terminal object removal remains deliverable after one active subscriber withdraws before callback servicing, with immediate and evoked callback-model checks |
| `cpp-tck.receive-order-object-removal-subscription-withdrawal-contract` | Standard adapter-backed terminal object-removal delivery contract across subscription withdrawal and callback-model boundaries |
| `cpp-tck.resign-delete-objects-multi-recipient-fifo` | Publisher resignation with `DELETE_OBJECTS` delivers two ordinary removals to both active subscribers in producer order, with empty resign tags and no owner loopback |
| `cpp-tck.resign-delete-objects-multi-recipient-fifo-contract` | Standard adapter-backed resign-time object-removal fan-out and owner-exclusion contract across two active subscribers |
| `cpp-tck.order-type-controls` | Promoted standard-API pair covers negotiated ownership transfer after the old owner sets an instance to `TIMESTAMP`; the new owner’s `RECEIVE` class default governs its timestamped update, which arrives as receive-order with no retraction handle. This is partial behavior evidence for §8.25.3; RL-374’s four incomplete page-213 candidates remain unmapped. |
| `cpp-tck.order-type-controls-contract` | Contract twin repeats the ownership-transfer/new-owner-default observation plus the attribute and interaction order controls. Partial §8.25.3 paragraph evidence only; RL-374’s four candidate fragments remain unmapped and the rest of the paragraph is not claimed. |
| `cpp-tck.order-type-change` | Portable standard order-type controls: prospective defaults, per-object override, receive-order interaction control, timestamped delivery, order metadata, and retraction identity |
| `cpp-tck.order-type-change-contract` | Pure standard C++ contract for attribute and interaction order-type controls using only official API headers and the standard library |
  | `cpp-tck.receive-order-attribute-update-callback-cancellation` | In evoked mode, cancel a queued receive-order attribute reflection by unsubscribing before callback servicing; in immediate mode, verify delivery before the subscription is removed |
 | `cpp-tck.receive-order-attribute-update-callback-cancellation-contract` | Standard adapter-backed receive-order attribute-reflection cancellation contract across evoked and immediate callback boundaries |
| `cpp-tck.receive-order-attribute-update-receiver-resignation-fence-contract` | Adapter-backed standard API lifecycle scenario: delivers a tagged receive-order update before receiver resignation, then rejoins, discovers the existing object, and receives exactly one fresh update. It does not leave an update pending across resignation or assert stale-tag suppression or initial-value reflection after rejoin. Direct mappings are limited to discovery, resignation, update, and reflection; no conformance claim. |
 | `cpp-tck.receive-order-attribute-update` | Deliver two consecutive ordinary receive-order attribute updates in producer order, preserving reflection metadata and excluding publisher loopback |
 | `cpp-tck.receive-order-attribute-update-contract` | Pure standard C++ contract for ordinary receive-order attribute publication, discovery, reflection ordering, metadata, and teardown |
 | `cpp-tck.receive-order-interaction` | Deliver two consecutive ordinary receive-order interactions in producer order, preserving parameter, tag, producer, and transportation metadata without sender loopback |
 | `cpp-tck.receive-order-interaction-contract` | Pure standard C++ contract for ordinary receive-order interaction publication, subscription, delivery ordering, metadata, and teardown |
| `cpp-tck.receive-order-object-removal` | Deliver an ordinary object removal after discovery, preserving removal tag and producer metadata without publisher loopback |
| `cpp-tck.receive-order-object-removal-contract` | Pure standard C++ contract for ordinary object registration/discovery, deletion, removal metadata, and teardown |
| `cpp-tck.object-removal-order-classification` | At one time-constrained receiver, prove receive-order removal is released by either enabling asynchronous delivery or advancing time while it is disabled, then classify timestamped removal with time/order/retraction metadata and removal-before-grant |
| `cpp-tck.object-removal-order-classification-contract` | Standard adapter-backed contract for asynchronous-delivery and time-advance release of receive-order removal, plus timestamp-order object removal |
| `cpp-tck.object-deletion-service-boundaries` | Object-deletion pre-connect and pre-join failures, unknown-object rejection, local deletion, remote removal metadata, post-delete ownership-status rejection, resign-time deletion, and lookup cleanup |
| `cpp-tck.object-deletion-service-boundaries-contract` | Pure standard C++ contract for object-deletion service boundaries, removal metadata, former-owner status after deletion, and resignation cleanup |
| `cpp-tck.object-registration-service-boundaries` | Object-registration pre-connect and pre-join failures, publication/subscription boundaries, discovery, stable handle lookups, and standard cleanup |
| `cpp-tck.object-registration-service-boundaries-contract` | Pure standard C++ contract for object-registration service boundaries, discovery, handle lookups, and lifecycle cleanup |
| `cpp-tck.attribute-update-service-boundaries` | Ordinary active/passive attribute Update/Reflect, payload/tag/producer/transport metadata, and standard cleanup |
| `cpp-tck.attribute-update-service-boundaries-contract` | Pure standard C++ contract for ordinary attribute Update/Reflect service boundaries |
| `cpp-tck.interaction-service-boundaries` | Ordinary active/passive interaction Send/Receive, invalid-class rejection, payload/tag/producer/transport metadata, and standard cleanup |
| `cpp-tck.interaction-service-boundaries-contract` | Pure standard C++ contract for ordinary interaction Send/Receive service boundaries |
| `cpp-tck.attribute-value-request-service-boundaries` | Object-instance and object-class Request Attribute Value Update overloads, invalid handles, request tags, provider callbacks, responses, and reflection |
| `cpp-tck.attribute-value-request-service-boundaries-contract` | Pure standard C++ contract for Request Attribute Value Update service boundaries |
 | `cpp-tck.receive-order-interaction-callback-cancellation` | In evoked mode, cancel a queued receive-order interaction by unsubscribing before callback servicing; in immediate mode, verify delivery before the subscription is removed |
| `cpp-tck.receive-order-interaction-callback-cancellation-contract` | Standard adapter-backed receive-order interaction cancellation contract across evoked and immediate callback boundaries |
| `cpp-tck.interaction-subscription-lifecycle` | Passive ordinary interaction subscriptions suppress delivery, active replacement enables it without replay, downgrade suppresses later messages, and unsubscribe removes the declaration |
| `cpp-tck.interaction-subscription-lifecycle-contract` | Standard adapter-backed ordinary interaction subscription lifecycle contract for passive/active declarations, downgrade, reactivation, delivery, and unsubscription |
| `cpp-tck.interaction-publication-send-fence` | Whole-class unpublication makes `sendInteraction` fail with `InteractionClassNotPublished`; republication restores parameter delivery and standard metadata |
| `cpp-tck.interaction-publication-send-fence-contract` | Standard adapter-backed ordinary interaction publication, unpublication, send, republication, parameter delivery, and lifecycle contract |
| `cpp-tck.interaction-multi-recipient-fifo` | Two active subscribers each receive ordinary interactions in producer send order, with sender exclusion and preserved parameter, tag, producer, and transportation metadata |
| `cpp-tck.interaction-multi-recipient-fifo-contract` | Standard adapter-backed ordinary interaction fan-out and receive-order FIFO contract across two active subscribers |
| `cpp-tck.object-attribute-subscription-lifecycle` | Passive ordinary object-attribute subscriptions suppress discovery/reflection; active replacement discovers pre-existing and passively registered objects and filters initial and later multi-attribute reflections to the subscribed set; downgrade, reactivation, and unsubscribe preserve their delivery boundaries |
| `cpp-tck.attribute-unsubscribe-stops-reflection` | After a positive ordinary reflection, unsubscribe the tested attribute and verify later updates produce no reflection under HLA_EVOKED and HLA_IMMEDIATE |
| `cpp-tck.object-publication-registration-fence` | Whole-class unpublication fences object registration with `ObjectClassNotPublished`; republishing restores registration, discovery, and stable identity lookups |
| `cpp-tck.object-publication-registration-fence-contract` | Standard adapter-backed ordinary object publication and registration fence contract using official publication, subscription, registration, lookup, discovery, and lifecycle APIs |
| `cpp-tck.timestamped-interactions` | Timestamped Send/Receive, invalid interaction-class and retraction-handle boundaries, constrained grant delivery, timestamp/order metadata, retraction designators, and Request Retraction callbacks; Java focused parity for delivered/queued retraction: `java-tck.timestamped-interaction-retraction` |
| `cpp-tck.timestamped-interactions-contract` | Standard adapter-backed timestamped interaction and retraction contract using official time-role and interaction callbacks |
| `cpp-tck.timestamped-interaction-sender-regulation-transition` | With preferred TIMESTAMP order and the supplied timestamp fixed, verifies receive-order/no-retraction delivery before sender Time Regulation and queued TSO/valid-retraction delivery after enablement |
| `cpp-tck.timestamped-interaction-sender-regulation-transition-contract` | Focused standard adapter-backed contract for timestamped interaction order classification across the sender-role transition |
| `cpp-tck.interaction-fdd-preferred-order-default` | Timestamped sends retain the FDD-preferred order of Timestamp and Receive interaction classes without changing either default |
| `cpp-tck.interaction-fdd-preferred-order-default-contract` | Standard adapter-backed contract for direct §8.1.4 FDD-preferred interaction-order defaults |
| `cpp-tck.timestamped-interaction-source-resignation-contract` | Standard adapter-backed queued timestamped interaction source-resignation contract, including the post-resignation retraction boundary and preserved delivery metadata |
| `cpp-tck.timestamped-interaction-source-resignation-fanout-contract` | Standard adapter-backed timestamped interaction source-resignation fan-out contract with independent recipient TAR/NMR servicing and preserved per-recipient delivery metadata |
| `cpp-tck.timestamped-interaction-source-resignation` | A queued timestamped interaction remains deliverable after producer resignation, preserving parameter, tag, producer, time/order, transport, and retraction metadata before the recipient TAR grant |
| `cpp-tck.timestamped-interaction-source-resignation-fanout` | Queued timestamped interactions remain deliverable to each constrained recipient after producer resignation, using independent TAR/NMR frontiers and preserving payload, producer, time/order, and retraction metadata |
| `cpp-tck.timestamped-interaction-mixed-advances` | One queued timestamped interaction is delivered before Flush Queue, Time Advance Request Available, and Next Message Request Available grants, with callback ordering, logical-time queries, and retraction metadata; Java parity: `java-tck.timestamped-interaction-mixed-advances` |
| `cpp-tck.timestamped-interaction-mixed-advances-contract` | Standard adapter-backed timestamped interaction contract for mixed Flush Queue, Time Advance Request Available, and Next Message Request Available delivery |
| `cpp-tck.timestamped-interaction-flush-queue-future-input` | Future timestamped interactions are delivered before their Flush Queue grant with frontier metadata; the constrained regulator then sends at grant time plus lookahead and confirms its logical time is unchanged |
| `cpp-tck.timestamped-interaction-flush-queue-future-input-contract` | Standard adapter-backed Flush Queue future-input, frontier, post-grant send-bound, retraction, callback, and cleanup contract |
| `cpp-tck.flush-queue-grant-optimistic-time-equal-when-galt-nonlimiting` | Promoted primary for §8.12 page 200 l170: verifies GALT is strictly above FQR request time and actual FQG time, optimistic time, and queried logical time all equal the request; installed-package primary/contract evidence passed 4/4 across HLA_EVOKED/HLA_IMMEDIATE: `out/mgw/cpp-tck-time-constrained-retains-queued-tso-20261020/fqr-nonlimiting-galt-current-source-20261020.json/.xml` |
| `cpp-tck.flush-queue-grant-optimistic-time-equal-when-galt-nonlimiting-contract` | Promoted contract twin for the GALT-nonlimiting actual/optimistic FQG-time equality branch; no Java-runtime or provider-conformance claim |
| `cpp-tck.fqr-non-time-constrained-in-transit-tso` | IEEE 1516.1-2025 §8.1.6: a non-time-constrained requester receives a timestamped interaction in RECEIVE order before FQG while the time-regulating producer remains at its initial time; Java parity is deferred, with no elapsed-time bound or conformance claim |
| `cpp-tck.timestamped-interaction-tso-designator-terminalization` | All standard producer advance forms terminalize expired timestamped-interaction retraction handles without delivering to an idle constrained receiver |
| `cpp-tck.timestamped-interaction-tso-designator-terminalization-contract` | Standard adapter-backed timestamped interaction retraction-terminalization contract across all alternate advance forms |
| `cpp-tck.timestamped-interaction-cross-producer-order` | §8.1.5 same-producer interaction subset: two constrained receivers observe a late producer's timestamp-5 interaction before its timestamp-7 interaction despite send order 7 then 5; equal-timestamp ordering remains unconstrained and producer/tag identity is preserved; Java focused parity: `java-tck.timestamped-interaction-cross-producer-order` |
| `cpp-tck.timestamped-interaction-cross-producer-order-contract` | Standard adapter-backed timestamped interaction ordering contract across multiple producers and constrained recipients, with the §8.1.5 mapping limited to same-producer interaction ordering |
| `cpp-tck.timestamped-interaction-no-fanout` | Timestamped interaction sends return usable retraction handles and preserve terminal retraction behavior when no subscribing federate is eligible; Java focused parity: `java-tck.timestamped-interaction-no-fanout` |
| `cpp-tck.timestamped-interaction-no-fanout-contract` | Standard adapter-backed timestamped interaction no-fan-out and terminal-retraction contract |
| `cpp-tck.timestamped-interaction-retraction-fanout` | Delivered timestamped interaction copies produce Request Retraction callbacks while still-queued fan-out copies are suppressed, including post-resignation immediate delivery; Java focused parity: `java-tck.timestamped-interaction-retraction-fanout` |
| `cpp-tck.timestamped-interaction-retraction-fanout-contract` | Standard adapter-backed timestamped interaction delivered/queued retraction fan-out contract with recipient cleanup |
| `cpp-tck.timestamped-interaction-regulation-reenable` | Queued timestamped interaction survives Time Regulation disable/re-enable with changed lookahead, including Query Lookahead, grant ordering, metadata, and retraction; Java focused parity: `java-tck.timestamped-interaction-regulation-reenable` |
| `cpp-tck.timestamped-interaction-regulation-reenable-contract` | Standard adapter-backed timestamped interaction Time Regulation re-enable contract for changed lookahead, grant ordering, metadata, and retraction |
| `cpp-tck.timestamped-interaction-reenable` | Queued timestamped interaction survives Time Constrained disable/re-enable without early delivery; grant ordering, metadata, and terminal retraction are checked; Java focused parity: `java-tck.timestamped-interaction-reenable` |
| `cpp-tck.timestamped-interaction-reenable-contract` | Standard adapter-backed timestamped interaction Time Constrained re-enable contract for queued delivery, grant ordering, metadata, and retraction |
| `cpp-tck.timestamped-directed-interaction-reenable-contract` | Standard adapter-backed timestamped directed-interaction Time Constrained re-enable contract for target routing, grant ordering, metadata, and retraction |
| `cpp-tck.timestamped-directed-interaction-regulation-reenable` | Queued timestamped directed interaction survives Time Regulation disable/re-enable with changed lookahead, including target routing, Query Lookahead, grant ordering, metadata, and terminal retraction |
| `cpp-tck.timestamped-directed-interaction-regulation-reenable-contract` | Standard adapter-backed timestamped directed-interaction Time Regulation re-enable contract for target routing, changed lookahead, grant ordering, metadata, and retraction |
| `cpp-tck.timestamped-directed-interaction-source-resignation` | A queued timestamped directed interaction remains deliverable after producer resignation, preserving target, parameter, tag, producer, time/order, transport, and retraction metadata before the recipient TAR grant |
| `cpp-tck.timestamped-directed-interaction-source-resignation-fanout` | One queued timestamped directed interaction is delivered independently to two constrained recipients after producer resignation, preserving target, payload, producer, time/order, transport, retraction, and each recipient's TAR frontier |
| `cpp-tck.timestamped-directed-interaction-source-resignation-contract` | Standard adapter-backed queued timestamped directed-interaction source-resignation contract covering target routing, post-resignation delivery, metadata, and retraction boundaries |
| `cpp-tck.timestamped-directed-interaction-source-resignation-fanout-contract` | Standard adapter-backed timestamped directed-interaction source-resignation fan-out contract covering independent recipient TAR servicing, target/payload metadata, and per-recipient retraction boundaries |
| `cpp-tck.timestamped-directed-interaction-tar-nmr` | One timestamped directed interaction reaches two constrained recipients through independent TAR(7) and NMR(10) requests, with callback-before-grant ordering, target/payload/time/order/transport/retraction metadata, and logical-time query checks |
| `cpp-tck.timestamped-directed-interaction-tar-nmr-contract` | Standard adapter-backed timestamped directed-interaction TAR/NMR contract for target routing, callback-before-grant ordering, timestamp/order/retraction metadata, and independent time-advance servicing |
| `cpp-tck.timestamped-directed-interaction-immediate-source-resignation` | An accepted timestamped directed interaction remains deliverable on an immediate callback route after producer resignation, preserving target, parameter, tag, producer, time/order, transport, and retraction metadata |
| `cpp-tck.timestamped-directed-interaction-immediate-source-resignation-contract` | Standard adapter-backed immediate timestamped directed-interaction source-resignation contract for accepted delivery, callback metadata, resignation, and cleanup boundaries |
| `cpp-tck.timestamped-attribute-update` | Timestamped ordinary Update/Reflect, invalid object/attribute boundaries, immediate versus constrained delivery, timestamp/order metadata, and attribute-update retraction |
| `cpp-tck.timestamped-attribute-update-contract` | Standard adapter-backed timestamped ordinary attribute-update contract for Update/Reflect, retraction, time-role servicing, and invalid-handle boundaries |
| `cpp-tck.timestamped-attribute-update-ownership-transfer` | A timestamped attribute update remains deliverable after unconditional divestiture and If Available acquisition before the constrained grant, preserving value, tag, timestamp, producer, order, and retraction metadata |
| `cpp-tck.timestamped-attribute-update-ownership-transfer-contract` | Standard adapter-backed timestamped attribute ownership-transfer contract for queued delivery, ownership callbacks, reflection metadata, time advancement, and retraction |
| `cpp-tck.timestamped-attribute-source-resignation` | A queued timestamped attribute update remains deliverable after source resignation and ownership acquisition, preserving value, tag, time, producer, order, transportation, and retraction metadata before the grant |
| `cpp-tck.timestamped-attribute-source-resignation-contract` | Standard adapter-backed queued timestamped attribute source-resignation contract for ownership transfer, post-resignation delivery, reflection metadata, and retraction boundaries |
| `cpp-tck.timestamped-attribute-source-resignation-fanout` | A queued timestamped attribute update remains deliverable to each constrained recipient after source resignation, preserving per-recipient value, producer, time/order, transportation, and retraction metadata |
| `cpp-tck.timestamped-attribute-source-resignation-fanout-contract` | Standard adapter-backed timestamped attribute source-resignation fan-out contract for independent recipient grants, delivery metadata, and retraction boundaries |
| `cpp-tck.timestamped-attribute-order-cohort` | Timestamped ordinary attribute updates are ordered by timestamp for two constrained recipients, with the complete equal-timestamp cohort delivered before each grant and value, tag, producer, order, transportation, and retraction metadata preserved |
| `cpp-tck.timestamped-attribute-order-cohort-contract` | Standard adapter-backed timestamped attribute ordering and equal-timestamp cohort contract |
| `cpp-tck.timestamped-attribute-update-queued-passel-retraction` | Timestamped multi-attribute updates retain their adapter-defined passel shape, suppress a retracted queued update, and preserve value, tag, time, producer, order, transportation, and retraction metadata before the grant |
| `cpp-tck.timestamped-attribute-update-queued-passel-retraction-contract` | Standard adapter-backed timestamped multi-attribute passel retraction contract |
| `cpp-tck.mixed-order-attribute-passel-retraction` | From one mixed-order timestamped update, preserve the already-delivered receive-order attribute and retract only the queued timestamp-order attribute |
| `cpp-tck.mixed-order-attribute-passel-retraction-contract` | Focused standard contract twin for mixed-order attribute passel retraction |
| `cpp-tck.mixed-order-attribute-passels-separate-messages` | One mixed-order timestamped update produces separate attribute-only RECEIVE and TIMESTAMP reflection messages; direct mapping: IEEE 1516.1-2025 §8.1.3; Java parity: `java-tck.mixed-order-attribute-passels-separate-messages` |
| `cpp-tck.mixed-order-attribute-passels-separate-messages-contract` | Focused standard contract twin for separate mixed-order attribute passel messages; Java parity: `java-tck.mixed-order-attribute-passels-separate-messages` (API-only compile passed; provider runtime unverified) |
| `cpp-tck.timestamped-attribute-sender-regulation-transition` | With the timestamp and preferred order fixed, verify receive-order delivery before sender regulation and queued timestamp-order delivery after regulation |
| `cpp-tck.timestamped-attribute-sender-regulation-transition-contract` | Focused standard contract twin for sender-role order classification |
| `cpp-tck.timestamped-attribute-update-no-fanout-contract` | Standard adapter-backed timestamped attribute no-fan-out and terminal-retraction contract |
| `cpp-tck.timestamped-attribute-update-alternate-advances` | Timestamped Update/Reflect through Flush Queue, TARA, NMRA, and NMR; the NMR requester also sends at grant time plus two lookaheads without advancing logical time; Java parity: `java-tck.timestamped-attribute-update-alternate-advances` |
| `cpp-tck.timestamped-attribute-update-alternate-advances-contract` | Standard adapter-backed timestamped attribute contract across alternate advance services and the early-NMR post-grant update bound |
| `cpp-tck.timestamped-attribute-update-flush-queue-future-input` | Future timestamped attribute updates accepted beyond a Flush Queue boundary are delivered before its grant, preserving value, tag, time/order, transport, and retraction metadata while reporting the optimistic frontier |
| `cpp-tck.timestamped-attribute-update-flush-queue-future-input-contract` | Standard adapter-backed future timestamped attribute input and Flush Queue contract |
| `cpp-tck.timestamped-attribute-update-reenable` | A queued timestamped attribute update remains deliverable across Time Constrained disable/re-enable, preserving reflection metadata and terminal retraction |
| `cpp-tck.timestamped-attribute-update-reenable-contract` | Standard adapter-backed timestamped attribute Time Constrained re-enable contract |
| `cpp-tck.timestamped-attribute-update-regulation-reenable` | A queued timestamped attribute update remains deliverable across Time Regulation disable/re-enable with changed lookahead, preserving Query Lookahead, reflection metadata, grant ordering, and terminal retraction |
| `cpp-tck.timestamped-attribute-update-regulation-reenable-contract` | Standard adapter-backed timestamped attribute Time Regulation re-enable contract with changed lookahead and delivery-boundary assertions |
| `cpp-tck.timestamped-regional-attribute-update` | Timestamped region-qualified Update/Reflect, overlap and disjoint filtering, source-region metadata, constrained grant ordering, time-constrained re-enable, and retraction |
| `cpp-tck.timestamped-regional-attribute-update-contract` | Standard adapter-backed timestamped regional attribute update and retraction contract |
| `cpp-tck.timestamped-regional-attribute-alternate-advances` | Timestamped regional Update/Reflect through Flush Queue Request, Time Advance Request Available, and Next Message Request Available, with grant/query bounds and backward-time failures |
| `cpp-tck.timestamped-regional-attribute-alternate-advances-contract` | Standard adapter-backed timestamped regional attribute alternate-advance contract |
| `cpp-tck.timestamped-regional-attribute-association-replacement` | Queued timestamped regional updates retain their original source association while later updates use an explicitly replaced source region |
| `cpp-tck.timestamped-regional-attribute-association-replacement-contract` | Standard adapter-backed timestamped regional attribute source-association replacement contract |
| `cpp-tck.timestamped-regional-attribute-regulation-reenable` | Queued timestamped regional Update/Reflect survives Time Regulation disable/re-enable with changed lookahead, preserving the original source-region snapshot, grant ordering, and retraction |
| `cpp-tck.timestamped-regional-attribute-regulation-reenable-contract` | Standard adapter-backed timestamped regional attribute Time Regulation re-enable contract |
| `cpp-tck.timestamped-regional-attribute-source-resignation` | A queued timestamped regional Update/Reflect remains deliverable after its producer resigns, preserving object, producer, source-region, payload, time, order, and retraction metadata |
| `cpp-tck.timestamped-regional-attribute-source-resignation-contract` | Standard adapter-backed timestamped regional attribute source-resignation contract |
| `cpp-tck.timestamped-default-region-attribute-alternate-advances` | Timestamped default-region Update/Reflect through Flush Queue Request, Time Advance Request Available, and Next Message Request Available, with supplied-empty region metadata and grant ordering |
| `cpp-tck.timestamped-default-region-attribute-alternate-advances-contract` | Standard adapter-backed timestamped default-region attribute alternate-advance contract |
| `cpp-tck.timestamped-default-region-attribute-reenable` | Queued timestamped default-region Update/Reflect survives Time Constrained disable/re-enable, with supplied-empty source metadata, grant ordering, and retraction |
| `cpp-tck.timestamped-default-region-attribute-reenable-contract` | Standard adapter-backed timestamped default-region attribute Time Constrained re-enable contract |
| `cpp-tck.timestamped-default-region-attribute-regulation-reenable` | Queued timestamped default-region Update/Reflect survives Time Regulation disable/re-enable with changed lookahead, including Query Lookahead, grant ordering, supplied-empty source metadata, and retraction |
| `cpp-tck.timestamped-default-region-attribute-regulation-reenable-contract` | Standard adapter-backed timestamped default-region attribute Time Regulation re-enable contract |
| `cpp-tck.timestamped-default-region-attribute-mixed-fanout` | Timestamped default-region Update/Reflect splits between an immediate and a constrained regional recipient, with delivered-copy Request Retraction and pending-copy suppression |
| `cpp-tck.timestamped-default-region-attribute-mixed-fanout-contract` | Standard adapter-backed timestamped default-region attribute mixed-fanout contract |
| `cpp-tck.timestamped-default-region-interaction` | Timestamped default-region interaction delivery carries supplied-empty source-region metadata through a constrained grant and terminal retraction boundary |
| `cpp-tck.timestamped-default-region-interaction-contract` | Standard adapter-backed timestamped default-region interaction delivery contract |
| `cpp-tck.timestamped-default-region-interaction-alternate-advances` | Timestamped default-region interactions are delivered through Flush Queue Request, Time Advance Request Available, and Next Message Request Available with supplied-empty region metadata and grant/query bounds |
| `cpp-tck.timestamped-default-region-interaction-alternate-advances-contract` | Standard adapter-backed timestamped default-region interaction alternate-advance contract |
| `cpp-tck.timestamped-default-region-interaction-mixed-fanout` | Timestamped default-region interaction delivery splits between an immediate and a constrained regional recipient, with delivered-copy Request Retraction and recipient-local callback ordering |
| `cpp-tck.timestamped-default-region-interaction-mixed-fanout-contract` | Standard adapter-backed timestamped default-region interaction mixed-fanout contract |
| `cpp-tck.timestamped-default-region-interaction-source-resignation` | A queued timestamped default-region interaction remains deliverable to each constrained regional recipient after producer resignation, preserving supplied-empty region, producer, payload, time, order, and retraction metadata |
| `cpp-tck.timestamped-default-region-interaction-source-resignation-contract` | Standard adapter-backed timestamped default-region interaction source-resignation contract |
| `cpp-tck.timestamped-default-region-interaction-reenable` | Queued timestamped default-region interaction survives Time Constrained disable/re-enable, with supplied-empty source metadata, callback-before-grant ordering, and terminal retraction |
| `cpp-tck.timestamped-default-region-interaction-reenable-contract` | Standard adapter-backed timestamped default-region interaction Time Constrained re-enable contract |
| `cpp-tck.timestamped-default-region-interaction-regulation-reenable` | Queued timestamped default-region interaction survives Time Regulation disable/re-enable with changed lookahead, Query Lookahead, supplied-empty source metadata, and terminal retraction |
| `cpp-tck.timestamped-default-region-interaction-regulation-reenable-contract` | Standard adapter-backed timestamped default-region interaction Time Regulation re-enable contract |
| `cpp-tck.timestamped-object-deletion` | Timestamped Delete/Remove Object Instance, unknown-object boundary, object identity removal and reconstitution, timestamp/order metadata, and deletion retraction |
| `cpp-tck.timestamped-object-deletion-contract` | Standard adapter-backed timestamped ordinary object-deletion contract for Delete/Remove, retraction, identity, time-role servicing, and invalid-object boundaries |
| `cpp-tck.timestamped-object-deletion-no-fanout-contract` | Standard adapter-backed no-recipient timestamped object-deletion contract for exact-boundary retraction, name/identity restoration, ownership restoration, and no retraction fan-out |
| `cpp-tck.timestamped-object-deletion-tombstone-contract` | Standard adapter-backed timestamped object-deletion tombstone contract for terminal deletion, non-retractability, named registration reuse, and identity boundaries |
| `cpp-tck.timestamped-object-deletion-regulation-reenable-contract` | Standard adapter-backed timestamped object-deletion Time Regulation re-enable contract for changed lookahead, removal-before-grant ordering, metadata, identity cleanup, and terminal retraction |
| `cpp-tck.timestamped-object-deletion-source-resignation-fanout-contract` | Standard adapter-backed timestamped object-deletion source-resignation fan-out contract for independent recipient grants, removal metadata, and retraction boundaries |
| `cpp-tck.timestamped-object-deletion-retraction-joined-owners-contract` | Standard adapter-backed timestamped object-deletion joined-owner retraction contract for ownership cleanup, departed-recipient suppression, identity restoration, and retraction boundaries |
| `cpp-tck.timestamped-object-deletion-mixed-advances-contract` | Standard adapter-backed timestamped object-deletion contract for Flush Queue, Time Advance Request Available, and Next Message Request Available delivery paths |
| `cpp-tck.timestamped-local-delete-object` | Local deletion suppresses one recipient's queued timestamped Remove Object Instance callback while an independent constrained recipient receives the original removal and grant |
| `cpp-tck.timestamped-local-delete-object-contract` | Standard adapter-backed timestamped local object-deletion contract for local suppression, surviving fan-out, removal metadata, and retraction |
| `cpp-tck.timestamped-local-delete-attribute` | Local deletion suppresses one recipient's queued timestamped attribute reflection, while re-subscription restores discovery and a later update reaches both recipients |
| `cpp-tck.timestamped-local-delete-attribute-contract` | Standard adapter-backed timestamped local attribute-deletion contract for local suppression, surviving reflection, metadata, and retraction |
| `cpp-tck.timestamped-object-deletion-no-fanout` | Timestamped object deletion at the exact lookahead boundary is non-retractable, while a no-recipient deletion can be retracted to restore object-name lookup and local attribute ownership without Request Retraction fan-out |
| `cpp-tck.timestamped-object-deletion-tombstone` | Terminal timestamped Delete Object Instance becomes non-retractable at the exact lookahead boundary and releases the named object instance for re-registration |
| `cpp-tck.timestamped-object-deletion-regulation-reenable` | Queued timestamped object deletion survives Time Regulation disable/re-enable with changed lookahead, including Query Lookahead, removal-before-grant ordering, identity cleanup, metadata, and terminal retraction |
| `cpp-tck.timestamped-object-deletion-mixed-advances` | A queued timestamped object deletion is delivered before Flush Queue, Time Advance Request Available, and Next Message Request Available grants, with callback ordering, grant/query checks, removal metadata, and terminal retraction |
| `cpp-tck.alternate-time-advances` | Flush Queue Request and Next Message Request Available with reflection-before-grant ordering; Time Advance Request Available with an equal-time TSO and grant in either permitted order; backward-time failure boundaries |
| `cpp-tck.alternate-time-advances-contract` | Standard adapter-backed contract for Flush Queue, TAR available, and next-message available delivery paths plus backward-time boundaries |
| `cpp-tck.timestamped-directed-alternate-advances` | Timestamped directed delivery before strict Flush Queue, TARA, and NMRA boundaries with target, order, transport, and retraction metadata |
| `cpp-tck.timestamped-directed-alternate-advances-contract` | Standard adapter-backed timestamped directed delivery before strict alternate-advance boundaries |
| `cpp-tck.next-message-request` | Queued timestamped interaction delivery before the Next Message Request grant, callback ordering, time query, and post-delivery retraction boundary |
| `cpp-tck.next-message-request-contract` | Standard adapter-backed Next Message Request contract for queued timestamped interaction delivery, callback ordering, time query, and retraction boundaries |
| `cpp-tck.nmr-no-tso-undefined-galt-nrg` | With no TSO and undefined GALT, verify that NMR(10) follows the NRG switch: immediate grant when enabled, regulator-dependent grant when disabled; bounded to §§8.10 and 8.1.6 |
| `cpp-tck.nmra-no-tso-undefined-galt-nrg` | The same bounded no-TSO/undefined-GALT NRG switch check for NMRA(10), mapped only to §§8.11 and 8.1.6 |
| `cpp-tck.nmr-future-tso-arrival-while-pending` | Promoted HLA_EVOKED §8.10 interaction cohort slice: two TSO(5) interactions arrive after NMR(10) is pending; both callbacks precede TAG(5). Installed-package MinGW CTest/direct runs passed 2/2. Separate requester/publisher OS client processes passed 2/2 against one authoritative coordinator. Evidence: `out/mgw/tck-nmr-message-selection-installed-20261102/nmr-future-arrival-verified-20261102.json/.xml` and `out/mgw/tck-nmr-future-arrival-process-20261102/independent-clients-installed.json/.xml`. This does not imply arbitrary late-arrival policy, independent authorities, external-provider interoperability, or conformance |
| `cpp-tck.nmr-future-tso-arrival-while-pending-contract` | Promoted contract twin for the same late-arriving equal-time interaction cohort; HLA_EVOKED only, with no Java provider, broader producer-family, independent-authority, or conformance claim |
| `cpp-tck.timestamped-attribute-update-future-nmr-arrival` | Promoted bounded §8.10 primary: NMR(10) is pending before timestamped Update Attribute Values at 7 arrives; reflection precedes TAG(7). HLA_EVOKED/HLA_IMMEDIATE installed-package MinGW CTest passed 4/4 for primary/contract; evidence: `out/mgw/cpp-tck-tce-stored-tso-verification-mingw-20261020/future-nmr-attribute-update-current-source.json/.xml`. Other producer services, independent transport arrivals, Java runtime, and conformance are not claimed |
| `cpp-tck.timestamped-attribute-update-future-nmr-arrival-contract` | Promoted contract twin for the same one-family pending-NMR path; no broader message-family or conformance claim |
| `cpp-tck.timestamped-interaction-tara-queued-equal-boundary` | Promoted primary: a queued TSO at the TARA request time is delivered before TAG at that time; direct §8.9 mappings are limited to page 195 l137 and l164, with no post-request-arrival or GALT-formula claim. Installed-package primary/contract evidence passed 4/4 across HLA_EVOKED/HLA_IMMEDIATE: `out/mgw/cpp-tck-time-constrained-retains-queued-tso-20261020/tara-queued-equal-current-source-20261020.json/.xml` |
| `cpp-tck.timestamped-interaction-tara-queued-equal-boundary-contract` | Promoted contract twin for the same queued-equal-time TSO-before-TARA-grant branch; Java runtime and provider conformance are not claimed |
| `cpp-tck.timestamped-interaction-zero-lookahead-send-at-grant` | Promoted primary: verifies Query Lookahead is zero and Send Interaction at the sender's just-granted time is accepted; direct mapping is limited to §8.9 page 195 l119. The later receiver callback check is supplemental. Installed-package primary/contract evidence passed 4/4 across HLA_EVOKED/HLA_IMMEDIATE: `out/mgw/cpp-tck-time-constrained-retains-queued-tso-20261020/zero-lookahead-send-at-grant-current-source-20261020.json/.xml` |
| `cpp-tck.timestamped-interaction-zero-lookahead-send-at-grant-contract` | Promoted contract twin for the same narrow zero-actual-lookahead TSO-at-grant behavior; no Java runtime or provider conformance claim |
| `cpp-tck.timestamped-interaction-zero-lookahead-tar-send-boundary` | Promoted HLA_EVOKED-only primary: while zero-lookahead TAR(5) is pending, Send Interaction at 5 raises InvalidLogicalTime and a timestamp greater than 5 is accepted; direct mapping is limited to §8.1.2 Table 1's zero-lookahead send boundary. RL-312's page-178 extraction defect is recorded; adjacent table columns are not claimed. Installed-package MinGW CTest passed 2/2 for primary/contract: `out/mgw/cpp-tck-tce-stored-tso-verification-mingw-20261020/zero-lookahead-tar-send-boundary-current-source.json/.xml` |
| `cpp-tck.timestamped-interaction-zero-lookahead-tar-send-boundary-contract` | Promoted contract twin for the same §8.1.2 send-boundary branch; HLA_EVOKED only, with no GALT formula, Java runtime, or provider-conformance claim |
| `cpp-tck.nmra-received-tso-actual-lookahead-floor` | Promoted after installed-package MinGW CTest and direct runs passed in HLA_EVOKED/HLA_IMMEDIATE: NMRA(10) receives timestamp 5, grants at actual time 5, rejects a send at 5, and accepts actual time plus lookahead at 6; direct mapping is limited to §8.11.3 |
| `cpp-tck.nmra-received-tso-actual-lookahead-floor-contract` | Promoted contract twin; no Java TCK counterpart or provider conformance claim |
| `cpp-tck.nmra-ro-earliest-tso-cohort` | Promoted HLA_EVOKED-only lane: NMRA(10) delivers both queued receive-order interactions and the complete timestamp-5 cohort before grant 5, excludes timestamp 8 from that grant, then a follow-on NMRA delivers timestamp 8 without re-delivering timestamp 5. Direct mappings cover page 185 l5, l14, l20, and l23 -> §8.1.7 plus page 199 l16 and l79 -> §8.11.3. Page 185 l14 is supported collectively by the five service-specific primary/contract pairs for TAR, TARA, FQR, NMR, and NMRA; the NMRA row alone does not prove all five. HLA_EVOKED only for this pair; no provider-conformance claim. Current-source installed-package evidence: 18 JUnit cases, 0 failures across the five services (NMRA remains HLA_EVOKED-only): `out/mgw/cpp-tck-time-constrained-retains-queued-tso-20261020/page185-l14-five-service-current-source-20261020.json` |
| `cpp-tck.nmra-ro-earliest-tso-cohort-contract` | Promoted HLA_EVOKED-only contract twin with the same follow-on NMRA queue-retirement assertion and direct mappings; contributes the NMRA member of the collective five-service page-185-l14 coverage, not a standalone all-service proof; no HLA_IMMEDIATE, Java-runtime, or provider-conformance claim |
| `cpp-tck.available-time-advances-inclusive-galt` | Timestamped interaction delivery at the inclusive GALT boundary through Time Advance Request Available and Next Message Request Available, including callback ordering and post-delivery retraction. A supplemental zero-lookahead probe checks sender-side acceptance of a timestamp-T send after TARA grants T; it does not assert delivery timing or add a requirement mapping. Current-source MinGW/Ninja installed-package CTest and direct runs passed 4/4 across both callback models; artifact: `.build/cpp-tck-inclusive-galt-tara-supplement-20261113/results.json/.xml`. |
| `cpp-tck.available-time-advances-inclusive-galt-contract` | Standard adapter-backed available time-advance contract for inclusive-GALT delivery and retraction boundaries, plus the supplemental post-TARA equal-time submission probe. The page-198 non-guarantee remains unmapped; no delivery-order claim is made. Same focused evidence artifact: `.build/cpp-tck-inclusive-galt-tara-supplement-20261113/results.json/.xml`. |
| `cpp-tck.time-constrained-enable-galt-equality` | Verify Enable Time Constrained remains pending when GALT equals current time and releases only after GALT advances beyond it; primary and contract twin passed installed-package HLA_EVOKED and HLA_IMMEDIATE runs and are promoted |
| `cpp-tck.time-constrained-enable-galt-equality-contract` | Standard API contract twin checks no enable callback at GALT equality, then one callback after GALT advances beyond current time; passed both callback models and promoted |
| `cpp-tck.tar-acknowledged-tso-galt-release` | Promoted: checks the timestamp-3 callback precedes safe TAR(4) after the regulator advances to 5 with one epsilon of lookahead; no GALT query or formula claim. Installed-package CTest passed 4/4 for HLAinteger64Time; direct JSON/JUnit runs passed both callback models for HLAinteger64Time and HLAfloat64Time |
| `cpp-tck.tar-acknowledged-tso-galt-release-contract` | Promoted contract twin for the same bounded callback-before-grant behavior; evidence is limited to the installed package and does not claim interoperability or conformance |
| `cpp-tck.time-constrained-enable-regulating-federate-current-time` | Promoted after installed-package MinGW CTest passed in HLA_EVOKED and HLA_IMMEDIATE; maps §8.6 l78-80 for the regulating-federate callback-time rule and §8.1.6 l100-103 for the Enable Time Constrained request/Time Constrained Enabled transition (RL-352 crosswalk) |
| `cpp-tck.time-constrained-enable-regulating-federate-current-time-contract` | Promoted contract twin for both scoped mappings; passed both callback models; Java runtime, complete service coverage, and conformance remain unclaimed |
| `cpp-tck.time-regulation-enable-actual-lookahead-tso-send` | Promoted direct §8.3.4 interaction-send witness: after Time Regulation Enabled, Query Lookahead equals the requested two-epsilon value, a TSO send below the floor is rejected, and a send at the floor is accepted. Installed-package focused CTest passed 4/4; integer/float direct runs each passed 4/4 across both callback models. Java parity compiles against the official API but remains provider-runtime unverified. |
| `cpp-tck.time-regulation-enable-actual-lookahead-tso-send-contract` | Contract twin for the same narrowly mapped post-enable actual-lookahead send floor; no claim for attribute/deletion/directed producers, time-constrained reception, interoperability, or conformance. |
| `cpp-tck.time-constrained-enable-retains-queued-tso` | Promoted after fresh installed-package MinGW CTest passed in HLA_EVOKED and HLA_IMMEDIATE; direct §8.6 l93 witness preserves a queued timestamped interaction across pending Time Constrained enablement and delivers it before TAR(6)'s grant |
| `cpp-tck.time-constrained-enable-retains-queued-tso-contract` | Promoted contract twin; both callback models passed; no Java parity, other producer-family coverage, GALT formula, or conformance claim |
| `cpp-tck.time-constrained-enable-retains-queued-tso-attribute` | Promoted after installed-package MinGW CTest and direct JUnit runs passed in HLA_EVOKED and HLA_IMMEDIATE; direct §8.6 l93 mapping covers one timestamped Update Attribute Values passel queued during pending Time Constrained enablement |
| `cpp-tck.time-constrained-enable-retains-queued-tso-attribute-contract` | Promoted contract twin; both callback models passed; no Java parity, other producer-family coverage, GALT formula, or conformance claim |
| `cpp-tck.time-constrained-enable-receive-order-boundary` | Promoted after installed-package MinGW CTest and direct runs passed in HLA_EVOKED/HLA_IMMEDIATE; direct §8.6 l99 witness verifies RECEIVE-order callback before Time Constrained Enabled and a later TSO before TAR(2)'s grant |
| `cpp-tck.time-constrained-enable-receive-order-boundary-contract` | Promoted contract twin; no Java parity, GALT formula, broader time-management coverage, or conformance claim |
| `cpp-tck.time-constrained-disable-queued-interaction-to-ro` | Promoted direct §8.7 ordinary-interaction witness: queued future TSO becomes an untimed receive-order callback after Disable Time Constrained; a subsequent timestamped send retains its time with receivedOrder=RECEIVE. Installed-package direct runs passed 8/8 across both time implementations and callback models; Java API-only peer compiles, but provider runtime is unverified. |
| `cpp-tck.time-constrained-disable-queued-interaction-to-ro-contract` | Contract twin runs the same public-API scenario; it does not cover attributes, deletions, directed interactions, in-transit callback boundaries, or conformance. |
| `cpp-tck.time-constrained-disable-queued-attribute-to-ro` | Promoted direct §8.7 attribute-family witness: queued future TSO becomes an untimed receive-order reflection after Disable Time Constrained; a subsequent timestamped update retains its time with receivedOrder=RECEIVE. Installed-package direct runs passed 8/8 across both time implementations and callback models; Java API-only peer compiles, but provider runtime is unverified. |
| `cpp-tck.time-constrained-disable-queued-attribute-to-ro-contract` | Contract twin runs the same public-API attribute scenario; directed interactions, deletions, and in-transit callback boundaries remain separate. |
| `cpp-tck.time-constrained-disable-queued-deletion-to-ro` | Promoted direct §8.7 deletion-family witness: queued future TSO becomes an untimed receive-order removal after Disable Time Constrained; a subsequent timestamped deletion of a distinct object retains its time with receivedOrder=RECEIVE. Installed-package direct runs passed 8/8 across both time implementations and callback models; Java API-only peer compiles, but provider runtime is unverified. |
| `cpp-tck.time-constrained-disable-queued-deletion-to-ro-contract` | Contract twin runs the same public-API deletion scenario; directed interactions and in-transit callback boundaries remain separate. |
| `cpp-tck.time-constrained-disable-queued-directed-to-ro` | Promoted direct §8.7 directed-interaction witness: queued directed TSO is delivered in receive order after Disable Time Constrained, then a subsequent timestamped send retains sentOrder=TIMESTAMP and arrives with receivedOrder=RECEIVE. Installed-package direct runs passed 8/8 across both time implementations and callback models; Java API-only peer compiles, but provider runtime is unverified. |
| `cpp-tck.time-constrained-disable-queued-directed-to-ro-contract` | Contract twin runs the same bounded directed-interaction scenario; in-transit callback boundaries and conformance remain separate. |
| `cpp-tck.time-regulation-implicit-advance` | Promoted after installed-package CTest and direct execution passed under HLA_EVOKED and HLA_IMMEDIATE; checks smallest-feasible assignment, queued TSO before enablement callback, and no separate grant |
| `cpp-tck.time-regulation-implicit-advance-contract` | Promoted standard contract twin; passed both callback models in installed-package CTest and direct execution |
| `cpp-tck.time-bounds-queries` | Query GALT (§8.18.1) and Query LITS (§8.19.3): undefined and minimum no-TSO bounds, pending advances, grants, and regulator resignation/disable transitions |
| `cpp-tck.time-bounds-queries-contract` | Standard adapter-backed Query GALT (§8.18.1) and Query LITS (§8.19.3) contract for undefined, active-regulator, pending-advance, resignation, and disconnect boundaries |
| `cpp-tck.query-lits-source-resignation` | Query GALT becomes undefined while Query LITS remains the queued timestamp after the sole source regulator resigns |
| `cpp-tck.query-lits-source-resignation-contract` | Standard adapter-backed Query LITS source-resignation contract for queued timestamp retention, time-management callbacks, and cleanup boundaries |
| `java-tck.directed-interactions` | Pre-connect and pre-join directed declaration and send boundaries, directed interaction publication, selective and universal subscription, target-object routing, callback delivery, unsubscription, unpublication, and invalid object/interaction-handle boundaries |
| `cpp-tck.directed-interaction-contract` | Standard adapter-backed ordinary directed-interaction contract for publication, selective/universal subscription, targeted send/delivery, invalid handles, and lifecycle boundaries |
| `cpp-tck.directed-interaction-publication-send-fence` | Whole-class directed-interaction unpublication fences `sendDirectedInteraction` with `InteractionClassNotPublished`; republication restores targeted parameter delivery and standard metadata |
| `cpp-tck.directed-interaction-publication-send-fence-contract` | Standard adapter-backed directed-interaction publication, unpublication, targeted send, republication, delivery metadata, and lifecycle contract |
| `cpp-tck.directed-interaction-target-lifecycle` | Directed delivery across universal subscription, target discovery, callback-model subscription changes, publication changes, target deletion, and removal cleanup |
| `cpp-tck.directed-interaction-target-lifecycle-contract` | Standard adapter-backed directed-interaction target lifecycle contract for subscription/publication fences, target deletion, removal, and cleanup |
| `cpp-tck.directed-interaction-multi-recipient-fifo` | Two active universal subscribers receive two ordinary targeted interactions in producer order, preserving target, parameter, tag, producer, and transportation metadata while excluding the sender |
| `cpp-tck.directed-interaction-multi-recipient-fifo-contract` | Standard adapter-backed directed-interaction fan-out and receive-order FIFO contract across two universal subscribers |
| `cpp-tck.directed-interaction-mixed-subscription-fanout` | One by-ownership subscriber and two universal subscribers receive the shared target's ordinary directed interactions, while only the universal subscribers receive a second target |
| `cpp-tck.directed-interaction-mixed-subscription-fanout-contract` | Standard adapter-backed mixed directed-interaction subscription fan-out contract with target, parameter, tag, producer, transportation, and filtering metadata |
| `cpp-tck.directed-interaction-subscription-kind-contract` | Standard adapter-backed directed-interaction subscription-kind contract for by-ownership/universal declarations, target routing, delivery metadata, and cleanup |
| `cpp-tck.timestamped-directed-interactions` | Timestamped directed Send/Receive, invalid class/target/retraction-handle boundaries, selective and universal target routing, constrained grant delivery, timestamp/order metadata, and retraction lifecycle |
| `cpp-tck.timestamped-directed-interactions-contract` | Standard adapter-backed timestamped directed-interaction and retraction contract using official target-routing, time-role, and callback APIs |
| `cpp-tck.timestamped-directed-interaction-retraction` | Retract a queued timestamped directed interaction before delivery and preserve subsequent delivery |
| `cpp-tck.timestamped-directed-interaction-retraction-contract` | Pure standard C++ contract for timestamped directed-interaction retraction, delivery metadata, and terminal retraction |
| `cpp-tck.timestamped-directed-interaction-retraction-fanout` | Retract one queued timestamped directed interaction across multiple constrained recipients, then preserve later directed delivery |
| `cpp-tck.timestamped-directed-interaction-retraction-fanout-contract` | Pure standard C++ contract for timestamped directed-interaction retraction fan-out and the delivered-handle terminal boundary |
| `cpp-tck.region-lifecycle` | Pre-connect and pre-join region and region-qualified service boundaries, including timestamped regional send, two-dimensional region creation, dimension metadata and bounds, commit/query, and invalid/in-use/delete boundaries |
| `cpp-tck.region-lifecycle-contract` | Standard adapter-backed region and dimension lifecycle contract for region-qualified service boundaries, metadata and bounds, range commit/query, validation, and deletion |
| `cpp-tck.regional-unpublish-region-release` | Region-qualified object registration keeps a region in use until unpublishing the associated attribute releases it synchronously |
| `cpp-tck.regional-unpublish-region-release-contract` | Standard adapter-backed regional publication and region-release dependency contract, including synchronous region deletion after unpublication |
| `cpp-tck.regional-object-update` | Region-qualified publication/subscription, named registration, regional discovery and Update/Reflect, regional value requests, and region association changes |
| `cpp-tck.regional-object-update-contract` | Standard adapter-backed regional object publication, subscription, discovery, Update/Reflect, value-request, and region-reassociation contract |
| `java-tck.ddm` | Java-parity view of regional object declaration/association, value requests, Update/Reflect, discovery, and adapter-supplied DDM filtering |
| `cpp-tck.regional-attribute-value-request-filtering` | Regional Request Attribute Value Update filtering across foreign, incompatible, uncommitted, empty, disjoint, overlapping, and callback-time moved regions |
| `cpp-tck.regional-attribute-value-request-filtering-contract` | Standard adapter-backed regional Request Attribute Value Update filtering contract, including validation, source-region scope, default-region eligibility, and callback-time re-evaluation |
| `cpp-tck.regional-attribute-value-update-response-recheck` | Rechecks current regional overlap when a provider's attribute-value response is reflected, then verifies restored-overlap value, tag, transport, and producer metadata |
| `cpp-tck.regional-attribute-value-update-response-recheck-contract` | Standard adapter-backed regional attribute-value response eligibility and restored reflection metadata contract |
| `cpp-tck.regional-attribute-update-callback-ddm-recheck` | Rechecks direct ordinary regional Update/Reflect eligibility after a callback-time region mutation, suppresses disjoint delivery, and verifies restored overlap |
| `cpp-tck.regional-attribute-update-callback-ddm-recheck-contract` | Standard adapter-backed callback-time regional attribute-update DDM recheck contract using only official C++ APIs and adapter-owned configuration |
| `cpp-tck.default-region-object-routing` | Ordinary and explicit regional subscriptions, default-source discovery/reflection, association replacement/restoration, and supplied-empty default-region metadata |
| `cpp-tck.default-region-object-routing-contract` | Standard adapter-backed ordinary/default-region object routing and association replacement contract |
| `cpp-tck.default-region-registration-names` | Default-source registration through the regional and ordinary overloads, generated-name identity round trips, regional discovery, and supplied-empty reflection metadata |
| `cpp-tck.default-region-registration-names-contract` | Standard adapter-backed default-region registration and generated-name contract |
| `cpp-tck.passive-regional-subscription` | Passive regional subscription suppression, activation-triggered discovery, and ordinary regional Update/Reflect with conveyed source-region metadata |
| `cpp-tck.passive-regional-subscription-contract` | Standard adapter-backed passive regional subscription suppression and activation contract |
| `cpp-tck.passive-regional-interaction-transition` | Active and passive regional interaction subscription transitions, retained passive delivery while another route is active, last-active-route suppression, empty-region no-op behavior, and reactivation |
| `cpp-tck.passive-regional-interaction-transition-contract` | Standard adapter-backed passive regional interaction transition contract |
| `cpp-tck.auto-provide` | Adapter-supplied Auto Provide FOM, two object discoveries with Attribute Scope Advisory disabled/enabled, and equal grouped `provideAttributeValueUpdate` solicitations |
| `cpp-tck.auto-provide-contract` | Standard adapter-backed Auto Provide and Attribute Scope Advisory switch-independence contract |
| `cpp-tck.auto-provide-disabled-discovery-only` | Standard switch-disabled Auto Provide boundary: discovery remains visible while provider solicitation remains absent |
| `cpp-tck.auto-provide-disabled-discovery-only-contract` | Pure standard C++ contract for disabled Auto Provide discovery and callback suppression |
| `cpp-tck.auto-provide-disabled-explicit-request` | Standard object-instance and object-class `requestAttributeValueUpdate` overloads still solicit the provider when Auto Provide is disabled |
| `cpp-tck.auto-provide-disabled-explicit-request-contract` | Pure standard C++ contract for explicit attribute-value requests with Auto Provide disabled |
| `cpp-tck.federation-auto-provide-mom-switch` | Standard federation MOM `HLAsetSwitches` false/true/false transitions observed through object discovery and provider callbacks |
| `cpp-tck.federation-auto-provide-mom-switch-contract` | Pure standard C++ contract for federation-wide Auto Provide changes through the standard MOM |
| `cpp-tck.allow-relaxed-ddm` | Adapter-supplied `Allow Relaxed DDM` switch composition, touching-region admission for ordinary regional object updates and interactions, strict positive-gap suppression, and conveyed source-region metadata |
| `cpp-tck.allow-relaxed-ddm-contract` | Pure standard contract for Allow Relaxed DDM switch composition, touching-region admission, and strict positive-gap suppression |
| `cpp-tck.regional-multi-attribute-update` | Adapter-supplied multi-attribute DDM FOM, independent per-attribute source regions, X-only/Y-only filtering, restoration, and conveyed source-region metadata |
| `cpp-tck.regional-multi-attribute-update-contract` | Standard adapter-backed independent regional multi-attribute filtering contract |
| `cpp-tck.regional-three-dimensional-overlap` | Adapter-supplied three-dimensional DDM FOM, complete-overlap discovery/reflection, one-dimension-at-a-time suppression, restoration, and conveyed source-region metadata |
| `cpp-tck.regional-three-dimensional-overlap-contract` | Standard adapter-backed complete three-dimensional regional-overlap contract |
| `cpp-tck.ownership-transfer-regional-update-contract` | Pure standard contract for ownership transfer and regional update association state |
| `cpp-tck.attribute-scope-advisories` | Attribute In/Out Of Scope callbacks, regional source and subscription transitions, switch suppression, and stale evoked-callback handling |
| `cpp-tck.attribute-scope-advisories-contract` | Standard adapter-backed attribute-scope switch, transition, and stale-callback contract |
| `cpp-tck.regional-declaration-relevance-advisories` | Active and passive regional object and interaction subscriptions, with standard start/stop-registration and turn-interactions-on/off advisories |
| `cpp-tck.regional-declaration-relevance-advisories-contract` | Standard adapter-backed regional declaration-relevance advisory contract |
| `cpp-tck.regional-interaction-routing` | Region-qualified ordinary interaction publication/subscription, overlap routing, disjoint suppression, conveyed region designators, and declaration changes |
| `cpp-tck.regional-interaction-routing-contract` | Standard adapter-backed regional interaction routing contract |
| `cpp-tck.default-region-interaction-routing` | Ordinary interaction routing across explicit regional subscriptions and the implicit default region, including disjoint suppression, restoration, and conveyed empty region metadata |
| `cpp-tck.default-region-interaction-routing-contract` | Standard adapter-backed explicit and implicit default-region interaction routing contract |
| `cpp-tck.zero-dimensional-regional-interaction` | Explicit zero-dimensional interaction realizations do not overlap an ordinary/default subscription after an ordinary baseline delivery |
| `cpp-tck.zero-dimensional-regional-interaction-contract` | Standard adapter-backed zero-dimensional regional interaction non-overlap contract |
| `cpp-tck.multi-region-interaction-routing` | Multiple explicit source regions are union-routed without duplicate callbacks, while matching and disjoint subscriptions receive only eligible interactions |
| `cpp-tck.multi-region-interaction-routing-contract` | Standard adapter-backed multi-region interaction routing contract |
| `cpp-tck.regional-interaction-empty-subscription-sets` | Empty regional interaction subscription and unsubscription sets are no-ops, while non-empty unsubscription removes the route |
| `cpp-tck.regional-interaction-empty-subscription-sets-contract` | Standard adapter-backed regional interaction empty subscription-set contract |
| `cpp-tck.regional-interaction-source-region-snapshot` | Send-time source-region capture for queued ordinary regional interactions, disjoint suppression after source mutation, restored-overlap routing, and conveyed source-region metadata |
| `cpp-tck.regional-interaction-source-region-snapshot-contract` | Standard adapter-backed regional interaction source-region snapshot contract |
| `cpp-tck.regional-interaction-subscription-filtering` | Ordinary receive-order regional interaction filtering, explicit empty-region no-op behavior, overlap and disjoint delivery, callback-time subscription movement, conveyed source-region metadata, and standard region failures |
| `cpp-tck.regional-interaction-subscription-filtering-contract` | Standard adapter-backed regional interaction subscription-filtering contract |
| `cpp-tck.regional-interaction-region-validation` | Atomic rejection of region-qualified interaction sends and subscriptions that contain dimensions unavailable to the interaction class, followed by valid delivery |
| `cpp-tck.regional-interaction-region-validation-contract` | Standard adapter-backed regional interaction region-context validation contract |
| `cpp-tck.timestamped-regional-interaction` | Timestamped region-qualified interaction delivery, constrained grants, retraction, timestamp/order metadata, and conveyed region designators |
| `cpp-tck.timestamped-regional-interaction-contract` | Standard adapter-backed timestamped regional interaction delivery and retraction contract |
| `cpp-tck.timestamped-regional-interaction-regulation-reenable` | Queued timestamped regional interaction survives Time Regulation disable/re-enable with changed lookahead, preserving the source-region snapshot, Query Lookahead, grant ordering, metadata, and terminal retraction |
| `cpp-tck.timestamped-regional-interaction-regulation-reenable-contract` | Standard adapter-backed timestamped regional interaction Time Regulation re-enable contract with changed lookahead |
| `cpp-tck.timestamped-regional-interaction-alternate-advances` | Timestamped regional interaction delivery through Flush Queue Request, Time Advance Request Available, and Next Message Request Available, including distinct actual/optimistic FQR times, a post-grant send at actual time plus lookahead, source-region metadata, callback ordering, and backward-time failures |
| `cpp-tck.timestamped-regional-interaction-alternate-advances-contract` | Standard adapter-backed timestamped regional interaction alternate-advance and actual/optimistic post-grant bound contract |
| `cpp-tck.timestamped-regional-interaction-no-overlap` | Timestamped regional interaction retraction handles remain valid and terminalize correctly when the published source region has no overlapping subscriber |
| `cpp-tck.timestamped-regional-interaction-no-overlap-contract` | Standard adapter-backed timestamped regional interaction no-overlap and retraction contract |
| `cpp-tck.timestamped-regional-interaction-subscription-replacement` | Queued timestamped regional interaction is suppressed rather than retargeted when the receiver replaces region A with disjoint region B, then a later source-B interaction is delivered once with replacement region metadata |
| `cpp-tck.timestamped-regional-interaction-subscription-replacement-contract` | Standard adapter-backed timestamped regional interaction subscription-replacement contract |
| `cpp-tck.timestamped-regional-interaction-source-resignation` | A queued timestamped regional interaction remains deliverable after its producer resigns, preserving producer, source-region, payload, time, order, and retraction metadata |
| `cpp-tck.timestamped-regional-interaction-source-resignation-contract` | Standard adapter-backed timestamped regional interaction source-resignation contract |
| `cpp-tck.timestamped-regional-interaction-tar-nmr` | Timestamped regional interactions are delivered before the matching ordinary TAR and NMR grants, with source-region metadata and independent recipient query times |
| `cpp-tck.timestamped-regional-interaction-tar-nmr-contract` | Standard adapter-backed timestamped regional interaction TAR/NMR contract |
| `cpp-tck.regional-boundaries` | Zero-dimensional and partial regions, wrong-context and foreign-region failures, and region-in-use cleanup boundaries |
| `cpp-tck.regional-boundaries-contract` | Pure standard contract for incompatible, incomplete, foreign, and in-use regional DDM inputs |
| `java-tck.synchronization` | Standard synchronization-point registration, announcement, late-join participation, achievement, completion metadata, and invalid-member/duplicate-label boundaries shared with the Java TCK |
| `cpp-tck.synchronization-points` | Pre-connect and pre-join synchronization-service boundaries, omitted and empty-set global registration announcements, foreign-federation and previously-resigned member failures, valid retry after failed registration, explicit-set registration, late-join announcement, removal of a member that resigns before synchronization completes, invalid-handle failure, duplicate-label failure, achievement, and federation synchronization completion |
| `cpp-tck.synchronization-point-contract` | Standard adapter-backed federation synchronization-point contract for global and explicit-set registration, announcement, achievement, completion, callback delivery, and lifecycle boundaries |
| `cpp-tck.synchronization-point-explicit-set-late-join` | Reject `synchronizationPointAchieved` by a federate that joins after an explicit set is registered and is not included in that set |
| `cpp-tck.synchronization-point-explicit-set-late-join-contract` | Standard API contract for explicit-set late-join achievement rejection and completion by the included member |
| `cpp-tck.callback-controls` | Callback disable/enable gating around a delivered interaction under both callback models |
| `cpp-tck.callback-controls-contract` | Standard adapter-backed callback enable and disable contract for interaction delivery, callback servicing, and lifecycle cleanup |
| `cpp-tck.callback-controls-attribute-update` | Callback disable/enable gating around ordinary attribute reflection under both callback models |
| `cpp-tck.callback-controls-attribute-update-contract` | Standard adapter-backed callback enable and disable contract for ordinary attribute reflection and callback servicing |
| `cpp-tck.callback-controls-object-removal` | Callback disable/enable gating around ordinary object removal under both callback models |
| `cpp-tck.callback-controls-object-removal-contract` | Standard adapter-backed callback enable and disable contract for ordinary object removal and callback servicing |
| `cpp-tck.callback-controls-object-discovery` | Callback disable/enable gating around ordinary object discovery under both callback models |
| `cpp-tck.callback-controls-object-discovery-contract` | Standard adapter-backed callback enable and disable contract for ordinary object discovery and callback servicing |
| `cpp-tck.callback-controls-object-name-reservation` | Callback disable/enable gating around ordinary object-name reservation under both callback models |
| `cpp-tck.callback-controls-object-name-reservation-contract` | Standard adapter-backed callback enable and disable contract for ordinary object-name reservation and callback servicing |
| `cpp-tck.callback-controls-object-name-reservation-failure` | Callback disable/enable gating around a contended ordinary object-name reservation under both callback models |
| `cpp-tck.callback-controls-object-name-reservation-failure-contract` | Standard adapter-backed callback enable and disable contract for a failed ordinary object-name reservation and callback servicing |
| `cpp-tck.callback-controls-multiple-object-name-reservation` | Callback disable/enable gating around successful and mixed multiple object-name reservations under both callback models |
| `cpp-tck.callback-controls-multiple-object-name-reservation-contract` | Standard adapter-backed callback enable and disable contract for successful and mixed multiple object-name reservations and callback servicing |
| `cpp-tck.callback-controls-declaration-advisories` | Callback disable/enable gating around start/stop registration and interaction turn-on/turn-off advisories under both callback models |
| `cpp-tck.callback-controls-declaration-advisories-contract` | Standard adapter-backed callback enable and disable contract for declaration-relevance advisories and callback servicing |
| `cpp-tck.callback-controls-attribute-relevance-advisories` | Callback disable/enable gating around unnamed and named per-object attribute turn-up/turn-down advisories under both callback models |
| `cpp-tck.callback-controls-attribute-relevance-advisories-contract` | Standard adapter-backed callback enable and disable contract for per-object attribute-relevance advisories and callback servicing |
| `cpp-tck.callback-controls-attribute-value-request` | Callback disable/enable gating around ordinary attribute-value requests under both callback models |
| `cpp-tck.callback-controls-attribute-value-request-contract` | Standard adapter-backed callback enable and disable contract for ordinary attribute-value requests and callback servicing |
| `cpp-tck.callback-controls-auto-provide` | Callback disable/enable gating around the standard Auto Provide callback under both callback models |
| `cpp-tck.callback-controls-auto-provide-contract` | Standard adapter-backed callback enable and disable contract for Auto Provide and callback servicing |
| `cpp-tck.callback-controls-ownership-assumption` | Callback disable/enable gating around the standard ownership-assumption callback and acquisition handoff under both callback models |
| `cpp-tck.callback-controls-ownership-assumption-contract` | Standard adapter-backed callback enable and disable contract for ownership assumption, acquisition, and callback servicing |
| `cpp-tck.callback-controls-ownership-unavailable` | Callback disable/enable gating around the standard ownership-unavailable callback and unchanged ownership state under both callback models |
| `cpp-tck.callback-controls-ownership-unavailable-contract` | Standard adapter-backed callback enable and disable contract for ownership-unavailable denial and callback servicing |
| `cpp-tck.callback-controls-ownership-release-request` | Callback disable/enable gating around the standard ownership-release request callback and acquisition handoff under both callback models |
| `cpp-tck.callback-controls-ownership-release-request-contract` | Standard adapter-backed callback enable and disable contract for ownership release requests, acquisition, and callback servicing |
| `cpp-tck.callback-controls-ownership-acquisition-cancellation` | Callback disable/enable gating around the standard ownership-acquisition cancellation callback and unchanged ownership state under both callback models |
| `cpp-tck.callback-controls-ownership-acquisition-cancellation-contract` | Standard adapter-backed callback enable and disable contract for ownership-acquisition cancellation and callback servicing |
| `cpp-tck.callback-controls-ownership-release-denied` | Callback disable/enable gating around the standard ownership-unavailable denial callback and unchanged ownership state under both callback models |
| `cpp-tck.callback-controls-ownership-release-denied-contract` | Standard adapter-backed callback enable and disable contract for ownership-release denial and callback servicing |
| `cpp-tck.callback-controls-ownership-acquisition-notification` | Callback disable/enable gating around the standard ownership-acquisition notification and ownership handoff under both callback models |
| `cpp-tck.callback-controls-ownership-acquisition-notification-contract` | Standard adapter-backed callback enable and disable contract for ownership-acquisition notification and callback servicing |
| `cpp-tck.callback-controls-ownership-divestiture-confirmation` | Callback disable/enable gating around the standard negotiated-divestiture confirmation callback and cancellation cleanup under both callback models |
| `cpp-tck.callback-controls-ownership-divestiture-confirmation-contract` | Standard adapter-backed callback enable and disable contract for negotiated-divestiture confirmation and callback servicing |
| `cpp-tck.callback-controls-ownership-query` | Callback disable/enable gating around mixed ordinary ownership-query results and the RTI-owned joined-federate MOM query callback under both callback models |
| `cpp-tck.callback-controls-ownership-query-contract` | Standard adapter-backed callback enable and disable contract for ordinary and RTI-owned ownership-query results, MOM discovery, and callback servicing |
| `cpp-tck.callback-controls-synchronization` | Callback disable/enable gating around synchronization-point announcement and Federation Synchronized completion under both callback models |
| `cpp-tck.callback-controls-synchronization-contract` | Standard adapter-backed callback enable and disable contract for synchronization-point callbacks, callback servicing, and completion metadata |
| `cpp-tck.callback-controls-time-advance` | Callback disable/enable gating around time-regulation, time-constrained, and time-advance grant callbacks under both callback models |
| `cpp-tck.callback-controls-time-advance-contract` | Standard adapter-backed callback enable and disable contract for time-advance grants, callback servicing, and time-management cleanup |
| `cpp-tck.callback-controls-save-restore` | Callback disable/enable gating around federation save/restore lifecycle, status, and completion callbacks under both callback models |
| `cpp-tck.callback-controls-save-restore-contract` | Standard adapter-backed callback-control contract for federation save/restore callbacks, status responses, and lifecycle cleanup |
| `cpp-tck.callback-controls-save-restore-failures` | Callback disable/enable gating around standard federation save and restore failure callbacks under both callback models |
| `cpp-tck.callback-controls-save-restore-failures-contract` | Standard adapter-backed callback-control contract for federation save and restore failure reasons, callback servicing, and lifecycle cleanup |
| `cpp-tck.callback-controls-restore-request-failure` | Callback disable/enable gating around standard failed restore requests and their failure callback under both callback models |
| `cpp-tck.callback-controls-restore-request-failure-contract` | Standard adapter-backed callback-control contract for failed restore-request delivery, exact labels, and lifecycle cleanup |
| `cpp-tck.callback-controls-timestamped-attribute-update` | Callback disable/enable gating around timestamped attribute reflection and its time-advance grant under both callback models |
| `cpp-tck.callback-controls-timestamped-attribute-update-contract` | Standard adapter-backed callback-control contract for timestamped attribute reflection, exact delivery metadata, and grant ordering |
| `cpp-tck.callback-controls-timestamped-object-removal` | Callback disable/enable gating around timestamped object removal and its time-advance grant under both callback models |
| `cpp-tck.callback-controls-timestamped-object-removal-contract` | Standard adapter-backed callback-control contract for timestamped object removal, exact removal metadata, and grant ordering |
| `cpp-tck.callback-controls-timestamped-retraction` | Callback disable/enable gating around timestamped interaction retraction callbacks under both callback models |
| `cpp-tck.callback-controls-timestamped-retraction-contract` | Standard adapter-backed callback-control contract for timestamped interaction retraction and exact handle delivery |
| `cpp-tck.callback-controls-transportation` | Callback disable/enable gating around standard attribute and interaction transportation reports and confirmations under both callback models |
| `cpp-tck.callback-controls-transportation-contract` | Standard adapter-backed callback-control contract for transportation reports, confirmations, and committed state |
| `cpp-tck.callback-controls-directed-interaction` | Callback disable/enable gating around standard directed-interaction delivery, target routing, and exact callback metadata under both callback models |
| `cpp-tck.callback-controls-directed-interaction-contract` | Standard adapter-backed callback-control contract for directed-interaction target routing, metadata, suppression, release, and cleanup |
| `cpp-tck.callback-controls-federation-reports` | Callback disable/enable gating around standard federation execution, member, and missing-execution reports under both callback models |
| `cpp-tck.callback-controls-federation-reports-contract` | Standard adapter-backed callback-control contract for federation report content, suppression, release, and cleanup |
| `cpp-tck.callback-controls-attribute-scope-advisories` | Callback disable/enable gating around regional `attributesInScope` and `attributesOutOfScope` advisories under both callback models |
| `cpp-tck.callback-controls-attribute-scope-advisories-contract` | Standard adapter-backed callback-control contract for regional attribute-scope transitions, suppression, release, and cleanup |
| `cpp-tck.callback-controls-flush-queue-grant` | Callback disable/enable gating around queued timestamped interaction delivery and the standard `flushQueueGrant` callback under both callback models |
| `cpp-tck.callback-controls-flush-queue-grant-contract` | Standard adapter-backed callback-control contract for Flush Queue grant ordering, time metadata, suppression, release, and cleanup |
| `cpp-tck.callback-controls-available-time-advance-callbacks` | Callback disable/enable gating around standard Time Advance Request Available and Next Message Request Available delivery under both callback models |
| `cpp-tck.callback-controls-available-time-advance-callbacks-contract` | Standard adapter-backed callback-control contract for available time-advance delivery, interaction-before-grant ordering, time metadata, suppression, release, and cleanup |
| `cpp-tck.callback-controls-time-role-enablement` | Callback disable/enable gating around standard time-regulation and time-constrained enablement callbacks under both callback models |
| `cpp-tck.callback-controls-time-role-enablement-contract` | Standard adapter-backed callback-control contract for time-role enablement, initial-time metadata, suppression, release, and cleanup |
| `cpp-tck.asynchronous-delivery` | Asynchronous-delivery enable/disable boundaries, three-message receive-order backlog release, callback gating, `evokeCallback`, `evokeMultipleCallbacks`, and time-advance release |
| `cpp-tck.asynchronous-delivery-contract` | Standard adapter-backed asynchronous-delivery and callback-servicing contract for complete three-message backlog release, enable/disable, callback gating, explicit servicing, and time-advance release |
| `cpp-tck.federate-asynchronous-delivery-mim-attribute` | Standard-MIM `HLAboolean` state and conditional reflection across Enable/Disable Asynchronous Delivery |
| `cpp-tck.federate-asynchronous-delivery-mim-attribute-contract` | Pure standard contract for asynchronous-delivery MOM values without assuming a default or public getter |
| `cpp-tck.federate-time-constrained-mim-attribute` | Standard-MIM `HLAtimeConstrained` state, conditional reflection, direct request, and the asynchronous enable callback across Enable/Disable Time Constrained |
| `cpp-tck.federate-time-constrained-mim-attribute-contract` | Pure standard contract for time-constrained MOM values without assuming an initial state |
| `cpp-tck.federate-time-regulating-mim-attribute` | Standard-MIM `HLAtimeRegulating` state, conditional reflection, direct request, and the asynchronous enable callback across Enable/Disable Time Regulation |
| `cpp-tck.federate-time-regulating-mim-attribute-contract` | Pure standard contract for time-regulating MOM values with adapter-selected logical-time lookahead |
| `cpp-tck.federate-lookahead-mim-periodic` | Standard-MIM periodic `HLAlookahead` reports decoded as `HLAtimeInterval` before and after standard Modify/Query Lookahead |
| `cpp-tck.federate-lookahead-mim-periodic-contract` | Pure standard contract for `HLAsetTiming` report cadence and periodic lookahead value changes |
| `cpp-tck.federate-logical-time-mim-periodic` | Compare periodic standard-MIM `HLAlogicalTime` reports for a constrained federate with its successful Time Advance Grants and Query Logical Time |
| `cpp-tck.federate-logical-time-mim-periodic-contract` | Pure standard contract for periodic logical-time reports across two grants, using the adapter-selected logical-time factory |
| `cpp-tck.federation-save-restore` | Pre-connect and pre-join save/restore-service boundaries, including timestamped save request, untimed federation save/restore lifecycle, status responses, completion and failure boundaries, abort, and post-restore handle rebinding |
| `cpp-tck.federation-save-restore-contract` | Standard adapter-backed untimed federation save/restore contract for admission, lifecycle, status, completion/failure, abort, restore callbacks, handle rebinding, and lifecycle boundaries |
| `cpp-tck.restore-federate-type-count-mismatch` | Reject restore after one same-type member is replaced by a different type, even though the total joined-member count is unchanged |
| `cpp-tck.restore-federate-type-identity-rebinding` | Restore saved identities onto differently named replacement federates of the same type and verify the callback handles and successful completion |
| `cpp-tck.save-restore-queued-ro-interaction` | HLA_EVOKED-only: preserve an undelivered receive-order interaction sent before the publisher enters save-in-progress; restore after execution recreation and require exactly one callback |
| `cpp-tck.save-active-callback-resignation-guard` | HLA_EVOKED-only: reject resignation within Initiate Federate Save, then verify post-callback resignation fails the save with the standard reason and leaves survivors able to complete a fresh save |
| `cpp-tck.save-active-callback-resignation-guard-contract` | Standard C++ contract twin for the same untimed active-callback resignation and save-recovery behavior; no HLA_IMMEDIATE or timed-save claim |
| `cpp-tck.timed-save-active-callback-resignation-guard` | HLA_EVOKED-only: while a constrained member is advancing to a timed save, reject resignation from its active Initiate Federate Save callback and complete the save |
| `cpp-tck.timed-save-active-callback-resignation-guard-contract` | Standard C++ contract twin for the bounded timed-save callback order; no HLA_IMMEDIATE or FQR/TARA/NMRA claim |
| `cpp-tck.federation-restore-abort` | Start a standard federation restore, abort it, and verify `RESTORE_ABORTED` callbacks and terminal status under both callback models |
| `cpp-tck.federation-restore-abort-contract` | Pure standard C++ contract for the save prerequisite, restore initiation, abort service, terminal failure callbacks, status, and cleanup |
| `cpp-tck.federation-restore-work-item-ownership-assumption` | Preserve a pending standard ownership-assumption work item across federation save/restore under both callback models |
| `cpp-tck.federation-restore-work-item-ownership-assumption-contract` | Pure standard C++ contract for restored ownership-assumption delivery, callback gating, metadata, and non-premature ownership transfer |
| `java-tck.save-restore` | Java-parity view of standard federation save/restore admission, status, completion/failure, abort, restore callbacks, and handle rebinding |
| `cpp-tck.federation-save-restore-interlocks` | Representative declaration, object, interaction, ownership, time, DDM, synchronization, and advisory services rejected with `SaveInProgress` and `RestoreInProgress` |
| `cpp-tck.federation-save-restore-interlocks-contract` | Standard adapter-backed contract for representative declaration, object, interaction, ownership, time, DDM, synchronization, and advisory service interlocks during federation save and restore |
| `cpp-tck.timed-federation-save-restore` | Timestamped federation save/restore, queued timestamped interaction recovery, Flush Queue delivery, and retraction |
| `cpp-tck.timed-federation-save-restore-contract` | Standard adapter-backed contract for timestamped federation save/restore, queued interaction recovery, Flush Queue delivery, and retraction |
| `cpp-tck.timed-regional-interaction-save-restore` | Timestamped save/restore of a queued regional interaction with source-region metadata and retraction state |
| `cpp-tck.timed-regional-interaction-save-restore-contract` | Standard adapter-backed contract for timestamped regional interaction save/restore, conveyed-region metadata, Flush Queue delivery, and retraction |
| `cpp-tck.timed-default-region-interaction-save-restore` | Timestamped save/restore of a queued default-region interaction, including empty source-region metadata and retraction state |
| `cpp-tck.timed-default-region-interaction-save-restore-contract` | Standard adapter-backed contract for timestamped default-region interaction save/restore and empty source-region metadata |
| `cpp-tck.timed-default-region-attribute-save-restore` | Timestamped save/restore of a queued default-region attribute update, including empty source-region metadata, Flush Queue delivery, and retraction state |
| `cpp-tck.timed-default-region-attribute-save-restore-contract` | Standard adapter-backed contract for timestamped default-region attribute save/restore, reflection metadata, Flush Queue delivery, and retraction |
| `java-tck.transport-order` | Receive/timestamp order controls, default and per-instance order and transport controls, request/confirmation boundaries, invalid class/object/attribute/transport boundaries, transport queries, and delivered transport identity |
| `cpp-tck.transport-order` | Independently selectable portable ordinary order and transportation controls, invalid-handle boundaries, transport queries, and delivered transport identity |
| `cpp-tck.transport-order-contract` | Standard adapter-backed ordinary order and transportation contract for default and per-instance controls, queries, invalid-handle boundaries, and delivered transport identity |
| `cpp-tck.transportation-type-change` | Ordinary attribute and interaction transportation-type changes, pending versus immediate confirmations, before/after delivery, and committed query reports |
| `cpp-tck.transportation-type-change-contract` | Pure standard C++ contract for ordinary attribute and interaction transportation-type changes and confirmation/report callbacks |
| `java-tck.relevance-advisories` | Pre-connect and pre-join support-switch accessor boundaries, advisory/support-switch state, active/passive declaration relevance, registration and interaction turn-on/turn-off callbacks, named update-rate callbacks, and active per-attribute update-rate queries |
| `cpp-tck.relevance-advisories-contract` | Standard adapter-backed advisory and support-switch contract for lifecycle accessors, declaration relevance, registration/interaction callbacks, and update-rate queries |
| `cpp-tck.attribute-relevance-known-class` | Adapter-FOM-driven known-class policy, inherited object discovery, known-attribute turn-up/turn-down advisories, and suppression of derived-only declarations |
| `cpp-tck.attribute-relevance-known-class-contract` | Standard adapter-backed contract for known-class filtering of inherited attribute-relevance advisories |
| `cpp-tck.attribute-relevance-known-class-disabled` | Adapter-FOM-driven disabled known-class policy, inherited object discovery, and subscription-driven advisories for both known and derived-only attributes |
| `cpp-tck.attribute-relevance-known-class-disabled-contract` | Standard adapter-backed contract for subscription-driven advisories with known-class policy disabled |
| `cpp-tck.delay-subscription-evaluation-interaction` | Standard Delay Subscription Evaluation switch composition, ordinary interaction retention across a late subscription, callback-boundary subscription rechecking, and suppression after unsubscribe under both callback models |
| `cpp-tck.delay-subscription-evaluation-directed-interaction` | Standard Delay Subscription Evaluation switch composition, directed interaction retention across a late target subscription, callback-boundary selector rechecking, and suppression after unsubscribe under both callback models |
| `cpp-tck.delay-subscription-evaluation-attribute-update` | Standard Delay Subscription Evaluation switch composition, known-object attribute-update retention across a late declaration, callback-boundary subscription rechecking, and suppression after unsubscribe under both callback models |
| `cpp-tck.delay-subscription-evaluation-receive-order-regional-attribute-update` | Ordinary regional attribute-update retention across late matching subscription, send-time committed source bounds, and suppression after a receiving-range change under both callback models |
| `cpp-tck.delay-subscription-evaluation-receive-order-regional-attribute-update-contract` | Standard C++ contract twin for receive-order regional attribute subscription re-evaluation; no Java twin is claimed |
| `cpp-tck.delay-subscription-evaluation-timestamped-interaction` | Standard Delay Subscription Evaluation switch composition, timestamped interaction retention until a time-constrained grant, timestamp/order/retraction metadata, and suppression after unsubscribe at the next grant |
| `cpp-tck.delay-subscription-evaluation-interaction-contract` | Pure standard C++ contract twin for ordinary interaction subscription re-evaluation at the callback boundary |
| `cpp-tck.delay-subscription-evaluation-timestamped-directed-interaction` | Standard Delay Subscription Evaluation switch composition, timestamped directed-interaction retention until a time-constrained grant, target/order metadata, and suppression after unsubscribe at the next grant |
| `cpp-tck.delay-subscription-evaluation-directed-interaction-contract` | Pure standard C++ contract twin for directed interaction subscription re-evaluation at the callback boundary |
| `cpp-tck.delay-subscription-evaluation-timestamped-attribute-update` | Standard Delay Subscription Evaluation switch composition, timestamped attribute-update retention until a time-constrained grant, timestamp/order/retraction metadata, and suppression after unsubscribe at the next grant |
| `cpp-tck.delay-subscription-evaluation-timestamped-regional-attribute-update` | Timestamped regional attribute re-evaluation at the constrained grant, including source-region metadata and suppression after unsubscribe |
| `cpp-tck.delay-subscription-evaluation-timestamped-regional-interaction` | Timestamped regional interaction re-evaluation at the constrained grant, including source-region metadata and suppression after unsubscribe |
| `cpp-tck.delay-subscription-evaluation-attribute-update-contract` | Pure standard C++ contract twin for ordinary attribute subscription re-evaluation at the callback boundary |
| `cpp-tck.delay-subscription-evaluation-timestamped-interaction-contract` | Pure standard C++ contract twin for timestamped interaction subscription re-evaluation at the time-constrained grant boundary |
| `cpp-tck.delay-subscription-evaluation-timestamped-directed-interaction-contract` | Pure standard C++ contract twin for timestamped directed interaction subscription re-evaluation at the time-constrained grant boundary |
| `cpp-tck.delay-subscription-evaluation-timestamped-attribute-update-contract` | Pure standard C++ contract twin for timestamped attribute subscription re-evaluation at the time-constrained grant boundary |
| `cpp-tck.delay-subscription-evaluation-timestamped-regional-attribute-update-contract` | Pure standard C++ contract twin for timestamped regional attribute subscription re-evaluation |
| `cpp-tck.delay-subscription-evaluation-timestamped-regional-interaction-contract` | Pure standard C++ contract twin for timestamped regional interaction subscription re-evaluation |
| `cpp-tck.update-rate-queries` | Named-rate lookup, active/passive/default subscription effects, unsubscribe reset, per-federate isolation, and invalid rate/object/attribute boundaries |
| `cpp-tck.update-rate-queries-contract` | Standard adapter-backed update-rate query contract |
| `cpp-tck.federation-teardown-isolation` | Two similarly named live executions keep independent named update-rate admission history when one execution is resigned and destroyed |
| `cpp-tck.federation-teardown-isolation-contract` | Standard adapter-backed contract for update-rate isolation across federation teardown |
| `cpp-tck.mixed-update-rate-subscriptions` | Ordinary mixed-rate attribute delivery: an active named best-effort subscription is reduced while a default-rate reliable attribute remains deliverable, with transport-aware callback aggregation |
| `cpp-tck.mixed-update-rate-subscriptions-contract` | Standard adapter-backed contract for independent named and default update-rate subscriptions |
| `cpp-tck.attribute-relevance-rate-reissue` | Ordinary Attribute Relevance Advisory rate transitions: a lower-rate peer is silent, active-maximum changes reissue Turn Updates On with the new designator, peer removal refreshes the surviving rate, and the final unsubscribe turns updates off |
| `cpp-tck.attribute-relevance-rate-reissue-contract` | Standard adapter-backed contract for update-rate-driven Attribute Relevance Advisory reissue and final turn-off |
| `cpp-tck.timestamped-attribute-update-rate-reduction` | Adapter-FOM-driven timestamped rate reduction: reliable attributes remain deliverable, an active named best-effort subscription suppresses excess passels, and suppressed retraction handles reach the standard terminal boundary |
| `cpp-tck.timestamped-attribute-update-rate-reduction-contract` | Standard adapter-backed contract for timestamped update-rate reduction and retraction |
| `cpp-tck.handle-wire-formats` | Dimension, region, and message-retraction handle encoding/decoding, direct-buffer and `VariableLengthData&` parity, encoded-length and truncated-buffer checks, copied-handle value semantics, and DDM/timestamped-service boundaries |
| `cpp-tck.handle-wire-formats-contract` | Standard adapter-backed handle encoding and decoding contract |
| `cpp-tck.public-handle-decoding` | Every official federation-scoped handle decoder: lifecycle boundaries, live handle round trips, timestamped message-retraction decoding, and malformed-input rejection |
| `cpp-tck.public-handle-decoding-contract` | Standard adapter-backed public handle-decoding contract |
| `java-tck.ownership` | Pre-connect and pre-join ownership-service boundaries, ownership queries (including unowned reports), invalid object/attribute boundaries, assumption offers, negotiated and If Wanted acquisition/divestiture, If Available acquisition/unavailability, unconditional divestiture, denial, and cancellation |
| `cpp-tck.ownership-management-contract` | Standard adapter-backed ordinary attribute-ownership contract for queries, assumption offers, negotiated and If Wanted acquisition/divestiture, If Available acquisition, unconditional divestiture, denial, cancellation, callbacks, and lifecycle boundaries |
| `cpp-tck.ownership-service-boundaries` | Portable standard ownership-service slice covering queries, acquisition, divestiture, cancellation, callback boundaries, and resignation cleanup |
| `cpp-tck.ownership-service-boundaries-contract` | Pure standard C++ contract for ordinary ownership-service boundaries |
| `cpp-tck.partial-attribute-ownership-transfer` | Multi-attribute ownership acquisition and cancellation with an If Wanted transfer of only the uncanceled attribute, including release, cancellation, acquisition, tag, and ownership-state assertions |
| `cpp-tck.partial-attribute-ownership-transfer-contract` | Standard adapter-backed partial attribute ownership-transfer contract for acquisition cancellation, Divestiture If Wanted, ownership callbacks, and lifecycle cleanup |
| `cpp-tck.ownership-acquisition-publication-fence` | Publication, pending-state, and partial-result boundaries for regular and If Available ownership acquisition, including direct acquisition of an unowned attribute, release denial, and callback metadata |
| `cpp-tck.ownership-acquisition-publication-fence-contract` | Standard adapter-backed ownership-acquisition publication-fence contract using only the official API and adapter-supplied multi-attribute FOM |
| `cpp-tck.ownership-acquisition-if-available` | Dedicated If Available ownership-acquisition unavailable callback and post-divestiture transfer boundary |
| `cpp-tck.ownership-acquisition-if-available-contract` | Pure standard C++ contract for If Available acquisition, unavailable metadata, ownership transfer, and lifecycle cleanup |
| `cpp-tck.attribute-ownership-acquisition-cancellation` | Cancel a pending ordinary attribute ownership acquisition without transferring ownership |
| `cpp-tck.attribute-ownership-acquisition-cancellation-contract` | Pure standard C++ contract for ordinary attribute ownership-acquisition cancellation, confirmation metadata, and stable ownership |
| `cpp-tck.attribute-ownership-release-denied` | Deny a pending ordinary ownership-acquisition request and verify the unavailable callback, exact tags, and unchanged ownership |
| `cpp-tck.attribute-ownership-release-denied-contract` | Pure standard C++ contract for ownership-release denial and unavailable notification |
| `cpp-tck.attribute-ownership-divestiture-if-wanted` | Complete a one-attribute pending regular acquisition through Divestiture If Wanted and verify its returned set, callback tag, and ownership transfer |
| `cpp-tck.attribute-ownership-divestiture-if-wanted-contract` | Pure standard C++ contract for Divestiture If Wanted and its acquisition handoff |
| `cpp-tck.privilege-to-delete-transfer` | Transfer `HLAprivilegeToDeleteObject` through regular acquisition and Divestiture If Wanted; verify the former holder is rejected and the new holder can delete, with Java parity |
| `cpp-tck.privilege-to-delete-transfer-contract` | Standard contract twin for transferable delete privilege and deletion eligibility |
  | `cpp-tck.privilege-to-delete-publication-eligibility` | Verify the delete privilege must be published before acquisition; an unpublished attempt reports `AttributeNotPublished` without changing ownership |
  | `cpp-tck.privilege-to-delete-publication-eligibility-contract` | Standard contract twin for delete-privilege publication eligibility |
| `cpp-tck.attribute-ownership-query-owner-report` | Query one known owned attribute and verify the standard owner handle in Inform Attribute Ownership |
| `cpp-tck.attribute-ownership-query-owner-report-contract` | Pure standard C++ contract for the owner-report path of Attribute Ownership Query |
| `cpp-tck.attribute-ownership-query-unowned-result` | Query a mixed-ownership object and verify the owned and not-owned callback partitions |
| `cpp-tck.attribute-ownership-query-unowned-result-contract` | Pure standard C++ contract for the ordinary owned and not-owned query-result partitions |
| `cpp-tck.attribute-ownership-query-rti-owned-result` | Query the standard joined-federate MIM handle attribute and verify the RTI-owned callback |
| `cpp-tck.attribute-ownership-query-rti-owned-result-contract` | Pure standard C++ contract for the RTI-owned ownership-query result |
| `cpp-tck.unconditional-attribute-ownership-divestiture` | Standard unconditional divestiture with regular acquisition, initial If Available rejection, ownership-assumption eligibility, exact tags, and post-divestiture If Available retry |
| `cpp-tck.unconditional-attribute-ownership-divestiture-contract` | Pure standard C++ contract for multi-recipient unconditional attribute ownership divestiture |
| `cpp-tck.ownership-query-partition-cleanup` | Partition mixed owned/unowned attribute-query results, reject invalid query handles, and suppress stale query results after object removal |
| `cpp-tck.ownership-query-partition-cleanup-contract` | Standard adapter-backed ownership-query partition and cleanup contract using only the official API and adapter-supplied multi-attribute FOM |
| `cpp-tck.ownership-query-save-restore-results` | Restore the saved federate owner after a post-save negotiated transfer, then distinguish federate-owned, unowned, and RTI-owned query results |
| `cpp-tck.ownership-query-save-restore-results-contract` | Pure standard API contract twin for all three ownership-query result kinds after federation restore |
| `cpp-tck.divestiture-if-wanted-mixed-acquirers` | Transfers independently pending attributes to mixed regular and If Available acquirers with Divestiture If Wanted; immediate mode uses regular pending acquisition to preserve the standard pending boundary |
| `cpp-tck.divestiture-if-wanted-mixed-acquirers-contract` | Standard adapter-backed mixed-acquirer Divestiture If Wanted contract with exact attribute-set transfer, callback tags, ownership state, and cleanup |
| `cpp-tck.ownership-acquisition-cancellation-transfer-race` | Standard two-model ownership transfer: evoked cancellation begins from the owner release callback and Divestiture If Wanted wins the terminal race; immediate mode verifies the same transfer through a deterministic pending acquisition |
| `cpp-tck.ownership-acquisition-cancellation-transfer-race-contract` | Pure standard C++ contract for acquisition cancellation and Divestiture If Wanted transfer under both callback models; the adapter owns provider, FOM, endpoint, and callback configuration |
| `cpp-tck.negotiated-divestiture-partial-acquisition-cancellation` | Cancels one attribute of a negotiated multi-attribute divestiture, confirms only the retained attribute, and verifies exact transfer, tags, cancellation, and ownership state under both callback models |
| `cpp-tck.negotiated-divestiture-partial-acquisition-cancellation-contract` | Standard adapter-backed partial negotiated-divestiture cancellation contract for exact retained-attribute transfer, tags, callbacks, ownership state, and cleanup |
| `cpp-tck.negotiated-divestiture-cancellation` | Negotiated divestiture confirmation for a pending acquisition, cancellation back to the ordinary release path, ownership preservation, and acquisition-cancellation confirmation |
| `cpp-tck.negotiated-divestiture-cancellation-contract` | Standard adapter-backed negotiated divestiture cancellation contract |
| `cpp-tck.negotiated-divestiture-confirmation-flow` | Ordinary negotiated divestiture request, acquisition-tagged owner confirmation request, owner confirmation, confirmation-tagged acquisition callback, and before/after ownership queries |
| `cpp-tck.negotiated-divestiture-confirmation-flow-contract` | Pure standard C++ contract for the negotiated-divestiture confirmation and acquisition handoff |
| `cpp-tck.negotiated-divestiture-pre-delivery-cancellation` | Cancels a pending acquisition before evoked negotiated-divestiture callback delivery, suppressing stale owner callbacks and preserving ownership |
| `cpp-tck.negotiated-divestiture-pre-delivery-cancellation-contract` | Standard adapter-backed pre-delivery negotiated cancellation contract |
| `cpp-tck.negotiated-willing-to-acquire-continuation` | Negotiated divestiture continuation to the second candidate after the first candidate cancels, preserving tags and ownership state; evoked mode uses Willing-to-Acquire reservations and immediate mode verifies the standard unavailable boundary with a regular pending continuation |
| `cpp-tck.negotiated-willing-to-acquire-continuation-contract` | Pure standard C++ contract for negotiated willing-to-acquire continuation under both callback models; the adapter owns provider, FOM, endpoint, and callback configuration |
| `cpp-tck.timed-live-tso-regional-attribute-update-multi-recipient-negotiated-regular-candidate-continuation-after-restore` | Two-model timed regional ownership continuation: evoked delivery retains the regular candidate through negotiated divestiture, while immediate delivery verifies the standard If Available boundary and synchronous ordinary ownership-release/divestiture after queued delivery |
| `cpp-tck.timed-live-tso-regional-attribute-update-multi-recipient-negotiated-regular-candidate-continuation-after-restore-contract` | Pure standard C++ contract for the timed regional ownership continuation; provider, FOM, endpoint, logical-time, and callback configuration remain adapter inputs under both callback models |
| `cpp-tck.timed-live-tso-regional-attribute-update-multi-recipient-negotiated-regular-pre-delivery-cancel-after-restore` | Promoted two-model cancellation of a regular negotiated ownership transfer before confirmation callback delivery after timed regional attribute save/restore: evoked mode preserves publisher ownership and cancels the surviving acquisition reservation, while immediate mode verifies the standard unavailable cancellation window and synchronous ordinary ownership handoff |
| `cpp-tck.timed-live-tso-regional-attribute-update-multi-recipient-negotiated-regular-pre-delivery-cancel-after-restore-contract` | Promoted pure standard C++ contract for pre-delivery negotiated cancellation after timed regional restore; evoked mode covers the cancellation route and immediate mode covers the standard callback-window boundary, with provider, FOM, endpoint, logical-time, and callback configuration remaining adapter inputs |
| `cpp-tck.timed-live-tso-regional-attribute-update-multi-recipient-negotiated-regular-confirmation-cancel-after-restore` | Promoted two-model regular-to-regular negotiated ownership cancellation after Request Divestiture Confirmation: evoked mode preserves publisher ownership, rejects stale Confirm Divestiture, and cancels the surviving acquisition reservation, while immediate mode verifies the standard unavailable cancellation window and synchronous ordinary ownership handoff |
| `cpp-tck.timed-live-tso-regional-attribute-update-multi-recipient-negotiated-regular-confirmation-cancel-after-restore-contract` | Promoted pure standard C++ contract for post-confirmation negotiated cancellation after timed regional restore; evoked mode covers the full cancellation route and immediate mode covers the standard callback-window boundary, with provider, FOM, endpoint, logical-time, and callback configuration remaining adapter inputs |
| `cpp-tck.resign-pending-acquisition-rejection` | Rejects unconditional resignation while ownership acquisition is pending, then cancels that work during standard cancel-then-delete-then-divest resignation |
| `cpp-tck.resign-pending-acquisition-rejection-contract` | Standard adapter-backed pending-acquisition resignation rejection contract |
| `cpp-tck.resign-cancel-pending-acquisition` | Cancels pending ownership-acquisition work during standard resignation and prevents a stale owner-release callback under both callback models |
| `cpp-tck.resign-cancel-pending-acquisition-contract` | Standard adapter-backed pending-acquisition cancellation contract |
| `cpp-tck.resign-cancel-if-available-pending` | Cancels a pending If Available ownership-acquisition reservation during standard resignation and suppresses stale acquisition/unavailable delivery under both callback models |
| `cpp-tck.resign-cancel-if-available-pending-contract` | Standard adapter-backed If Available cancellation contract |
| `cpp-tck.resign-cancel-negotiated-pending` | Cancels a pending negotiated ownership transfer during standard resignation and suppresses stale owner divestiture/release callbacks under both callback models |
| `cpp-tck.resign-cancel-negotiated-pending-contract` | Standard adapter-backed negotiated cancellation contract |
| `cpp-tck.ownership-transfer-regional-update` | Three-federate regional ownership transfer, former-owner update rejection, default-source delivery after transfer, and explicit replacement update-region association |
| `cpp-tck.ownership-transfer-deferred-regional-update` | Non-owner deferred update-region association is promoted at regular ownership transfer, with owner-release, acquisition, ownership, update, and conveyed source-region assertions |
| `cpp-tck.ownership-transfer-deferred-regional-update-contract` | Standard adapter-backed deferred ownership/update-region promotion contract |
| `java-tck.ordinary-edges` | Passive-delivery boundaries, idempotent object/interaction declarations, unsubscribed delivery suppression, and standard invalid-class/object/attribute/publication/parameter failures |
| `cpp-tck.ordinary-edges-contract` | Standard adapter-backed ordinary delivery, declaration, unsubscription, unpublication, and negative-boundary contract |
| `cpp-tck.fom-model` | Rich valid FOM hierarchy, inheritance, dimensions, update rates, transportation, advisory switches, declarations, and representative typed delivery |
| `cpp-tck.fom-model-contract` | Standard adapter-backed FOM model contract for hierarchy, inheritance, dimensions, update rates, transportation, declarations, and representative typed delivery |
| `cpp-tck.inherited-object-attribute-projection` | Derived object discovery through base and derived subscriptions, base-only inherited-attribute projection, derived-attribute retention, and ordinary reflection metadata |
| `cpp-tck.inherited-object-attribute-projection-contract` | Standard adapter-backed inherited object-attribute projection contract |
| `cpp-tck.fom-empty-module-validation-contract` | Standard adapter-backed empty-module validation contract for valid and invalid FOM module boundaries |
| `cpp-tck.fom-time-representation-valid` | Create/join against FDDs selecting HLAinteger64Time and HLAfloat64Time; verify public factory selection, epsilon arithmetic, and time/interval encoding round trips |
| `cpp-tck.fom-time-representation-valid-contract` | Standard adapter-backed Table 21 time-representation support slice for integer64 and float64 values and intervals; not exhaustive representation or conformance evidence |
| `cpp-tck.custom-transportation-interaction-delivery` | Adapter-declared custom transportation lookup, ordinary interaction publication/subscription/send delivery, received transportation identity, and standard transportation query reporting |
| `cpp-tck.custom-transportation-interaction-delivery-contract` | Standard adapter-backed contract for custom FOM transportation lookup, ordinary interaction delivery, received transportation identity, and transportation query reporting |
| `cpp-tck.custom-transportation-attribute-delivery` | Adapter-declared custom transportation with ordinary object publication/subscription, registration/discovery, attribute update/reflection, name round-trips, and transportation identity |
| `cpp-tck.custom-transportation-attribute-delivery-contract` | Standard adapter-backed contract for ordinary custom FOM transportation attribute delivery and discovery/reflection metadata |
| `cpp-tck.custom-transportation-timestamped-attribute-delivery` | Adapter-declared custom transportation with timestamped ordinary object publication/subscription, registration/discovery, Update/Reflect delivery, time/order/retraction metadata, and transportation identity |
| `cpp-tck.custom-transportation-timestamped-attribute-delivery-contract` | Standard adapter-backed contract for timestamped custom FOM transportation attribute delivery, constrained grants, retraction, and reflection metadata |
| `cpp-tck.custom-transportation-timestamped-attribute-alternate-advances` | Adapter-declared custom transportation through timestamped ordinary attribute delivery with Flush Queue, Time Advance Request Available, and Next Message Request Available |
| `cpp-tck.custom-transportation-timestamped-attribute-alternate-advances-contract` | Standard adapter-backed contract for custom transportation through timestamped ordinary attribute alternate advances, grant boundaries, and retraction |
| `cpp-tck.custom-transportation-timestamped-interaction-alternate-advances` | Adapter-declared custom transportation through timestamped ordinary interaction delivery with Flush Queue, Time Advance Request Available, and Next Message Request Available |
| `cpp-tck.custom-transportation-timestamped-interaction-alternate-advances-contract` | Standard adapter-backed contract for custom transportation through timestamped ordinary interaction alternate advances, grant boundaries, and retraction |
| `cpp-tck.custom-transportation-timestamped-directed-interaction-alternate-advances` | Adapter-declared custom transportation through timestamped directed-interaction delivery to a registered target with Flush Queue, Time Advance Request Available, and Next Message Request Available |
| `cpp-tck.custom-transportation-timestamped-directed-interaction-alternate-advances-contract` | Standard adapter-backed contract for custom transportation through timestamped directed-interaction alternate advances, target identity, grant boundaries, and retraction |
| `cpp-tck.custom-transportation-regional-attribute-delivery` | Adapter-declared custom transportation with ordinary regional attribute publication/subscription/update delivery, conveyed source-region metadata, overlap filtering, and both callback models |
| `cpp-tck.custom-transportation-regional-attribute-delivery-contract` | Standard adapter-backed contract for custom FOM transportation regional attribute delivery, region metadata, overlap filtering, and value-update requests |
| `cpp-tck.custom-transportation-regional-interaction-delivery` | Adapter-declared custom transportation with ordinary regional interaction publication/subscription/send delivery, conveyed source-region metadata, parameter delivery, and both callback models |
| `cpp-tck.custom-transportation-regional-interaction-delivery-contract` | Standard adapter-backed contract for custom FOM transportation regional interaction delivery, region metadata, overlap filtering, and parameter/tag identity |
| `cpp-tck.custom-transportation-timestamped-delivery` | Adapter-declared custom transportation with timestamped interaction publication/subscription/send delivery, constrained grants, payload/tag/time/order/retraction metadata, and no region metadata |
| `cpp-tck.custom-transportation-timestamped-delivery-contract` | Standard adapter-backed contract for timestamped custom FOM transportation interaction delivery, constrained grants, retraction, and transportation metadata |
| `cpp-tck.custom-transportation-timestamped-directed-delivery` | Adapter-declared custom transportation with timestamped directed-interaction publication/subscription/send delivery to a registered target, constrained grants, payload/tag/target/time/order/retraction metadata, and no region metadata |
| `cpp-tck.custom-transportation-timestamped-directed-delivery-contract` | Standard adapter-backed contract for timestamped custom FOM transportation directed-interaction delivery, target discovery, constrained grants, retraction, and transportation metadata |
| `cpp-tck.custom-transportation-timestamped-regional-attribute-delivery` | Adapter-declared custom transportation with timestamped regional attribute publication/subscription/update delivery, region metadata, retraction, DDM overlap, and both callback models |
| `cpp-tck.custom-transportation-timestamped-regional-attribute-delivery-contract` | Standard adapter-backed contract for timestamped custom FOM transportation regional attribute delivery, region metadata, overlap filtering, retraction, and value-update requests |
| `cpp-tck.custom-transportation-timestamped-regional-interaction-delivery` | Adapter-declared custom transportation with timestamped regional interaction publication/subscription/delivery, region metadata, retraction, DDM overlap, and both callback models |
| `cpp-tck.custom-transportation-timestamped-regional-interaction-delivery-contract` | Standard adapter-backed contract for timestamped custom FOM transportation regional interaction delivery, region metadata, overlap filtering, retraction, and time-advance grants |
| `cpp-tck.fom-module-composition` | Create-time FOM module composition and join-time module addition with shared declaration handles |
| `cpp-tck.fom-module-composition-contract` | Standard adapter-backed FOM module-composition contract for create-time and join-time module addition with shared declaration handles |
| `cpp-tck.fom-additional-module-join-atomicity` | Reject invalid additional FOM modules without mutating membership or declarations, then compose shared handles on a valid follow-up join |
| `cpp-tck.fom-additional-module-join-atomicity-contract` | Standard adapter-backed atomic additional-FOM join rejection contract |
| `cpp-tck.fom-transportation-handle-stability` | Preserve existing and newly composed transportation handle identity across an additional-FOM join |
| `cpp-tck.fom-transportation-handle-stability-contract` | Standard adapter-backed transportation handle/name stability contract for additional-FOM composition |
| `cpp-tck.fom-dimension-handle-stability` | Preserve dimension handle identity, metadata, and object/interaction class associations across an additional-FOM join; the adapter supplies the rich and additional FOM names |
| `cpp-tck.fom-dimension-handle-stability-contract` | Standard adapter-backed dimension handle/name, upper-bound, and class-association contract for additional-FOM composition |
| `cpp-tck.fom-update-rate-value-stability` | Preserve a rich-FOM update-rate value and compose a new adapter-supplied update-rate designator across an additional-FOM join |
| `cpp-tck.fom-update-rate-value-stability-contract` | Standard adapter-backed update-rate value composition and base-value stability contract for additional-FOM joins |
| `cpp-tck.interaction-class-lookup-lifecycle` | Standard interaction-class handle/name lookup across pre-connect, pre-join, invalid-input, and additional-FOM composition boundaries |
| `cpp-tck.interaction-class-lookup-lifecycle-contract` | Pure standard C++ contract for stable base/extension interaction handles, name round trips, and standard lookup exceptions using adapter-supplied FOM modules |
| `cpp-tck.object-class-lookup-lifecycle` | Standard object-class handle/name lookup across pre-connect, pre-join, invalid-input, and additional-FOM composition boundaries |
| `cpp-tck.object-class-lookup-lifecycle-contract` | Pure standard C++ contract for stable base/extension object-class handles, name round trips, and standard lookup exceptions using adapter-supplied FOM modules |
| `cpp-tck.attribute-lookup-lifecycle` | Standard attribute handle/name lookup across pre-connect, pre-join, inherited object-class definitions, invalid-input, and cross-federate identity boundaries |
| `cpp-tck.attribute-lookup-lifecycle-contract` | Pure standard C++ contract for inherited base/derived attribute handles, name round trips, and standard lookup exceptions using an adapter-supplied rich FOM model |
| `cpp-tck.parameter-lookup-lifecycle` | Standard parameter handle/name lookup across pre-connect, pre-join, inherited interaction-class definitions, invalid-input, and cross-federate identity boundaries |
| `cpp-tck.parameter-lookup-lifecycle-contract` | Pure standard C++ contract for inherited base/derived parameter handles, name round trips, and standard lookup exceptions using an adapter-supplied rich FOM model |
| `cpp-tck.dimension-lookup-lifecycle` | Standard adapter-supplied dimension handle/name/upper-bound and available-dimension lookup across pre-connect, pre-join, invalid-input, resign, and cross-federate identity boundaries |
| `cpp-tck.dimension-lookup-lifecycle-contract` | Pure standard C++ contract for dimensional metadata and class-association lookup using an adapter-supplied dimensional FOM |
| `cpp-tck.dimension-lookup-valid-handles-after-resignation` | After resigning while connected, checks `FederateNotExecutionMember` for dimension name/upper-bound and available object/interaction-class dimensions using handles proven valid in the adapter-supplied FOM (§§10.21–10.25) |
| `cpp-tck.dimension-lookup-valid-handles-after-resignation-contract` | Standard contract twin for the four dimension lookup services after resignation; adapter-supplied dimensional FOM only |
| `cpp-tck.update-rate-lookup-valid-inputs-after-resignation` | After resigning while connected, checks `FederateNotExecutionMember` for valid update-rate designator and object/attribute queries (§§10.11–10.12) |
| `cpp-tck.update-rate-lookup-valid-inputs-after-resignation-contract` | Standard contract twin for both update-rate lookup services after resignation, using adapter-supplied rate FOM and designator |
| `cpp-tck.support-lookup-valid-inputs-after-resignation` | After resigning while connected, checks valid object/interaction class, attribute, and parameter handle/name lookups (§§10.4–10.5, 10.9–10.10, 10.13–10.16) |
| `cpp-tck.support-lookup-valid-inputs-after-resignation-contract` | Standard contract twin for the eight class/member lookup directions using adapter-supplied FOM and names |
| `cpp-tck.support-switch-getter-lifecycle-boundaries` | Calls all 13 standard support-switch getters while joined, then checks `FederateNotExecutionMember` after resignation and `NotConnected` after disconnect; no switch defaults are assumed (§§10.34, 10.36, 10.38, 10.40, 10.42, 10.46, 10.48, 10.50, 10.52–10.56) |
| `cpp-tck.support-switch-getter-lifecycle-boundaries-contract` | Standard contract twin for every boolean support-switch getter lifecycle boundary |
| `cpp-tck.support-switch-setter-lifecycle-boundaries` | Sets all eight writable support switches to both `FALSE` and `TRUE`, verifies each getter after each set, restores the original values, then checks `FederateNotExecutionMember` after resignation and `NotConnected` after disconnect (§§10.34–10.43, 10.46–10.51) |
| `cpp-tck.support-switch-setter-lifecycle-boundaries-contract` | Standard contract twin for all writable support-switch setter lifecycle boundaries |
| `cpp-tck.advisory-switch-value-round-trips` | Toggles the four relevance/scope advisory switches from their observed values and verifies each value and restoration (§§10.34–10.41) |
| `cpp-tck.advisory-switch-value-round-trips-contract` | Standard contract twin for relevance/scope advisory switch Boolean behavior |
| `cpp-tck.automatic-resign-directive-lifecycle-boundaries` | Round-trips valid automatic-resign directive values while joined, then checks `FederateNotExecutionMember` after resignation and `NotConnected` after disconnect (§§10.44–10.45) |
| `cpp-tck.automatic-resign-directive-lifecycle-boundaries-contract` | Standard contract twin for automatic-resign directive getter/setter lifecycle boundaries |
| `cpp-tck.automatic-resign-directive-enum-values` | Round-trips all six standard `ResignAction` values and requires `InvalidResignAction` for the next enum value (§10.45) |
| `cpp-tck.automatic-resign-directive-enum-values-contract` | Standard contract twin for automatic-resign directive value validation |
| `cpp-tck.object-attribute-declarations-valid-inputs-after-resignation` | After resigning while connected, checks valid object/attribute publication and subscription declaration services (§§5.2–5.3, 5.8–5.9) |
| `cpp-tck.object-attribute-declarations-valid-inputs-after-resignation-contract` | Standard contract twin for the six object/attribute declaration services using adapter-supplied FOM handles |
| `cpp-tck.interaction-declarations-valid-inputs-after-resignation` | After resigning while connected, checks valid interaction publication and subscription declaration services (§§5.4–5.5, 5.10–5.11) |
| `cpp-tck.interaction-declarations-valid-inputs-after-resignation-contract` | Standard contract twin for interaction publish/unpublish/subscribe/unsubscribe using adapter-supplied FOM handles |
| `cpp-tck.directed-interaction-declarations-valid-inputs-after-resignation` | After resigning while connected, checks valid class-scoped directed-interaction publication/subscription set and whole-class overloads (§§5.6–5.7, 5.12–5.13); excludes region-qualified forms |
| `cpp-tck.directed-interaction-declarations-valid-inputs-after-resignation-contract` | Standard contract twin for all six non-region directed-interaction declaration overloads using an adapter-FOM object-class/interaction-class association |
| `cpp-tck.interaction-transportation-query-valid-inputs-after-resignation` | Checks the standard interaction transportation report for a valid active peer and FOM interaction class, then `FederateNotExecutionMember` after requester resignation (§§6.32–6.33) |
| `cpp-tck.interaction-transportation-query-valid-inputs-after-resignation-contract` | Standard contract twin for the interaction transportation query and report callback, using the adapter-supplied FOM and active peer |
| `cpp-tck.standard-order-transport-lookups-after-resignation` | After resigning while connected, checks mandatory Receive/TimeStamp and HLAreliable/HLAbestEffort lookups with valid names and handles (§§10.17–10.20) |
| `cpp-tck.standard-order-transport-lookups-after-resignation-contract` | Standard contract twin for mandatory order and transportation lookups after resignation |
| `cpp-tck.fom-invalid-create-atomicity` | Reject invalid single-module FOM creates without reserving the federation name, then recover through a valid lifecycle |
| `cpp-tck.fom-invalid-create-atomicity-contract` | Standard adapter-backed invalid-FOM create atomicity contract |
| `cpp-tck.fom-invalid-composite-join-atomicity` | Reject mixed valid and invalid additional FOM modules atomically, then recover through a valid follow-up join |
| `cpp-tck.fom-invalid-composite-join-atomicity-contract` | Standard adapter-backed mixed additional-FOM join atomicity contract |
| `cpp-tck.fom-invalid-mim-create-atomicity` | Reject invalid MIM modules atomically during federation creation, then recover through a valid FOM/MIM lifecycle |
| `cpp-tck.fom-invalid-mim-create-atomicity-contract` | Standard adapter-backed invalid-MIM create atomicity contract |
| `cpp-tck.fom-invalid-composite-mim-create-atomicity` | Reject mixed valid and invalid FOM modules atomically during FOM/MIM federation creation, then recover through a valid lifecycle |
| `cpp-tck.fom-invalid-composite-mim-create-atomicity-contract` | Standard adapter-backed mixed FOM-module and MIM create atomicity contract |
| `cpp-tck.fom-empty-mim-create-atomicity` | Reject an empty FOM module vector atomically during FOM/MIM federation creation, then recover through a valid lifecycle |
| `cpp-tck.fom-empty-mim-create-atomicity-contract` | Standard adapter-backed empty-FOM-vector MIM create atomicity contract |
| `cpp-tck.connection-loss-cleanup` | Adapter-triggered Connection Lost callback, fault description, survivor service, and cleanup |
| `cpp-tck.connection-loss-cleanup-contract` | Pure standard C++ contract for the adapter-managed Connection Lost callback, lost-member cleanup, survivor service, and standard disconnect boundary |
| `cpp-tck.callback-reentrancy` | Callback-service re-entry is rejected while a standard federation-listing callback is executing |
| `cpp-tck.callback-reentrancy-contract` | Pure standard C++ contract for callback-service re-entry rejection under both callback models |

The shared ordinary-service cases reuse the Java TCK scenario IDs. The
federation-list, federate-lookup, object-name-reservation, object-registration-discovery, Allow Relaxed DDM,
multi-attribute and three-dimensional regional object update, timestamped interaction, timestamped regional attribute,
timestamped object-management, alternate-time,
Next Message Request, Query GALT/LITS, FOM, DDM, synchronization-point,
asynchronous-delivery, save/restore, and connection-loss cases are C++ adapter
extensions. Time-dependent scenarios are skipped when the
adapter does not select a logical-time implementation; connection loss is
skipped when no adapter trigger is supplied.
The promoted `cpp-tck.public-handle-decoding` scenario and its contract twin
exercise all nine official federation-scoped handle decoders, including
timestamped message-retraction handles, lifecycle boundaries, and malformed
encodings. The focused installed-package lane passed 4/4 callback-model cases;
the earlier merged installed-package checkpoint recorded 632 promoted
scenario IDs and 1,264 callback-model cases, including the adapter-managed
connection-loss lane. The current checkpoint is recorded in
`compliance/requirements-lab/cpp-tck-verification-checkpoint-2026-09-18.json`.
The promoted `cpp-tck.custom-transportation-attribute-delivery` scenario and
its pure standard contract twin exercise the ordinary object
publication/subscription, registration/discovery, and Update/Reflect route
with an adapter-declared custom FOM transportation type. The source makes no
explicit DDM or provider calls; the adapter supplies the rich FOM, provider,
endpoint, and callback configuration. Its focused installed-package lane
passed 4/4 callback-model cases; the earlier merged installed-package
checkpoint recorded all 632 promoted scenario IDs (1,264 callback-model cases
when both models were selected).
The promoted `cpp-tck.custom-transportation-timestamped-attribute-delivery`
scenario and its pure standard contract twin exercise timestamped ordinary
object publication/subscription, registration/discovery, Update/Reflect
delivery before and after a constrained time advance, logical-time and order
metadata, retraction callbacks, and adapter-declared transportation identity.
The source makes no explicit DDM or provider calls; the adapter supplies the
rich FOM, logical-time implementation, provider, endpoint, and callback
configuration. Its focused installed-package lane passed 4/4 callback-model
cases; the earlier merged installed-package checkpoint recorded all 632
promoted scenario IDs (1,264 callback-model cases when both models were
selected).
The promoted `cpp-tck.custom-transportation-timestamped-attribute-alternate-advances`
scenario and its pure standard contract twin reuse the verified alternate-time
oracle for Flush Queue, Time Advance Request Available, and Next Message Request
Available, then assert that the adapter-declared custom transportation identity
survives each timestamped ordinary attribute reflection. The source makes no
explicit DDM or provider calls; the adapter supplies the rich FOM, logical-time
implementation, provider, endpoint, and callback configuration. Its focused
installed-package lane passed 4/4 callback-model cases; the earlier verified
installed-package checkpoint recorded all 632 promoted scenario IDs (1,264
callback-model cases when both models were selected). A fresh focused run of
this slice and its contract twin passed 4/4 executions against the October 14
installed package; evidence is
`out/mgw/cpp-tck-integrated-20261015/custom-transport-interaction-advances-20261015.json`
with matching JUnit output.
The promoted `cpp-tck.custom-transportation-timestamped-interaction-alternate-advances`
scenario and its pure standard contract twin reuse the verified alternate-time
oracle for Flush Queue, Time Advance Request Available, and Next Message Request
Available, then assert that the adapter-declared custom transportation identity
survives each timestamped ordinary interaction delivery. The source makes no
explicit DDM or provider calls; the adapter supplies the rich FOM, logical-time
implementation, provider, endpoint, and callback configuration. Its focused
installed-package lane passed 4/4 callback-model cases; the earlier verified
installed-package checkpoint recorded all 632 promoted scenario IDs (1,264
callback-model cases when both models were selected).
The promoted `cpp-tck.custom-transportation-timestamped-directed-interaction-alternate-advances`
scenario and its pure standard contract twin reuse the verified directed
timestamped-delivery oracle for Flush Queue, Time Advance Request Available, and
Next Message Request Available, then assert target identity, parameter/tag/time/
order metadata, custom transportation identity, and retraction behavior. The
source uses no DDM or provider-specific calls; the adapter supplies the rich FOM,
logical-time implementation, provider, endpoint, and callback configuration. Its
focused installed-package lane passed 4/4 callback-model cases; the earlier
verified installed-package checkpoint recorded all 632 promoted scenario IDs
(1,264 callback-model cases when both models were selected).
The promoted `cpp-tck.custom-transportation-timestamped-regional-interaction-delivery`
scenario and its pure standard contract twin reuse the complete timestamped
regional-interaction oracle, then verify the adapter-declared custom
transportation on the same timestamped `sendInteractionWithRegions` path. The
adapter supplies the rich FOM, logical-time implementation, DDM dimensions,
endpoint, and callback configuration; the source uses only the official C++
API and standard library. The focused installed-package lane passed all 4/4
callback-model cases, and the merged verified installed-package gate passed
all 632 promoted scenario IDs (1,264 callback-model cases when both models
were selected). At the 2026-09-18 checkpoint, the catalog contained 651
promoted IDs and 651 inventory entries; that dated all-catalog
installed-package matrix passed all 1,302 callback-model cases with the
adapter-managed current-process connection-loss fixture and zero failures.
The historical evidence is recorded in
`compliance/requirements-lab/cpp-tck-verification-checkpoint-2026-09-18.json`.
The transport-change duplicate-request assertion is strict in evoked mode;
immediate mode verifies the already-committed confirmation and delivery state,
because an immediate callback may close the pending window before a second
request is made.
The standard API has no fault-injection service, so the adapter starts a
provider-managed loss fixture and passes `--connection-loss-server-managed`.
The portable executable only observes the standard `connectionLost` callback;
the Python adapter owns fixture startup, endpoint discovery, and cleanup.
The current-process adapter includes the platform-neutral
`adapters/current-process/run_connection_loss.py` harness; it starts the
adapter fixture with argument lists, runs both callback models independently
for the base scenario and its pure standard contract twin, and records combined evidence in
`.build/cpp-tck-all/connection-loss-current-process.json`. That adapter lane
passed 4/4 cases and is now the promoted adapter-required connection-loss
pair. Other adapters must provide the same fixture contract to run either ID.

The promoted `cpp-tck.callback-reentrancy` scenario and its pure standard
contract twin use only the official C++ API and standard library. They pass
under both evoked and immediate callback models against the installed package;
the adapter supplies only the provider package, endpoint, and callback
configuration.

The automatic connection-loss ownership-cleanup scenarios are adapter-required
and are covered by the same process-loss fixture contract; the portable TCK
still observes only standard callbacks and services.

Fresh installed-package evidence from 2026-09-26 expands that adapter lane:
the cleanup, automatic unconditional-divestiture, and pending-acquisition-
cancellation base/contract pairs passed 12/12 cases across both callback
models. The `automatic-resign-directive-delete-objects` pair failed 4/4 cases:
post-resign object-name lookup returned `RTIinternalError` instead of the
standard `ObjectInstanceNotKnown`. Its JSON/JUnit evidence is retained per
scenario in `.build/`.

The same date's fresh in-process `verified` sweep covered all 772 promoted
scenario IDs under both callback models (1,544 CTest cases). Eight cases
failed in two service-report families: timestamped delete-failure reporting
could not reserve its report interaction, and the reporting interlock returned
`RTIinternalError` instead of `FederateServiceInvocationsAreBeingReportedViaMOM`.
These failures are provider-conformance evidence from the standard API tests;
adapter-managed connection-loss scenarios are covered separately above.

The promoted `cpp-tck.federation-mom-content-reports` scenario and its pure
standard contract twin request and decode the standard federation MOM
`HLAreportFOMmoduleData` and `HLAreportMIMdata` reports. They check typed
indicator/data parameters, reliable transport, empty tags, producer and region
metadata, callback-boundary subscription revalidation, and the standard
malformed-request exception. The focused installed-package lane passed 4/4
callback-model cases; the source uses only the official IEEE C++ API and the
standard library, with provider, FOM, endpoint, and callback configuration
supplied by the adapter.

The ownership case uses the ordinary `DivestAcquire` attribute in the portable
FOM and runs the same transfer, denial, cancellation, ownership-query, and
user-tag assertions under both standard callback models. HLA ownership is
attribute-level; the object-management case separately covers object-instance
identity, deletion, and removal.

The promoted partial-attribute ownership case uses the adapter-supplied
two-attribute FOM with ordinary publication and subscription. It requests both
attributes, cancels exactly one request, and verifies that `Divestiture If
Wanted` transfers only the remaining attribute, preserving callback tags and
ownership state under both callback models.

The promoted `cpp-tck.ownership-acquisition-publication-fence` scenario and
its pure standard contract twin use the adapter-supplied two-attribute FOM to
verify that subscription does not replace publication, unpublished and
undefined acquisition failures, partial `If Available` and regular acquisition,
pending-acquisition overlap, release denial, exact callback attribute subsets
and tags, ownership splits, and the `OwnershipAcquisitionPending` unpublish
boundary. The focused installed-package lane passed 4/4 callback-model cases;
the complete verified matrix passed 828/830 cases, with only the two
adapter-required connection-loss cases skipped and zero failures. The portable
source uses only the official IEEE C++ API and standard library; provider, FOM,
endpoint, and callback configuration remain adapter inputs.

The promoted `cpp-tck.ownership-acquisition-if-available` scenario and its
pure standard contract twin isolate the standard If Available unavailable and
post-divestiture acquisition callbacks. They verify exact object, attribute,
and tag metadata, ownership-state transitions, repeat-acquisition rejection,
and lifecycle cleanup under both callback models while taking provider, FOM,
endpoint, and callback configuration from the adapter.

The promoted `cpp-tck.attribute-ownership-acquisition-cancellation` scenario
and its pure standard contract twin cover the ordinary cancellation boundary:
pre-request and already-owned cancellation failures, a pending acquisition,
`cancelAttributeOwnershipAcquisition`, exact confirmation metadata, suppressed
acquisition delivery, unchanged ownership, and rejection of a repeated
cancellation under both callback models. The portable source uses only the
official IEEE C++ API and standard library; provider, model FOM, endpoint, and
callback configuration remain adapter inputs.

The promoted `cpp-tck.ownership-query-partition-cleanup` scenario and its
contract twin isolate mixed owned/unowned `queryAttributeOwnership` results,
invalid object and attribute-handle failures, and suppression of stale pending
query results after object removal. The focused installed-package lane passed
4/4 callback-model cases, and the complete verified matrix passed 828/830
cases with two expected adapter-managed connection-loss skips and zero
failures. The portable source uses only the official IEEE C++ API and standard
library; provider, multi-attribute FOM, endpoint, and callback configuration
remain adapter inputs.
The promoted `cpp-tck.ownership-query-save-restore-results` pair carries that
query surface across federation save/restore. After saving a federate-owned
attribute beside an unowned one, it transfers ownership in the live execution,
restores, and verifies the exact federate-owned and unowned callback subsets.
It also queries the restored joined-federate MOM object to assert the distinct
RTI-owned callback. The installed-package run passed 4/4 CTest cases and 4/4
direct callback-model results; artifacts are
`.build/cpp-tck-ownership-query-restore-all-results-20260926.json` and
`.build/cpp-tck-ownership-query-restore-all-results-20260926.xml`. Its source uses only the
official IEEE C++ API and standard library, with provider, multi-attribute FOM,
MIM, endpoint, and callback configuration supplied by the adapter.

The promoted `cpp-tck.default-region-interaction-routing` scenario and its
pure standard contract twin cover ordinary interaction routing across explicit
regional subscriptions and the implicit default region. They verify overlap
delivery, disjoint suppression, restoration after regional unsubscription,
ordinary default-region delivery, and conveyed empty source-region metadata.
The focused installed-package lane passed 4/4 callback-model cases; the current
verified matrix passed 832/834 cases with only the two expected adapter-managed
connection-loss cases skipped and zero failures. The portable source uses only
the official IEEE C++ API and standard library; provider, dimensional FOM,
endpoint, and callback configuration remain adapter inputs.

The newly promoted `cpp-tck.default-region-registration-names` scenario and its
pure standard contract twin exercise the public default-source registration
forms: a regional overload with an empty region set, an empty pair collection,
and ordinary registration. They verify distinct valid handles, generated-name
lookup round trips, discovery through an overlapping regional subscription, and
ordinary Update/Reflect with supplied-empty source-region metadata. Their
focused installed-package lane passed 4/4 callback-model cases. The portable
source uses only the official IEEE C++ API and standard library; provider,
dimensional FOM, endpoint, and callback configuration remain adapter inputs.

The promoted ownership-transfer/update-region case uses the same adapter-supplied
DDM FOM with three federates. It verifies that a source-region association does
not follow an attribute to a new owner: the former owner is rejected, the new
owner first sends through the default source, and a later update carries a
region only after an explicit replacement association. It also checks the
standard ownership and region-designator callbacks under both callback models.

The promoted timestamped regional attribute case uses the adapter-supplied DDM
FOM and logical-time implementation with four federates. It verifies overlap
and disjoint filtering, timestamp/order and source-region metadata, retraction
before a constrained grant, time-constrained re-enable, and callback-before-grant
ordering. It remains a pure standard-API test; the adapter supplies the FOM,
dimensions, endpoint, and logical-time implementation.

The promoted timestamped regional alternate-advance case runs the same
explicit-source DDM update through Flush Queue Request, Time Advance Request
Available, and Next Message Request Available. It checks reflection-before-grant
ordering, grant and logical-time query consistency, backward-time failures, and
the delivered message-retraction boundary under both callback models.

The promoted `cpp-tck.timestamped-regional-interaction-alternate-advances-contract`
runner exposes that same alternate-advance path as an independently selectable
pure standard C++ contract. It retains the source-region metadata,
callback-before-grant, grant/query-bound, backward-time, retraction, and cleanup
assertions while taking provider, dimensional FOM, endpoint, callback, and
logical-time configuration from the adapter.

The promoted `cpp-tck.timestamped-regional-interaction-no-overlap-contract`
runner exposes the non-overlap and retraction boundary as an independently
selectable pure standard C++ contract. It retains the valid-handle,
pre-delivery-retraction, terminal-handle, no-callback, and lifecycle-cleanup
assertions while taking provider, dimensional FOM, endpoint, callback, and
logical-time configuration from the adapter.

The promoted `cpp-tck.timestamped-regional-interaction-subscription-replacement-contract`
runner exposes the callback-time subscription replacement boundary as an
independently selectable pure standard C++ contract. It retains the suppressed
queued passel, replacement-source delivery, conveyed-region metadata,
callback-before-grant, and lifecycle-cleanup assertions while taking provider,
dimensional FOM, endpoint, callback, and logical-time configuration from the
adapter.

The promoted source-association replacement case keeps a queued timestamped
update from being retargeted when its source region is unassociated and a
replacement is installed. A later update carries only the replacement region,
which makes the enqueue-time versus later-association boundary observable
through the standard callback metadata.

The promoted regional regulation re-enable case queues an overlap-qualified
timestamped update, moves the live source region out of scope, then disables and
re-enables Time Regulation at a changed lookahead. It verifies Query Lookahead,
preservation of the original source-region snapshot, reflection-before-grant
ordering, and the standard terminal retraction boundary.

The promoted regional source-resignation case queues an overlap-qualified
timestamped update, resigns its producer, and releases the recipient with an
independent time regulator. It verifies that the queued reflection retains its
object, producer, source-region, payload, timestamp/order, and retraction
metadata, while post-resignation retraction is rejected at the standard
membership boundary.

The promoted default-region interaction case sends a timestamped interaction
without a source region to a subscriber using an explicit region. It verifies
constrained delivery, supplied-empty source-region metadata, parameters, tag,
producer, timestamp/order, transport, and the terminal message-retraction
boundary.

The promoted default-region interaction alternate-advance case sends the same
default-region interaction to three constrained recipients using Flush Queue
Request, Time Advance Request Available, and Next Message Request Available. It
verifies callback-before-grant ordering, grant and logical-time query bounds,
backward-time failures, supplied-empty source-region metadata, and terminal
retraction.

The promoted default-region interaction mixed-fanout case sends one ordinary
timestamped interaction to an immediate and a time-constrained regional
recipient. It verifies supplied-empty source metadata and full interaction
metadata for the delivered copy, Request Retraction only for that recipient,
and suppression of the pending copy before its grant.

The promoted default-region interaction source-resignation case fans one
queued default-region interaction out to two constrained regional recipients,
then resigns the producer. An independent regulator releases each recipient,
and each callback preserves supplied-empty source metadata, producer, payload,
timestamp/order, and retraction identity; the resigned producer is rejected by
the standard membership boundary on Retract.

The promoted default-region interaction re-enable case queues a default-region
interaction, disables and re-enables Time Constrained, and verifies one
callback before the matching grant with supplied-empty source metadata, full
interaction metadata, and terminal retraction.

The promoted default-region interaction regulation re-enable case queues a
default-region interaction, disables and re-enables Time Regulation with
changed lookahead, verifies Query Lookahead, and proves callback-before-grant
delivery and terminal retraction.

The promoted default-region attribute alternate-advance case uses ordinary object
registration with regional subscribers. It verifies that the provider’s
default source reaches Flush Queue Request, Time Advance Request Available,
and Next Message Request Available recipients, while callbacks preserve an
explicitly supplied-empty source-region set.

The promoted default-region re-enable case queues a timestamped update before
disabling and re-enabling Time Constrained. It verifies that the update remains
eligible for regional delivery after re-enable, arrives before the subsequent
grant with supplied-empty source-region metadata, and crosses the standard
post-delivery retraction boundary.

The promoted default-region regulation re-enable case queues a timestamped
update under the initial lookahead, disables and re-enables Time Regulation at
a changed lookahead, and verifies the new value through Query Lookahead. The
queued update remains eligible for regional delivery before the recipient’s
grant, with supplied-empty source-region metadata and the standard terminal
retraction boundary.

The promoted default-region attribute mixed-fanout case sends one ordinary
timestamped update to an immediate and a time-constrained regional recipient.
It verifies supplied-empty source metadata and full reflection metadata for
the delivered copy, Request Retraction only for that recipient, and suppression
of the pending copy before its grant.

The promoted timestamped interaction regulation re-enable case applies the
same changed-lookahead boundary to `Send Interaction`/`Receive Interaction`.
It verifies the queued interaction, Query Lookahead, reflection-before-grant
ordering, parameter/tag/producer/order metadata, and terminal retraction using
only adapter-selected interaction and parameter names.

The promoted Query LITS source-resignation case queues a timestamped
interaction, verifies the active source regulator contributes both GALT and
LITS, then resigns that source and verifies that GALT becomes undefined while
LITS remains the queued message timestamp. The scenario uses only the standard
time-query, interaction, and federation-membership services.

The promoted timestamped interaction source-resignation fan-out case sends one
queued ordinary timestamped interaction to two constrained recipients, admits
one through TAR and the other through NMR, and then resigns the producer. An
independent regulator releases each recipient frontier; both callbacks preserve
the original payload, producer, timestamp/order, transport, and valid
retraction metadata, while the resigned producer is rejected at the standard
membership boundary.

The promoted single-recipient timestamped interaction source-resignation case
isolates the same lifecycle with one constrained TAR recipient. It confirms
that producer resignation does not discard the accepted passel: the callback
still carries the original parameter, tag, producer, timestamp/order, transport,
and retraction metadata before the matching grant.

The promoted timestamped interaction no-fanout case sends without any eligible
subscriber. It verifies that the accepted send still returns a valid standard
retraction handle, that immediate and repeated retraction have the required
terminal boundary, and that advancing beyond an unretracted no-fanout message
does not create receive or Request Retraction callback fan-out.

The promoted `cpp-tck.timestamped-local-delete-object` case covers the
recipient-local deletion boundary. A constrained recipient locally deletes an
object while its timestamped removal is queued; that recipient receives only
its time-advance grant, while an independent constrained recipient receives the
original removal before its grant with the standard object, tag, producer, time,
order, and retraction metadata.

The promoted `cpp-tck.timestamped-local-delete-attribute` case applies the same
recipient-local boundary to queued timestamped attribute reflection. The local
recipient suppresses its pending reflection, then re-subscribes and receives a
later update alongside the independent recipient, preserving standard object,
attribute, tag, producer, time, order, transport, and retraction metadata.

The promoted `cpp-tck.timestamped-local-delete-object-contract` and
`cpp-tck.timestamped-local-delete-attribute-contract` runners expose those same
recipient-local deletion boundaries as independently selectable pure standard
C++ contracts. They retain the local suppression, surviving delivery, exact
metadata, callback ordering, logical-time, and cleanup assertions while taking
provider, FOM, endpoint, callback, and logical-time configuration from the
adapter.

The promoted `cpp-tck.named-registration` case isolates the standard named
object-instance path. It verifies single and multiple reservation/release,
reservation contention, named registration and discovery identity, failed
registration reuse, and callback-model parity using only adapter-owned FOM
handles and the official object-management API.

The promoted `cpp-tck.named-registration-contract` runner exposes that same
named object-registration path as an independently selectable pure standard C++
contract. It retains reservation/release and reuse, multiple-name lifecycle,
named registration and discovery identity, contention, and invalid-name
assertions while taking the provider package, FOM, endpoint, and callback
configuration from the adapter.

The promoted `cpp-tck.named-registration-multi-recipient` scenario reserves two
explicit object names, registers both named objects, and verifies that two active
subscribers each discover both objects with stable name, instance, and class
identity; the owner receives no discovery loopback. The corresponding
`cpp-tck.named-registration-multi-recipient-contract` runner exposes the same
fan-out behavior as an independently selectable pure standard C++ contract
using only adapter-supplied provider, FOM, endpoint, and callback configuration.

The promoted `cpp-tck.object-registration-discovery-multi-recipient` scenario
registers two ordinary objects and verifies that two active subscribers each
discover both objects with stable object name, instance, and class identity;
the owner receives no discovery loopback. The corresponding
`cpp-tck.object-registration-discovery-multi-recipient-contract` runner exposes
the same two-recipient behavior as an independently selectable pure standard
C++ contract using only adapter-supplied provider, FOM, endpoint, and callback
configuration.

The promoted `cpp-tck.object-attribute-subscription-lifecycle-contract` runner
exposes the ordinary object-attribute declaration lifecycle as an independently
selectable pure standard C++ contract. It retains passive and active
subscriptions, activation-time discovery, ordinary reflection, downgrade and
reactivation, unsubscription, and stable object identity lookups while taking
the provider package, FOM, endpoint, and callback configuration from the
adapter.

The promoted `cpp-tck.local-delete-object-instance` case isolates the ordinary
recipient-local deletion path. It verifies the pre-connect and pre-join
boundaries, ownership and pending-acquisition protections, successful local
deletion from a fresh requester, rediscovery without federation-wide removal,
and continued ordinary attribute reflection using only the adapter-owned FOM.

The promoted `cpp-tck.local-delete-object-instance-contract` runner exposes the
same local deletion path as an independently selectable pure standard C++
contract. It retains the pre-connect and pre-join boundaries, ownership and
pending-acquisition protections, fresh-requester deletion, rediscovery and
stable identity lookups, and continued ordinary reflection while taking the
provider package, FOM, endpoint, and callback configuration from the adapter.

The promoted timestamped object-deletion no-fanout case covers the corresponding
object-management boundary. An exact-lookahead deletion is terminal and cannot
be retracted; a later deletion with no eligible recipient can be retracted,
restoring object-name lookup and local attribute ownership without a Request
Retraction callback.

The promoted receive-order attribute-update callback-cancellation case keeps
the callback lifecycle portable. In evoked mode, a queued reflection is
suppressed when the recipient unsubscribes before callback servicing; in
immediate mode, the reflection is observed before the same unsubscribe. It
uses only the adapter-selected ordinary FOM and the official
`RTIambassador`/`FederateAmbassador` surface.

The promoted receive-order interaction callback-cancellation case applies the same
portable lifecycle to `SendInteraction`/`receiveInteraction`: evoked delivery
is suppressed by unsubscribe before callback servicing, while immediate
delivery is observed before unsubscribe. Parameter, tag, producer, and
transport metadata are checked through the standard callback.

The promoted order-control contract isolates prospective default and per-instance
attribute ordering plus interaction order control, timestamped delivery, and
logical-time callback boundaries through the official C++ API.

The promoted `cpp-tck.order-type-change` scenario and its pure contract twin
make that order-control surface independently selectable from the portable
source. They verify prospective default attributes, a per-object timestamp
override, receive-order interaction delivery, timestamp/order metadata, and
retraction identity while taking provider, FOM, endpoint, callback, and
logical-time configuration from the adapter.

The promoted interaction-subscription lifecycle case verifies the adjacent
ordinary declaration transitions. A passive subscription suppresses an
interaction, activation enables delivery without replaying that passive
message, a downgrade back to passive suppresses later delivery, and
unsubscribe removes the declaration. It uses only adapter-selected FOM
names and the standard `RTIambassador`/`FederateAmbassador` surface.

The promoted `cpp-tck.interaction-subscription-lifecycle-contract` runner
exposes that declaration boundary as an independently selectable pure standard
C++ contract. It uses only official API headers and the standard library while
taking provider, FOM, endpoint, and callback configuration from the adapter.

The promoted `cpp-tck.passive-regional-interaction-transition` scenario and its
contract twin extend the same declaration lifecycle to region-qualified
interactions. They verify active delivery, downgrade to a retained passive
regional pair while another active route remains, suppression after the last
active route is removed, empty-region no-op behavior, and reactivation of the
same pair. The focused installed-package lane passed 4/4 callback-model cases;
the source uses only official IEEE C++ headers and the standard library, with
the provider, dimensional FOM, endpoint, and callback configuration supplied by
the adapter.

The promoted timestamped directed-interaction source-resignation case applies
the same lifecycle to a target-qualified interaction. A surviving owner keeps
the target discoverable while the directed producer resigns; an independent
time regulator releases the constrained recipient, which verifies target,
parameter, tag, producer, timestamp/order, transport, and retraction metadata
before its grant.

The promoted timestamped directed-interaction TAR/NMR case sends one
target-qualified timestamped interaction at logical time 7 to two constrained
recipients. One requests TAR(7) and the other NMR(10); each callback arrives
before its own grant, and the NMR grant returns at the message time. Both
callbacks preserve target, parameter, tag, producer, timestamp/order, transport,
and retraction metadata, while logical-time queries and the standard terminal
retraction boundary are checked.

The update-rate query case is promoted after passing both callback models in
the installed-package adapter. It isolates named and default subscription
state, unsubscribe reset, per-federate isolation, and
`getUpdateRateValueForAttribute` invalid-handle boundaries.

The federation-teardown-isolation case is the next standard-only expansion of
that slice. It creates two similarly named executions, establishes an active
named update-rate history in each, destroys only the first execution, and
confirms that the surviving execution still suppresses an in-interval update.
It uses only the official API and the adapter-supplied rich FOM; it is
promoted after three repeat focused runs passed all 6/6 callback-model cases
in the installed-package lane.

The ordinary mixed-update-rate subscription case is promoted after passing both
callback models with the adapter-supplied rich FOM. It verifies that the first
ordinary update delivers both a default-rate reliable attribute and an active
named-rate best-effort attribute, while the next update retains only the
reliable attribute. The assertion accepts standard callback splitting by
transport while preserving object, tag, producer, value, and transport identity;
the focused portable artifact passed 2/2 cases and the matching native oracle
passed 37 assertions.

The Attribute Relevance Advisory rate-reissue case is promoted after passing
both callback models with the adapter-supplied rich FOM and distinct higher and
lower update-rate designators. It verifies that a lower-rate peer is silent,
that lowering and restoring the active maximum reissues Turn Updates On with
the selected designator, that removing the higher-rate peer refreshes the
surviving rate, and that the final unsubscribe delivers Turn Updates Off. The
source uses only the official C++ API and standard library; the focused portable
lane passed 4/4 callback-model cases, and the matching native oracle passed.

The timestamped attribute update-rate reduction case is promoted after passing
both callback models with an adapter-supplied rich FOM. It keeps reliable
attribute updates deliverable while an active named best-effort subscription
suppresses excess passels, and verifies the standard terminal behavior of a
suppressed message-retraction handle. The source uses only the public
`RTIambassador`/`FederateAmbassador` surface; the FOM names and provider
configuration remain adapter inputs.

The explicit-MIM creation case is promoted after passing both callback models
with the official adapter-supplied 2025 MIM. It verifies MIM object and
attribute declaration composition, cross-member handle identity, and
preservation of the caller FOM declarations through the normal federation
lifecycle.

The handle wire-format case is promoted after passing both callback models in
the installed-package adapter. It covers the remaining public dimension,
region, and message-retraction handle encoders and decoders using only the
adapter-supplied DDM and logical-time inputs.

The rich FOM case is intentionally a public-API boundary test. It loads an
adapter-supplied model and verifies root/derived object and interaction
hierarchies, inherited handles, dimensions, update-rate and transportation
  metadata, advisory switches, standard basic and constructed data-element
  encodings (including UTF-16BE element counts, alignment, signed counts,
  caller-owned opaque-storage write-through, copied/borrowed storage, type-shape,
  and custom-boundary checks), and ordinary
attribute/parameter delivery. The module-composition case verifies both
create-time composition and a join that contributes an additional module.
Neither case depends on a provider's private parser, registry, schema, or
configuration API. The model's logical-time declaration must match the
adapter-selected `--time-implementation` value.

The DDM cases use a separate adapter-supplied FOM and dimension-name list.
The FOM must expose at least two dimensions, a two-dimensional object class
with an ordinary byte attribute, and an ordinary interaction with a byte
parameter. The default fixture is `fom/ddm-tck.xml`; another provider can
replace it and pass equivalent names with `--ddm-fom` and repeated
`--ddm-dimension` options. The reusable source discovers handles and checks
metadata through the standard API; it contains no provider registry or FOM
parser dependency. The three-dimensional overlap case uses
`fom/ddm-three-dimensional-tck.xml` by default and accepts a separate
`--three-dimensional-fom`, repeated `--three-dimensional-dimension`,
`--three-dimensional-object-class`, and `--three-dimensional-attribute` set.

## Interaction survey and portability boundary

The portable interaction and object-management surface is covered in several
layers. Ordinary interactions exercise parameters, tags, producer identity,
transport identity, active/passive delivery, and the standard negative
boundaries. Timestamped ordinary interactions add logical-time factory use,
constrained grant delivery, timestamp/order metadata, and retraction callbacks.
Timestamped ordinary attribute updates add the corresponding timed
Update/Reflect path; timestamped regional attribute updates add overlap/disjoint
filtering, conveyed source-region metadata, retraction, and constrained
re-enable/grant ordering; timestamped object deletion adds timed
Delete/Remove delivery and object identity reconstitution. Directed
interactions add object-target routing, by-ownership versus universal
subscription, selective and whole-class withdrawal, and the required
`receiveDirectedInteraction` callback. Timestamped directed interactions add
the same grant and retraction lifecycle to target-qualified delivery. The
transport/order, relevance, and alternate-advance scenarios cover the
surrounding controls that change how those interactions and object updates
become observable.

The surrounding federation-control slice now also covers global and
explicit-set synchronization points, invalid explicit-member rejection,
registration and announcement callbacks, achievement and completion failure sets,
 callback enable/disable gating for interaction and ordinary attribute
 reflection, asynchronous-delivery gating with both callback-servicing
 operations, and the
untimed save/restore lifecycle with
status responses, abort/failure paths, and post-restore federate-handle
rebinding, and timed save/restore initiation with its restored queued-delivery
boundary. These checks stay on the official public API;
 they do not require a provider-managed registry, private headers, or a
 process-control fixture.

The promoted `cpp-tck.callback-controls-attribute-update` scenario and its
contract twin extend callback gating to ordinary attribute reflection. They
verify baseline delivery, suppression while callbacks are disabled, release
after re-enable, callback-model servicing, payload/tag/producer identity, and
standard federation cleanup. Their focused installed-package CTest lane passed
4/4 callback-model cases using only the official C++ API and standard library.

The promoted `cpp-tck.callback-controls-object-removal` scenario and its
contract twin extend callback gating to ordinary object removal. They verify
baseline discovery/removal, suppression while callbacks are disabled, release
after re-enable, object/tag/producer identity, callback-model servicing, and
standard federation cleanup. Their focused installed-package CTest lane passed
4/4 callback-model cases using only the official C++ API and standard library.

The promoted `cpp-tck.callback-controls-object-discovery` scenario and its
contract twin extend callback gating to ordinary object discovery. They verify
registration while callbacks are disabled, suppression before re-enable, release
after re-enable, object/class/name/producer identity, callback-model servicing,
and standard federation cleanup. Their focused installed-package CTest lane
passed 4/4 callback-model cases using only the official C++ API and standard
library.

The promoted `cpp-tck.callback-controls-object-name-reservation` scenario and
its contract twin extend callback gating to ordinary object-name reservation.
They verify reservation-callback suppression, release after re-enable,
callback-model servicing, name cleanup, and standard federation lifecycle. Their
focused installed-package CTest lane passed 4/4 callback-model cases using only
the official C++ API and standard library.

The promoted `cpp-tck.callback-controls-object-name-reservation-failure`
scenario and its contract twin extend callback gating to contended ordinary
object-name reservation. They verify the baseline reservation, failure-callback
suppression while callbacks are disabled, release after re-enable, callback-model
servicing, name cleanup, and standard federation lifecycle. Their focused
installed-package CTest lane passed 4/4 callback-model cases using only the
official C++ API and standard library.

The promoted `cpp-tck.callback-controls-multiple-object-name-reservation`
scenario and its contract twin extend callback gating to successful and mixed
multiple object-name reservations. They verify success and failure callback
sets, suppression while callbacks are disabled, release after re-enable,
callback-model servicing, name cleanup, and standard federation lifecycle. Their
focused installed-package CTest lane passed 4/4 callback-model cases using only
the official C++ API and standard library.

The promoted `cpp-tck.callback-controls-declaration-advisories` scenario and
its contract twin extend callback gating to standard declaration-relevance
advisories. They verify suppression and release for start/stop registration and
interaction turn-on/turn-off callbacks, callback-model servicing, handle
identity, declaration cleanup, and standard federation lifecycle. Their focused
installed-package CTest lane passed 4/4 callback-model cases using only the
official C++ API and standard library.

The promoted `cpp-tck.callback-controls-attribute-relevance-advisories` scenario
and its contract twin extend callback gating to standard per-object
attribute-relevance advisories. They verify unnamed and named turn-up/turn-down
suppression and release, callback-model servicing, object/attribute/update-rate
identity, declaration cleanup, and standard federation lifecycle. Their focused
installed-package CTest lane passed 4/4 callback-model cases using only the
official C++ API and standard library.

The promoted `cpp-tck.callback-controls-attribute-value-request` scenario and
its contract twin extend callback gating to ordinary attribute-value requests.
They verify discovery, provider-callback suppression, release after re-enable,
callback-model servicing, object/attribute/tag identity, and standard cleanup.
Their focused installed-package CTest lane passed 4/4 callback-model cases using
only the official C++ API and standard library.

The promoted `cpp-tck.callback-controls-auto-provide` scenario and its contract
twin extend callback gating to the standard Auto Provide callback. They verify
provider-callback suppression, release after re-enable, callback-model servicing,
object/attribute identity, the empty standard tag, the Auto Provide switch, and
standard federation cleanup. Their focused installed-package CTest lane passed
4/4 callback-model cases using only the official C++ API and standard library.

The promoted `cpp-tck.callback-controls-ownership-assumption` scenario and its
contract twin extend callback gating to the standard ownership-assumption and
acquisition handoff. They verify unconditional divestiture, ownership-assumption
suppression, release after re-enable, callback-model servicing, acquisition tag
and ownership state, and standard federation cleanup. Their focused
installed-package CTest lane passed 4/4 callback-model cases using only the
official C++ API and standard library.

The promoted `cpp-tck.callback-controls-ownership-unavailable` scenario and its
contract twin extend callback gating to the standard If Available denial path.
They verify ownership-unavailable suppression, release after re-enable,
callback-model servicing, object/attribute/tag identity, unchanged ownership,
and standard federation cleanup. Their focused installed-package CTest lane
passed 4/4 callback-model cases using only the official C++ API and standard
library.

The promoted `cpp-tck.callback-controls-ownership-release-request` scenario and
its contract twin extend callback gating to the standard ownership-release
request and acquisition handoff. They verify regular acquisition,
ownership-release request suppression, release after re-enable, callback-model
servicing, acquisition/divestiture tags, ownership transfer, and standard
federation cleanup. Their focused installed-package CTest lane passed 4/4
callback-model cases using only the official C++ API and standard library.

The promoted `cpp-tck.callback-controls-ownership-acquisition-cancellation`
scenario and its contract twin extend callback gating to the standard
ownership-acquisition cancellation confirmation. They verify a pending regular
acquisition, cancellation callback suppression, release after re-enable,
callback-model servicing, request metadata, unchanged ownership, and standard
federation cleanup. Their focused installed-package CTest lane passed 4/4
callback-model cases using only the official C++ API and standard library.

The promoted `cpp-tck.callback-controls-ownership-release-denied` scenario and
its contract twin extend callback gating to the standard ownership-unavailable
denial callback. They verify a pending regular acquisition, release-request
metadata, denial callback suppression, release after re-enable, callback-model
servicing, denial metadata, unchanged ownership, and standard federation
cleanup. Their focused installed-package CTest lane passed 4/4 callback-model
cases using only the official C++ API and standard library.

The promoted `cpp-tck.callback-controls-ownership-acquisition-notification`
scenario and its contract twin extend callback gating to the standard
ownership-acquisition notification after a successful Divestiture If Wanted
handoff. They verify a pending regular acquisition, divestiture metadata,
acquisition-notification suppression, release after re-enable, callback-model
servicing, ownership transfer, and standard federation cleanup. Their focused
installed-package CTest lane passed 4/4 callback-model cases using only the
official C++ API and standard library.

The promoted `cpp-tck.callback-controls-ownership-divestiture-confirmation`
scenario and its contract twin extend callback gating to the standard negotiated
divestiture confirmation. They verify a pending regular acquisition, negotiated
divestiture callback suppression, release after re-enable, callback-model
servicing, acquisition-request metadata, unchanged ownership, restoration of
the ordinary release request after cancellation, and standard federation
cleanup. Their focused installed-package CTest lane passed 4/4 callback-model
  cases using only the official C++ API and standard library.

The newly promoted callback-control ownership-query slice adds
`cpp-tck.callback-controls-ownership-query` and its pure contract twin. It
verifies suppression and release of the mixed ordinary ownership-query
callbacks, then repeats the callback-control boundary for the standard
RTI-owned joined-federate MOM query callback. It checks exact attribute
partitions, owning-federate and object metadata, callback-model servicing,
adapter-supplied MIM setup, and federation cleanup. Its focused installed-
package lane passed 4/4 callback-model cases across three repeats using only
the official C++ API and standard library.

The newly promoted callback-control synchronization slice adds
`cpp-tck.callback-controls-synchronization` and its pure contract twin. It
verifies suppression and release of synchronization-point announcements and
Federation Synchronized completion, exact label/tag and failure-set metadata,
callback-model servicing, and federation cleanup. Its focused installed-
package lane passed 4/4 callback-model cases across three repeats using only
the official C++ API and standard library.

The newly promoted callback-control time-advance slice adds
`cpp-tck.callback-controls-time-advance` and its pure contract twin. It verifies
time-regulation and time-constrained enablement, suppression and release of
time-advance grants, callback-model servicing, exact grant times, and time-
management/federation cleanup. Its focused installed-package lane passed 4/4
callback-model cases across three repeats using only the official C++ API and
standard library.

The newly promoted callback-control save/restore slice adds
`cpp-tck.callback-controls-save-restore` and its pure contract twin. It verifies
suppression and release of save initiation/completion, save-status, restore
initiation/status, and restore-completion callbacks, exact labels and identity
metadata, callback-model servicing, and federation cleanup. Its focused
installed-package lane passed 4/4 callback-model cases across three repeats
using only the official C++ API and standard library.

The newly promoted callback-control save/restore-failure slice adds
`cpp-tck.callback-controls-save-restore-failures` and its pure contract twin. It
verifies suppression and release of `federationNotSaved` and
`federationNotRestored`, exact standard failure reasons, callback-model
servicing, and federation cleanup. Its focused installed-package lane passed
4/4 callback-model cases across three repeats using only the official C++ API
and standard library.

The newly promoted callback-control restore-request-failure slice adds
`cpp-tck.callback-controls-restore-request-failure` and its pure contract twin.
It verifies suppression and release of the requesting federate's failed restore
request callback, exact save-label delivery, absence of restore-start callbacks,
callback-model servicing, and federation cleanup. Its focused installed-package
lane passed 4/4 callback-model cases across three repeats using only the official
C++ API and standard library.

The newly promoted callback-control timestamped-attribute slice adds
`cpp-tck.callback-controls-timestamped-attribute-update` and its pure contract
twin. It verifies suppression and release of timestamped reflection and the
time-advance grant, exact value/tag/time/order/transport/retraction metadata,
reflection-before-grant ordering, callback-model servicing, and federation
cleanup. Its focused installed-package lane passed 4/4 callback-model cases
across three repeats using only the official C++ API and standard library.

The newly promoted callback-control timestamped-object-removal slice adds
`cpp-tck.callback-controls-timestamped-object-removal` and its pure contract
twin. It verifies suppression and release of timestamped object removal and the
time-advance grant, exact object/name/tag/time/order/retraction metadata,
removal-before-grant ordering, callback-model servicing, and federation cleanup.
Its focused installed-package lane passed 4/4 callback-model cases across three
repeats using only the official C++ API and standard library.

The newly promoted callback-control timestamped-retraction slice adds
`cpp-tck.callback-controls-timestamped-retraction` and its pure contract twin.
It verifies timestamped interaction delivery and retraction, suppression and
release of the request-retraction callback, exact interaction and retraction
handle metadata, callback ordering, callback-model servicing, and federation
cleanup. Its focused installed-package lane passed 4/4 callback-model cases
across three repeats using only the official C++ API and standard library.

The newly promoted callback-control transportation slice adds
`cpp-tck.callback-controls-transportation` and its pure contract twin. It
verifies suppression and release of standard attribute and interaction
transportation reports and confirmations, exact object/class/attribute/federate
and transportation metadata, committed transportation state, callback-model
servicing, and federation cleanup. Its focused installed-package lane passed
4/4 callback-model cases across three repeats using only the official C++ API and
standard library.

The newly promoted callback-control directed-interaction slice adds
`cpp-tck.callback-controls-directed-interaction` and its pure contract twin. It
verifies target routing, exact parameter/tag/transport/producer metadata,
suppression and release of `receiveDirectedInteraction`, callback-model
servicing, and federation cleanup. Its focused installed-package lane passed
4/4 callback-model cases across three repeats using only the official C++ API
and standard library.

The newly promoted callback-control federation-report slice adds
`cpp-tck.callback-controls-federation-reports` and its pure contract twin. It
verifies exact federation execution and member report content, the
federation-does-not-exist report, callback suppression and release, callback-model
servicing, and federation cleanup. Its focused installed-package lane passed
4/4 callback-model cases across three repeats using only the official C++ API
and standard library.

The newly promoted callback-control attribute-scope slice adds
`cpp-tck.callback-controls-attribute-scope-advisories` and its pure contract
twin. It verifies explicit standard advisory-switch setup, exact object and
attribute sets for in-scope and out-of-scope transitions, callback suppression
and release, callback-model servicing, and region/federation cleanup. Its focused
installed-package lane passed 4/4 callback-model cases across three repeats using
only the official C++ API and standard library.

The newly promoted callback-control Flush Queue slice adds
`cpp-tck.callback-controls-flush-queue-grant` and its pure contract twin. It
verifies suppression and release of a queued timestamped interaction and
`flushQueueGrant`, interaction-before-grant ordering, exact payload/tag/producer/
time/order/retraction metadata, callback-model servicing, and time/federation
cleanup. Its focused installed-package lane passed 4/4 callback-model cases
across three repeats using only the official C++ API and standard library.

The newly promoted callback-control available-time-advance slice adds
`cpp-tck.callback-controls-available-time-advance-callbacks` and its pure
contract twin. It verifies callback suppression and release around standard
Time Advance Request Available and Next Message Request Available delivery,
interaction-before-grant ordering, exact timestamped interaction and retraction
metadata, callback-model servicing, and time/federation cleanup. Its focused
installed-package lane passed 4/4 callback-model cases across three repeats using
only the official C++ API and standard library.

The newly promoted callback-control time-role slice adds
`cpp-tck.callback-controls-time-role-enablement` and its pure contract twin. It
verifies suppression and release around standard time-regulation and
time-constrained enablement callbacks, exact initial-time metadata,
callback-model servicing, and time/federation cleanup. Its focused
installed-package lane passed 4/4 callback-model cases across three repeats using
only the official C++ API and standard library.

The newly promoted `cpp-tck.save-restore-queued-ro-interaction` case covers one
§4.1.2 p. 44 l. 27-28 witness: an undelivered receive-order interaction survives
federate save, execution recreation, and restore, then reaches the receiver
exactly once with its original payload, tag, and producer identity. The focused
installed-package TCK passed 4/4 direct executions under HLA_EVOKED, and its
native Catch2 witness passed 1/1. This does not cover TSO, attribute updates,
HLA_IMMEDIATE, or exhaustive saved-message behavior.

The promoted `cpp-tck.timed-regional-interaction-save-restore` expansion uses the
adapter-supplied DDM FOM to save at time 6, roll back a live retraction, restore
the queued timestamped regional interaction at time 8, and deliver it through
Flush Queue at time 10 with its payload, source-region, order, and retraction
metadata. Three repeat focused runs passed all 6/6 callback-model cases before
promotion.

The promoted `cpp-tck.timed-default-region-interaction-save-restore` expansion
sends through the standard default source region, saves at time 6, restores the
queued interaction at time 8, and delivers it through Flush Queue at time 10
while checking the empty conveyed source-region designator and restored
retraction handle. Three repeat focused runs passed all 6/6 callback-model
cases before promotion.

The promoted `cpp-tck.timed-default-region-attribute-save-restore` expansion
restores a queued default-source timestamped attribute update, verifies empty
conveyed source-region metadata and Flush Queue ordering, and replays the
public retraction handle after restore. Three repeat focused runs passed all
6/6 callback-model cases before promotion.

The native-gap survey now records three semantic native-to-portable mappings:
the two regional-interaction entries and the regular-candidate continuation
lane are covered by existing pure scenarios. Three remaining native fixtures
are mixed or retained ownership continuation/cancellation races that issue an
`If Available` request while the attribute is still owned; standard HLA reports
that request unavailable rather than treating it as a pending continuation,
so they are not force-mapped into the portable TCK. The catalog now promotes the
standard-API base case `cpp-tck.timed-live-tso-regional-attribute-update-multi-recipient-negotiated-regular-candidate-continuation-after-restore`:
its focused installed-package lane passed 4/4 callback-model cases. Evoked mode
retains the regular candidate through negotiated divestiture; immediate mode
verifies the standard unavailable boundary before queued delivery and a
synchronous ordinary ownership-release/divestiture handoff afterward.
The promoted regular-to-regular confirmation-cancellation case
`cpp-tck.timed-live-tso-regional-attribute-update-multi-recipient-negotiated-regular-confirmation-cancel-after-restore`:
passed 4/4 callback-model cases in its focused lane. Evoked mode covers the
full post-confirmation cancellation route; immediate mode verifies the standard
unavailable cancellation window before queued delivery and a synchronous
ordinary ownership-release/divestiture handoff afterward.
The pre-delivery cancellation case
`cpp-tck.timed-live-tso-regional-attribute-update-multi-recipient-negotiated-regular-pre-delivery-cancel-after-restore`
also passed 4/4 callback-model cases. Evoked mode covers the full pre-delivery
cancellation route; immediate mode verifies the same standard callback-window
boundary and ordinary handoff.

The translated slice now includes the ordinary, non-regional timestamped
object-management and alternate-advance frontier, including backward-time
failure boundaries, plus the portable DDM
region, filtering, region-use release on attribute unpublication, and
attribute-scope advisory surface, synchronization-point life cycle, callback
enable/disable controls, asynchronous callback servicing, and the standard
untimed and timestamped federation save/restore control surface. The
connection-loss cleanup is promoted as an adapter-required scenario; the
current-process Python harness is the reference fixture adapter, and the
portable runner accepts an adapter-supplied fixture path. Further MOM service-report variants,
process-restart and fault-injection routes,
durable/timed save images, advanced DDM advisories, and provider-private
diagnostics remain follow-on work. They require capabilities that are not part
of this portable P0–P6 fixture contract and are not made portable by changing
only the language binding.

The adapter-supplied P0 FOM must expose `TckObject` with `Name`, `PayRate`, and
the configured ordinary attribute (default `Value`), mark
`HLAinteractionRoot.TckInteraction` as a directed interaction of that object
class, expose the `Payload` parameter, and define the `High` update-rate
designator. Providers may supply equivalent names through the existing command
line options for the configured ordinary class/attribute/interaction/parameter
surface; the advisory fixture names are part of this small portable contract.
The test source remains unaware of provider registries or private FOM APIs.

## Build and run against a provider

The reusable target is a normal CMake project. The direct-source inputs are
the official `RTI/RTI1516.h` and related headers plus explicit provider
libraries, compile definitions, and link options. A provider adapter owns the
translation from its package to those CMake inputs; the reusable package does
not discover a named provider.

For an installed provider package, use the standard-library-only Python
orchestrator from the repository root. It drives the downstream CMake adapter,
which consumes only the explicit package prefix and disables package-registry
fallback:

```text
python tools/run_cpp_tck.py --package-prefix C:/path/to/installed-provider-package --build-directory .build/cpp-tck-installed --configuration Release --scenario-set verified --callback-model both
```

When reusing a build directory, the runner checks the configured provider
package and API-header paths against `--package-prefix` before building or
running tests. A stale CMake package directory is rejected; use a fresh build
directory for a different installed provider. To inspect an existing build
without compiling or running scenarios:

```text
python tools/check_cpp_tck_package_binding.py --build-directory .build/cpp-tck-installed --package-prefix C:/path/to/installed-provider-package
```

For a manually isolated link, audit its response file as well. This checks
each explicit library path against the adapter-selected package and reports
content hashes, so a copied package cannot be mistaken for a newly built
provider merely because its directory or modification time changed:

```text
python tools/inspect_cpp_tck_link.py --response-file .build/isolated/link.rsp --package-prefix C:/path/to/installed-provider-package --require-package-libraries
```

Supply `--working-directory` when the response file names relative libraries
from a different link directory. Without `--require-package-libraries`, the
tool still fingerprints external absolute libraries but does not reject them.

The installed-package runner runs the direct executable after the CTest gate when
`--results` or `--junit` is supplied. Repeat `--scenario` for a focused
direct-run slice and use `--skip-ctest` when the CTest gate is already recorded:

```text
python tools/run_cpp_tck.py --package-prefix C:/path/to/installed-provider-package --build-directory .build/cpp-tck-installed --scenario cpp-tck.regional-three-dimensional-overlap --skip-ctest --results .build/cpp-tck-installed/three-dimensional.json
```

Focused result files contain only the requested slice. For the strict
catalog-wide evidence check, omit `--scenario` and validate the resulting full
promoted artifact with `python tools/cpp_tck.py --results <file> --promotion
promoted`.

The Python runner uses only `subprocess` argument lists, never a shell. It
accepts `--model-fom`, `--ddm-fom`, `--multi-attribute-fom`,
`--three-dimensional-fom`, `--mim-fom`, `--switches-fom`, repeated
`--ddm-dimension`, repeated `--three-dimensional-dimension`,
`--additional-fom`, `--invalid-fom`, and `--time-implementation`. It also
passes standard `RtiConfiguration` address/settings and the optional
adapter-managed connection-loss fixture through explicit flags. A provider can
therefore substitute an equivalent portable FOM corpus, standard MIM, DDM
dimensions, endpoint, callback model, and compatible logical-time
implementation without changing the reusable test source.
For a new scenario-specific FOM, pass repeatable `--scenario-fom NAME=FILE`
bindings to the Python runner (or set the adapter's
`HLA_RTI_TCK_ADAPTER_SCENARIO_FOMS` CMake cache list). Explicit Python bindings
replace the runner's default list. The executable validates each supplied
file and records the bindings in its result JSON; the portable scenarios read
them without changing the shared options structure for each new FOM.
For direct runs of the no-TSO NMR and NMRA scenarios, supply both NRG variants
explicitly for each service:

```text
--scenario-fom nmr-undefined-galt-nrg-disabled=packages/hla-rti-cpp-tck/fom/p0-tck.xml
--scenario-fom nmr-undefined-galt-nrg-enabled=packages/hla-rti-cpp-tck/fom/nrg-interaction-tck.xml
--scenario-fom nmra-undefined-galt-nrg-disabled=packages/hla-rti-cpp-tck/fom/p0-tck.xml
--scenario-fom nmra-undefined-galt-nrg-enabled=packages/hla-rti-cpp-tck/fom/nrg-interaction-tck.xml
```

These bindings let each scenario compare disabled and enabled NRG FOMs in one
focused run; they do not broaden either scenario beyond its mapped no-TSO result.
The installed-package CMake adapter exposes
`HLA_RTI_TCK_ADAPTER_CONNECTION_LOSS_MARKER` and
`HLA_RTI_TCK_ADAPTER_CONNECTION_LOSS_SERVER_MANAGED` as adapter cache
settings; they remain disabled by default because fault injection is outside
the IEEE API.

The installed-package adapter defaults to the promoted scenario set. The
2026-09-26 historical checkpoint contained 774 promoted IDs and no candidates;
its full per-scenario audit had 768 IDs passing both callback models and six
known provider failures failing both models. That checkpoint is not a current
full-suite result. As of 2026-11-07, the catalog contains 1,748 scenarios
(1,744 promoted and 4 candidates), with 1,791 declared callback-model pairs in
the promoted set. These are inventory counts, not evidence that the full suite
was rerun today or a conformance claim. See
`docs/testing/CPP-RTI-CONFORMANCE-TCK.md` for the historical failure oracles and
evidence details. A fresh `hla_rti_cpp_tck` source build succeeded on 2026-09-26
after explicitly selecting the installed Windows SDK root/version and target
SDK path while retaining normal Visual Studio toolset discovery.
On that rebuilt executable, the connection/callback and
configuration/authorization baselines plus their Java-parity IDs passed both
callback models (8/8). The artifacts are
`.build/cpp-tck-current-credential-baseline.json` and
`.build/cpp-tck-current-credential-parity.json`. Fresh split evidence now covers
all 774 IDs, including the verified explicit-set late-join and ownership
save/restore pairs, the standard-MIM dimension query/report set, the
QueryAttributeOwnership/CancelAttributeOwnershipAcquisition report-and-callback
pairs, and the resignation service-report pair. The new
`GetDimensionHandleSet` base/contract pair passed all four CTest cases and all
four direct callback-model results against `.build/package-tck-current`; the
consolidated six-operation dimension query/report slice passed 24/24 CTest and
24/24 direct callback-model runs. The `GetRangeBounds` base/contract pair also
passed all four focused CTest cases and all four direct callback-model results
against `.build/package-tck-current`; see
`.build/cpp-tck-service-report-range-bounds-corrected-20260926.json` and its
JUnit sibling. Together these seven dimension/range query-report operations
cover 14 scenario IDs, 28 focused CTest cases, and 28 direct callback-model
results. The new `SetRangeBounds` validation pair compiled against
`.build/package-tck-current` and passed all four focused CTest cases and all
four direct callback-model results; it verifies the valid inclusive upper-bound
case and the standard `InvalidRangeBound` exception for equal and reversed
bounds without asserting MOM failure payloads. Evidence is in
`.build/cpp-tck-region-range-validation-candidate-20260926.json` and its JUnit
sibling. The range-dimension membership pair passed its focused installed-
package CTest lane (4/4) and direct callback-model run (4/4), requiring the
standard `RegionDoesNotContainSpecifiedDimension` exception from both query and
setter calls. It makes no MOM failure-payload assertion; evidence is in
`.build/cpp-tck-region-range-dimension-validation-candidate-20260926.json` and
its JUnit sibling. The
successful `SetRangeBounds` service-report base/contract pair passed all four
focused CTest cases and all four direct callback-model runs against
`.build/package-tck-current`. It checks the standard region service type,
argument records, null return marker, serial, reliable delivery, and inherited
`HLAfederate` identity; failure-report details remain excluded. Evidence is in
`.build/cpp-tck-service-report-set-range-bounds-candidate-20260926.json` and its
JUnit sibling. The successful `CommitRegionModifications` service-report
base/contract pair passed all four focused CTest cases and all four direct
callback-model runs against `.build/package-tck-current`. It verifies the
standard region-set argument, null return marker, success state, serial zero,
reliable delivery, and inherited `HLAfederate` identity; it makes no
region-routing or failure-payload assertion. Evidence is in
`.build/cpp-tck-service-report-commit-region-modifications-candidate-20260926.json`
and its JUnit sibling. The successful `DeleteRegion` service-report
base/contract pair passed all four focused CTest cases and all four direct
callback-model runs against `.build/package-tck-current`. It verifies the
standard region-designator argument, null return marker, success state, serial
zero, reliable delivery, inherited `HLAfederate` identity, and post-delete
invalid-region behavior through the standard API; failure-payload assertions
remain excluded. Evidence is in
`.build/cpp-tck-service-report-delete-region-candidate-20260926.json` and its
JUnit sibling. The successful `CreateRegion` service-report base/contract pair
passed all four focused CTest cases and all four direct callback-model runs
against `.build/package-tck-current`. It verifies the type-11 dimension-set
argument, type-42 returned region designator, success state, serial zero,
reliable delivery, inherited `HLAfederate` identity, and standard-API cleanup;
failure-payload assertions remain excluded. Evidence is in
`.build/cpp-tck-service-report-create-region-candidate-20260926.json` and its
JUnit sibling. The
registered installed-package CTest matrix ran
720 IDs (1,440 callback-model cases): 716 IDs passed in both models and four
existing service-report IDs failed in both. The Python process adapter covered
the eight connection-loss IDs omitted by CTest: six passed both models (12/12),
while the two automatic-resign deletion IDs failed both (4/4). See the CTest
transcript at `.build/cpp-tck-current-registered-matrix-20260926.log` and the
connection-loss result artifacts listed in the main TCK checkpoint. The prior
combined evidence had 726 IDs passing both models and six known failures. Three
additional ownership save/restore base/contract pairs—pending negotiated
ownership, acquisition cancellation, and If Available unavailable-callback
delivery—then passed both callback models, bringing the evidence set to 734
passing IDs and six known failures, with no unverified promoted IDs. The
combined four-pair ownership lane passed 16/16 CTest and direct cases; see
`.build/cpp-tck-ownership-save-restore-slices-20260926.json`. A later focused
rerun after adding a BMP
non-ASCII `HLAplainTextPassword` round-trip rebuilt the installed-package TCK
consumer and passed `cpp-tck.configuration-and-authorization-contract` in both
callback models (2/2); see
`.build/cpp-tck-current-password-unicode-20260926.json`. A header/catalog
cross-check also corrected the callback name for four ownership save/restore
scenarios to the official
`FederateAmbassador.confirmAttributeOwnershipAcquisitionCancellation`; the
four IDs passed both models (8/8) in
`.build/cpp-tck-current-ownership-callback-labels-20260926.json`. The ordinary
acquisition-cancellation base/contract pair now maps to `java-tck.ownership`
and passed both models (4/4) in
`.build/cpp-tck-current-acquisition-cancellation-parity-20260926.json`. The
directed-interaction overload audit made whole-class and explicit-set
unpublication and unsubscription signatures explicit in the service-report
catalog rows and their contract twins. All 15 overloaded official
`RTIambassador` methods now have distinct catalog variants. The ordinary
directed-interaction pair passed both models (4/4), and the four directed
service-report base/contract scenarios passed both models (8/8), recorded in
`.build/cpp-tck-current-directed-declaration-overloads-20260926.json` and
`.build/cpp-tck-current-directed-overloads-service-reports-20260926.json`.
The pure C++ synchronization-point explicit-set late-join scenario verifies
that an excluded late member receives the standard
`SynchronizationPointLabelNotAnnounced` exception and that the registered
member can still complete the point. Its base/contract pair passed both callback
models (4/4) against the installed package in
`.build/cpp-tck-current-sync-explicit-late-join-20260926.json`. It is not yet
classified as Java parity: the Java scenario covers an already-joined excluded
member, and this workspace has no current 2025 Java API JAR to verify the exact
late-join companion.

The pure ownership-state save/restore base and contract cases preserve a
completed negotiated transfer across the standard federation save/restore
lifecycle, then resolve the restored object by name and verify its owner through
`isAttributeOwnedByFederate` and `queryAttributeOwnership`. All four focused
CTest cases and both direct callback-model runs passed against the installed
package; evidence is in
`.build/cpp-tck-ownership-state-save-restore-20260926.json` and
`.build/cpp-tck-ownership-state-save-restore-20260926.xml`.
The pending negotiated-ownership save/restore base and contract pair preserve
an outstanding acquisition request and owner confirmation across federation
save/restore, then complete the transfer after restore and verify its callback,
ownership state, and query result. The evoked model uses
`attributeOwnershipAcquisitionIfAvailable`; the immediate model uses the
regular pending acquisition service because the unavailable If Available
callback is reported inline there. Both IDs passed both callback models (4/4
CTest and direct cases) against the installed package; evidence is in
`.build/cpp-tck-pending-ownership-save-restore-20260926.json` and
`.build/cpp-tck-pending-ownership-save-restore-20260926.xml`.
The ownership-acquisition-cancellation pair verifies the cancellation
confirmation is delivered exactly once across federation save/restore without
transferring ownership. The If Available restore pair checks the standard
`attributeOwnershipUnavailable` callback when the owner retains the attribute.
Both pairs passed 4/4 callback-model cases against the installed package. The
combined four-pair ownership lane passed 16/16 cases; its JSON/XML evidence is
`.build/cpp-tck-ownership-save-restore-slices-20260926.json` and
`.build/cpp-tck-ownership-save-restore-slices-20260926.xml`.
Focused follow-ups passed six
update-rate/advisory scenarios under both callback models (12/12), recorded
in `.build/cpp-tck-current-update-rate-callback.json` and
`.build/cpp-tck-current-update-rate-callback-followup.json`; this does not add
IDs. Without the optional connection-loss fixture, those cases remain explicit
expected skips rather than passes. The aggregate `hla_rti_cpp_tck_installed`
CTest remains available for a single full-run check.

The newly promoted `cpp-tck.zero-dimensional-regional-interaction` scenario
and its pure standard contract twin establish ordinary interaction delivery,
then verify that an explicit committed region with no dimensions does not
overlap the ordinary/default subscription. Their focused installed-package
lane passed 4/4 callback-model cases. The source uses only official IEEE C++
API headers and the standard library; provider, FOM, endpoint, and callback
configuration remain adapter inputs.

The newly promoted `cpp-tck.inherited-object-attribute-projection` scenario
and its pure standard contract twin verify discovery of a derived object through
both base and derived subscriptions, base-only inherited-attribute projection,
and derived-subscription delivery of inherited plus declared attributes with
ordinary reflection metadata. Their focused installed-package lane passed 4/4
callback-model cases. The source uses only official IEEE C++ API headers and the
standard library; the rich model FOM, provider, endpoint, and callback
configuration remain adapter inputs.

The newly promoted `cpp-tck.multi-region-interaction-routing` scenario and its
pure standard contract twin verify union routing for multiple explicit source
regions: each overlapping subscription receives one callback with the complete
source-region set, while a disjoint subscription remains silent. Their focused
installed-package lane passed 4/4 callback-model cases. The source uses only
official IEEE C++ API headers and the standard library; provider, FOM, endpoint,
and callback configuration remain adapter inputs.

The newly promoted `cpp-tck.regional-interaction-empty-subscription-sets`
scenario and its pure standard contract twin verify that empty regional
subscription and unsubscription sets are no-ops, while a corresponding
non-empty unsubscription removes the route. Their focused installed-package
lane passed 4/4 callback-model cases. The source uses only official IEEE C++
API headers and the standard library; provider, FOM, endpoint, and callback
configuration remain adapter inputs.

The promoted `cpp-tck.fom-empty-module-validation` scenario checks the
standard empty-FOM rejection boundary, then creates and joins the same
federation name with the adapter-supplied FOM to prove that the rejected
request did not reserve partial state. It uses only the official C++ API.
The promoted `cpp-tck.fom-additional-module-join-atomicity` scenario and its
contract twin reject each adapter-supplied invalid additional FOM with a
standard exception, verify that membership and declaration lookups remain
unchanged, and then verify a valid follow-up join composes shared handles. The
focused installed-package lane passed 4/4 callback-model cases using only the
official C++ API and standard library.
The promoted `cpp-tck.interaction-class-lookup-lifecycle` scenario and its
contract twin cover standard interaction-class handle/name lookup across
pre-connect, pre-join, invalid-name/invalid-handle, and additional-FOM
composition boundaries. Their focused installed-package lane passed 8/8
callback-model cases with the adapter-supplied base and extension FOMs. The
source uses only official IEEE C++ API headers and the standard library.
The promoted `cpp-tck.object-class-lookup-lifecycle` scenario and its
contract twin cover standard object-class handle/name lookup across
pre-connect, pre-join, invalid-name/invalid-handle, and additional-FOM
composition boundaries. The object-class pair passed 4/4 callback-model cases
within the focused six-scenario lane, which passed 12/12 overall. The source
uses only official IEEE C++ API headers and the standard library.
The promoted `cpp-tck.attribute-lookup-lifecycle` scenario and its contract
twin cover standard attribute handle/name lookup across pre-connect, pre-join,
inherited base/derived object classes, invalid-name/invalid-handle boundaries,
and cross-federate handle identity. The attribute pair passed 4/4
callback-model cases within the focused eight-scenario rich-FOM/lookup lane,
which passed 16/16 overall. The source uses only official IEEE C++ API headers
and the standard library.
The promoted `cpp-tck.parameter-lookup-lifecycle` scenario and its contract
twin cover standard parameter handle/name lookup across pre-connect, pre-join,
inherited base/derived interaction classes, invalid-name/invalid-handle
boundaries, and cross-federate handle identity. The parameter pair passed 4/4
callback-model cases within the focused ten-scenario rich-FOM/lookup lane,
which passed 20/20 overall. The source uses only official IEEE C++ API headers
and the standard library.
The promoted `cpp-tck.dimension-lookup-lifecycle` scenario and its contract
twin cover standard dimension handle/name/upper-bound and available-dimension
lookup before connection, before membership, after resign, for invalid inputs,
and across federates. The dimension pair passed 4/4 callback-model cases in its
focused installed-package lane using only official IEEE C++ API headers and the
standard library; the dimensional FOM and dimension names remain adapter inputs.
The separately selectable `cpp-tck.dimension-lookup-valid-handles-after-resignation`
pair adds valid-input post-resignation checks for both class-dimension queries,
dimension-name lookup, and upper-bound lookup. Both IDs passed evoked and
immediate callback models (4/4) against the installed package.
The promoted `cpp-tck.fom-update-rate-value-stability` scenario and its contract
twin verify that a positive base update-rate value remains stable while a new
adapter-supplied update-rate designator is composed through an additional-FOM
join. The focused pair passed 4/4 callback-model cases, and the surrounding
ten-scenario FOM-composition regression fence passed 20/20 CTest and direct
cases. The source uses only official IEEE C++ API headers and the standard
library; the rich FOM, additional FOM, update-rate names, provider, endpoint,
and callback configuration remain adapter inputs.
The promoted `cpp-tck.fom-invalid-create-atomicity` scenario and its contract
twin reject every adapter-supplied invalid single-module create, then reuse the
same federation name for a valid create/join/lookup/resign/destroy lifecycle.
Its focused installed-package lane passed 4/4 callback-model cases using only
the official C++ API and standard library.

The promoted `cpp-tck.fom-invalid-composite-join-atomicity` scenario and its
contract twin reject a mixed valid-plus-invalid additional-FOM join atomically,
verify no membership or declaration mutation, and complete a valid follow-up
join with shared handles. Its focused installed-package CTest lane passed 4/4
callback-model cases using only the official C++ API and standard library.

The promoted `cpp-tck.fom-invalid-mim-create-atomicity` scenario and its
contract twin reject adapter-supplied invalid MIM modules atomically, then
reuse the same federation name for a valid FOM/MIM create, join, lookup,
resign, and destroy lifecycle. Its focused installed-package CTest lane
passed 4/4 callback-model cases using only the official C++ API and standard
library.

The promoted `cpp-tck.fom-invalid-composite-mim-create-atomicity` scenario and
its contract twin reject a mixed valid-plus-invalid FOM module vector atomically
when creating with the standard MIM, then reuse the same federation name for a
valid FOM/MIM create, join, lookup, resign, and destroy lifecycle. Its focused
installed-package CTest lane passed 4/4 callback-model cases using only the
official C++ API and standard library.

The promoted `cpp-tck.fom-empty-mim-create-atomicity` scenario and its contract
twin reject an empty FOM module vector with standard `InvalidFOM`, then reuse the
same federation name for a valid FOM/MIM create, join, lookup, resign, and destroy
lifecycle. Its focused installed-package CTest lane passed 4/4 callback-model
cases using only the official C++ API and standard library.

The promoted `cpp-tck.explicit-mim-creation-contract` and
`cpp-tck.federation-mom-current-fdd-contract` runners expose the standard MIM
composition and federation-MOM current-FDD surfaces as pure C++ contracts.
Their focused four-scenario lane passed 8/8 callback-model cases; provider,
FOM/MIM, endpoint, callback, and logical-time configuration remain adapter
inputs.

The promoted `cpp-tck.custom-transportation-interaction-delivery` scenario and
its pure standard contract twin use the adapter-declared rich FOM to verify
custom transportation handle/name round-trips, ordinary interaction
publication/subscription/send delivery, received transportation identity, and
the standard transportation-type query report. Their focused portable lane
passed 4/4 callback-model cases; the catalog now routes this existing pair
through the portable adapter entry point, and the reusable scenario source uses
only the official C++ API and standard library.

The promoted `cpp-tck.custom-transportation-directed-interaction-delivery`
scenario and its pure standard contract twin use the same adapter-declared rich
FOM to verify ordinary directed publication and subscription, target
registration/discovery, parameter and tag preservation, producer identity,
publisher loopback suppression, universal versus by-ownership delivery, and
custom transportation identity. Their focused portable lane passed 4/4
callback-model cases; the reusable scenario source uses only the official C++
API and standard library, with provider, FOM, endpoint, and callback
configuration remaining adapter inputs.

The promoted `cpp-tck.custom-transportation-regional-attribute-delivery`
scenario and its pure standard contract twin use the adapter-declared rich FOM
and DDM dimensions to verify ordinary regional attribute
publication/subscription/update delivery, conveyed source-region metadata,
overlap filtering, and custom transportation identity. Their focused portable
lane passed 4/4 callback-model cases, and the matching native oracle passed 51
assertions; the reusable scenario source uses only the official C++ API and
standard library.

The promoted `cpp-tck.custom-transportation-regional-interaction-delivery`
scenario and its pure standard contract twin use the same adapter-declared rich
FOM and DDM dimensions to verify ordinary regional interaction
publication/subscription/send delivery, parameter, tag, producer, conveyed
source-region, and custom transportation metadata. Their focused portable lane
passed 4/4 callback-model cases, and the matching native oracle passed 40
assertions; the reusable scenario source uses only the official C++ API and
standard library.

The promoted `cpp-tck.custom-transportation-timestamped-delivery` scenario
and its pure standard contract twin use the adapter-declared rich FOM to
verify timestamped interaction publication/subscription/send delivery,
constrained grant timing, payload/tag/producer/time/order/retraction metadata,
and custom transportation identity without region metadata. Their focused
portable lane passed 4/4 callback-model cases; the catalog now routes this
existing pair through the portable adapter entry point, and the reusable
scenario source uses only the official C++ API and standard library.

The promoted `cpp-tck.custom-transportation-timestamped-directed-delivery`
scenario and its pure standard contract twin use the adapter-declared rich FOM
to verify timestamped directed interaction publication/subscription/send
delivery to a registered target, constrained grant timing,
payload/tag/target/producer/time/order/retraction metadata, and custom
transportation identity. Their focused portable lane passed 4/4 callback-model
cases; the catalog now routes this existing pair through the portable adapter
entry point, and the reusable scenario source uses only the official C++ API
and standard library.

The promoted `cpp-tck.custom-transportation-timestamped-regional-attribute-delivery`
scenario and its pure standard contract twin reuse the standard regional
timestamped-attribute oracle with adapter-declared object, attribute,
interaction, parameter, transportation, and DDM names. Their focused portable
lane passed 4/4 callback-model cases, and the matching native oracle passed 60
assertions; the reusable scenario source uses only the official C++ API and
standard library.

The promoted `java-tck.api-surface-inventory` case checks that the official
C++ headers expose the ambassador, callback, logical-time, all standard handle
classes, handle sets, handle/value maps, federation/save/restore records,
authorization credentials, and byte-container types. It verifies factory
creation, configuration-builder independence, standard enum-family
distinctness, credential and authorization value semantics, copied and borrowed
storage, invalid-handle value semantics, deep independence for handle/value
maps and record/pair vectors, and standard collection/vector behavior without
provider-specific headers or FOM assumptions. It also instantiates every one
of the 109 official derived HLA exception classes and verifies its standard
message/name, copy and assignment, polymorphic-base, and stream behavior.
It also instantiates the official `NullFederateAmbassador` and invokes every
standard callback overload once, covering the callback contract without a provider
or FOM dependency.
The standard `Authorizer` and `AuthorizerFactory` extension interfaces are
exercised through local implementations and `AuthorizationResult` dispatch, without
loading a provider authorizer library.
The official `EncoderException` contract and abstract `DataElement` clone,
same-type, encoding, boundary, hash, and decode operations are also exercised
with a local standard-library-only element.
The abstract `LogicalTime`, `LogicalTimeInterval`, and `LogicalTimeFactory`
interfaces are likewise exercised through local implementations, including
boundary values, arithmetic, comparisons, difference, both encoding overloads,
both decoding overloads, diagnostics, and standard error boundaries.
The same standard-value inventory checks `VariableLengthData` empty construction,
copy independence, borrowed storage, custom-deleter adoption, and the default
array-deleter `takeDataPointer` overload without provider or FOM dependencies.
The promoted `cpp-tck.variable-length-data-contract` runner exposes that value
contract as an independently selectable, provider- and FOM-independent slice.
The promoted `cpp-tck.logical-time-contract` runner similarly exposes the
concrete standard logical-time value and factory contract as an independently
selectable, provider- and FOM-independent slice; RTI time-role and
time-advance behavior remains in `java-tck.logical-time-factory` and
`java-tck.time-advance`.
The promoted `cpp-tck.modify-lookahead` scenario and its pure contract twin
split the lookahead service into an independently selectable standard slice:
they verify the pre-regulation exception boundary, Query Lookahead after
enablement, a valid increase, InvalidLookahead rejection, evoked-mode
InTimeAdvancingState rejection while a TAR is pending without changing the
active interval, deferred decrease, and application of that decrease after a
shared time-advance grant. The
provider package, FOM, endpoint, logical-time implementation, and callback
model remain adapter inputs.
The promoted `cpp-tck.exception-hierarchy-contract` runner exposes the complete
official C++ exception hierarchy as an independently selectable,
provider- and FOM-independent slice; its cross-language parity anchor is
`java-tck.overloads-and-exceptions`.
The promoted `cpp-tck.standard-exception-boundaries` scenario and its contract
twin add deterministic service-level exception outcomes to that API inventory,
using only the adapter-supplied baseline FOM and standard federation services;
there is no Java runtime claim for this C++-only extension.
The promoted `cpp-tck.post-resignation-service-boundaries` scenario and its
contract twin extend that boundary across standard lookups, declarations,
object and interaction services, time management, synchronization, and save
requests after resignation. The focused installed-package lane passed 4/4
callback-model cases; the source remains limited to official IEEE C++ headers
and the standard library.
The promoted `cpp-tck.enum-contract` runner exposes the official C++
enumeration families as an independently selectable, provider- and
FOM-independent slice; its parity anchor is
`java-tck.api-surface-inventory`.
The promoted `cpp-tck.handle-and-collection-contract` runner exposes the
official C++ handle, range, map, set, pair-vector, and federation/restore-vector
value contract as an independently selectable, provider- and FOM-independent
slice; its parity anchor is `java-tck.api-surface-inventory`.
The promoted `cpp-tck.configuration-and-authorization-contract` runner
exposes the official C++ configuration, federation-record, credential,
authorization, and `Authorizer`/`AuthorizerFactory` contract as an independently
selectable, provider- and FOM-independent slice; its parity anchor is
`java-tck.api-surface-inventory`.
The promoted `cpp-tck.authorizer-factory-factory-contract` runner exposes the
official C++ `HLAauthorizerFactoryFactory` selection, naming, creation, and
unsupported-name contract as an independently selectable, provider- and
FOM-independent slice; its parity anchor is `java-tck.api-surface-inventory`.
The promoted `cpp-tck.runtime-identity-contract` runner exposes the official
C++ `rtiName()`/`rtiVersion()` callability, non-empty-value, and process-stability
contract as an independently selectable, provider-neutral slice; its parity
anchor is `java-tck.factory-discovery`.
The promoted `cpp-tck.rti-ambassador-factory-contract` runner exposes the
official C++ `RTIambassadorFactory` construction and repeatable ambassador
creation contract as an independently selectable, provider- and FOM-independent
slice; its parity anchor is `java-tck.factory-discovery`.
The Java-parity `java-tck.factory-discovery` ID now dispatches through the same
portable factory/encoder source, so both factory discovery and its C++ contract
remain provider- and FOM-independent.
The promoted `cpp-tck.logical-time-factory-factory-contract` runner exposes the
official logical-time factory-factory default and integer selection, reference-
factory forwarding, unknown-name rejection, and initial-value construction as an
independently selectable, provider- and FOM-independent slice; its parity anchor
is `java-tck.logical-time-factory`.
The Java-parity `java-tck.logical-time-factory` ID now dispatches through the
portable logical-time factory source, keeping its lifecycle, encoding, arithmetic,
and boundary checks on the standard API with adapter-owned logical-time and FOM
configuration.
The promoted `cpp-tck.logical-time-data-elements-contract` runner exposes the
standard `HLAlogicalTime` and `HLAlogicalTimeInterval` DataElement wrapper
round-trip, nested-buffer, clone/copy, type-compatibility, boundary, and
truncation contract as an independently selectable slice; its provider package,
FOM, endpoint, callback model, and logical-time implementation remain adapter
inputs, and its parity anchor is `java-tck.logical-time-factory`.
The promoted `cpp-tck.connection-callback-contract` runner exposes the standard
connection and callback-control surface as an independently selectable,
adapter-backed slice: all four `connect` overloads, unsupported callback-model
rejection, pre-connect boundaries, callback servicing, disconnect, and
reconnect; its parity anchor is `java-tck.overloads-and-exceptions`.
The promoted `cpp-tck.federation-lifecycle-contract` runner exposes the standard
federation create/join/resign/destroy, automatic-resign directive, federation and
member report, federate lookup, and missing-federation boundary surface as an
independently selectable adapter-backed slice; its parity anchor is
`java-tck.federation-membership`.
The promoted `cpp-tck.declaration-management-contract`,
`cpp-tck.object-management-contract`, `cpp-tck.attribute-interaction-contract`,
and `cpp-tck.directed-interaction-contract` runners expose the standard P0
declaration, ordinary object, ordinary delivery, and directed-interaction
surfaces as independently selectable adapter-backed slices, each retaining its
Java parity anchor.
The promoted `cpp-tck.ownership-management-contract`,
`cpp-tck.synchronization-point-contract`, and
`cpp-tck.federation-save-restore-contract` runners add independently selectable
standard ownership, synchronization-point, and save/restore slices; they use
only the official C++ API and standard library while taking provider, FOM,
endpoint, callback, and logical-time configuration from the adapter.
The promoted `cpp-tck.federation-restore-abort` and
`cpp-tck.federation-restore-abort-contract` runners add the successful restore-
start followed by `abortFederationRestore` lifecycle as an independently
selectable standard slice. Both use only the official C++ API and standard
library; the adapter supplies the provider package, FOM, endpoint, callback
model, and logical-time configuration.
The promoted `cpp-tck.federation-restore-work-item-ownership-assumption` and
`cpp-tck.federation-restore-work-item-ownership-assumption-contract` runners
extend that boundary to standard ownership-assumption work surviving a
save/restore boundary; provider, FOM, endpoint, callback, and logical-time
configuration remain adapter inputs.
The promoted `cpp-tck.asynchronous-delivery-contract`,
`cpp-tck.timestamped-attribute-update-contract`,
`cpp-tck.timestamped-object-deletion-contract`,
`cpp-tck.alternate-time-advances-contract`, and
`cpp-tck.timestamped-interactions-contract`,
`cpp-tck.timestamped-interaction-source-resignation-contract`,
`cpp-tck.timestamped-interaction-source-resignation-fanout-contract`,
`cpp-tck.timestamped-directed-interactions-contract`, and
`cpp-tck.timestamped-directed-interaction-source-resignation-contract`,
`cpp-tck.timestamped-directed-interaction-source-resignation-fanout-contract`,
`cpp-tck.timestamped-directed-alternate-advances-contract` runners extend that
same boundary to callback servicing, timestamped ordinary attribute and
interaction delivery, source-resignation queue retention, recipient fan-out,
directed target routing, directed source-resignation retention, per-recipient
fan-out, retraction, and the standard alternate time-advance paths. The promoted
`cpp-tck.timestamped-interaction-mixed-advances-contract`,
`cpp-tck.timestamped-interaction-flush-queue-future-input-contract`, and
`cpp-tck.timestamped-interaction-tso-designator-terminalization-contract`
runners expose the mixed-advance, future-input Flush Queue, and terminal
retraction boundaries as independently selectable pure standard C++ contracts.
They take provider, FOM, endpoint, callback, and logical-time configuration from
the adapter.
The Flush Queue future-input scenario also verifies the frontier-equal early
grant boundary: after delivering a timestamp at the GALT frontier and reporting
the actual and optimistic grant times, the now-regulating receiver sends at
queried logical time plus its queried lookahead without changing logical time.
The scenario and contract twin passed both callback models (4/4 executions) in
`out/mgw/tck-dse-ro-regional-20261016/fqr-post-grant-bound-frontier-equal-20261016.json`
and `out/mgw/tck-dse-ro-regional-20261016/fqr-post-grant-bound-contract-20261016.json`.
The Java parity source compiles against the pinned 2025 API JAR; runtime
verification remains adapter-dependent.

The regional interaction alternate-advance scenario now also establishes a
distinct FQR actual/optimistic pair (5/7), queries lookahead, and verifies a
post-grant regional send at time 6 while actual logical time remains 5. The
scenario and contract twin passed both callback models and the focused CTest
gate (4/4) against the installed package; evidence:
`out/mgw/tck-dse-ro-regional-20261016/regional-interaction-fqr-post-grant-gate-20261016.json`.
The promoted `cpp-tck.timestamped-directed-interaction-retraction` scenario and
its contract twin cover the directed-message retraction boundary: a queued
timestamped directed interaction is retracted before delivery, the receiver
advances cleanly, and a later message proves normal delivery with target, tag,
producer, time, order, transportation, and retraction metadata. The source uses
only the official IEEE C++ API and standard library; provider, FOM, endpoint,
logical-time, and callback configuration remain adapter inputs.
The promoted `cpp-tck.timestamped-directed-interaction-retraction-fanout`
scenario and its contract twin extend that boundary to two independent
constrained recipients: one retraction suppresses both queued copies, each
recipient advances without a stale callback, and a later directed message
delivers to both with target, payload, producer, time/order, transportation,
and retraction metadata before the delivered handle reaches the standard
`MessageCanNoLongerBeRetracted` boundary.
The source remains limited to the official IEEE C++ API and standard library;
provider, FOM, endpoint, logical-time, and callback configuration remain
adapter inputs.
The promoted `cpp-tck.timestamped-interaction-cross-producer-order-contract`,
`cpp-tck.timestamped-interaction-no-fanout-contract`, and
`cpp-tck.timestamped-interaction-retraction-fanout-contract` runners add
timestamp ordering, no-fan-out terminalization, and delivered-versus-queued
retraction fan-out boundaries on the same pure standard API surface. The
promoted `cpp-tck.timestamped-attribute-order-cohort-contract`,
`cpp-tck.timestamped-attribute-update-queued-passel-retraction-contract`, and
`cpp-tck.timestamped-attribute-update-no-fanout-contract` runners add
timestamped attribute ordering, queued passel retraction, and no-recipient
terminalization on the same pure standard API surface. The
promoted `cpp-tck.timestamped-attribute-update-alternate-advances-contract`,
`cpp-tck.timestamped-attribute-update-flush-queue-future-input-contract`, and
`cpp-tck.timestamped-attribute-update-reenable-contract` runners add alternate
advance servicing, future-input Flush Queue behavior, and Time Constrained
re-enable boundaries on the same pure standard API surface. The
promoted `cpp-tck.timestamped-attribute-source-resignation-contract`,
`cpp-tck.timestamped-attribute-source-resignation-fanout-contract`, and
`cpp-tck.timestamped-attribute-update-regulation-reenable-contract` runners add
post-resignation ownership and queued delivery, per-recipient timestamped
attribute fan-out, and Time Regulation re-enable with changed lookahead on the
same pure standard API surface. They use only the official C++ API and standard
library while taking provider, FOM, endpoint, callback, and logical-time
configuration from the adapter. The
promoted `cpp-tck.timestamped-object-deletion-no-fanout-contract`,
`cpp-tck.timestamped-object-deletion-tombstone-contract`, and
`cpp-tck.timestamped-object-deletion-regulation-reenable-contract` runners
extend the same pure boundary to no-recipient deletion retraction and
ownership/name restoration, terminal deletion tombstones and named
re-registration, and Time Regulation re-enable with changed lookahead. They
use only the official C++ API and standard library while taking provider, FOM,
endpoint, callback, and logical-time configuration from the adapter. The
promoted `cpp-tck.timestamped-object-deletion-source-resignation-fanout-contract`,
`cpp-tck.timestamped-object-deletion-retraction-joined-owners-contract`, and
`cpp-tck.timestamped-object-deletion-mixed-advances-contract` runners add
independent post-resignation fan-out, joined-owner retraction cleanup, and
Flush Queue/TAR-available/NMR-available delivery boundaries on the same pure
standard surface. The
promoted `cpp-tck.timestamped-interaction-regulation-reenable-contract`,
`cpp-tck.timestamped-interaction-reenable-contract`,
`cpp-tck.timestamped-directed-interaction-reenable-contract`, and
`cpp-tck.timestamped-directed-interaction-regulation-reenable-contract` runners
add ordinary and directed timestamped Time Constrained/Time Regulation
re-enable boundaries with the same adapter-owned configuration. The
promoted `cpp-tck.support-services-contract`,
`cpp-tck.standard-order-and-transportation-lookups`,
`cpp-tck.standard-order-and-transportation-lookups-contract`,
`cpp-tck.transport-order`, `cpp-tck.transport-order-contract`, and
`cpp-tck.relevance-advisories-contract` runners similarly expose the standard
support lookup, ordinary order/transport, and advisory-switch surfaces as
independently selectable pure C++ slices.
The Java-parity `java-tck.transport-order` ID now dispatches through the same
portable ordinary order/transport implementation, keeping the language-parity
entry point on the standard-only source and adapter-owned configuration.
The promoted `java-tck.synchronization`, `cpp-tck.synchronization-points`, and
`cpp-tck.synchronization-point-contract` runners now expose the Java-parity
synchronization-point lifecycle through the portable standard source, including
global and explicit-set registration, late-join announcement, achievement
failure metadata, completion callbacks, and lifecycle boundaries.
The promoted `cpp-tck.transportation-type-change` scenario and its pure contract
twin similarly expose ordinary attribute and interaction transportation-type
changes as an independently selectable standard slice. They verify standard
reliable/best-effort lookup, pending versus immediate confirmation boundaries,
delivery before and after confirmation, and committed query reports while the
provider package, FOM, endpoint, and callback model remain adapter inputs.
The promoted `cpp-tck.order-type-change` scenario and its pure contract twin
similarly expose the remaining ordinary order-control route as a separate
portable standard slice, covering prospective defaults, per-object overrides,
receive-order interaction control, timestamped delivery, and order/retraction
metadata without adding provider-specific dependencies.
The promoted `cpp-tck.fom-model-contract`,
`cpp-tck.fom-module-composition-contract`,
`cpp-tck.fom-additional-module-join-atomicity-contract`, and
`cpp-tck.fom-empty-module-validation-contract` runners similarly expose the
standard FOM model, module-composition, and empty-module validation surfaces as
independently selectable pure C++ slices.
The promoted `cpp-tck.service-report-interaction-contract`,
`cpp-tck.service-report-attribute-update-contract`,
`cpp-tck.service-report-register-object-instance-contract`, and
`cpp-tck.service-report-delete-object-instance-contract` runners expose the
ordinary MOM service-report success routes as independently selectable pure C++
slices using adapter-supplied standard MIM/FOM inputs.
The promoted `cpp-tck.service-report-synchronization-contract` runner adds the
same pure standard boundary for synchronization-point registration,
confirmation, announcement, achievement, and completion reports. Its focused
installed-package lane passed 4/4 callback-model cases; the source uses only
official IEEE C++ API headers, standard MIM data elements, and the standard
library.
The promoted `cpp-tck.service-report-interlock-contract` runner adds the same
pure standard boundary for the service-reporting switch and
`HLAreportServiceInvocation` subscription interlocks. Its focused
installed-package lane passed 4/4 callback-model cases; the provider package,
FOM, endpoint, and callback configuration remain adapter-owned.
The promoted `cpp-tck.null-federate-ambassador-contract` runner exposes the
official C++ `NullFederateAmbassador` callback and overload contract as an
independently selectable, provider- and FOM-independent slice; its parity
anchor is `java-tck.api-surface-inventory`.
The promoted `cpp-tck.data-element-contract` runner exposes the official
C++ `DataElement` base clone, type, encoding, boundary, hash, and decode
contract as an independently selectable, provider- and FOM-independent
slice; its parity anchor is `java-tck.api-surface-inventory`.
The promoted `cpp-tck.basic-data-elements-contract` runner exposes the scalar
basic-data-element wire and validation contract as an independently selectable,
provider- and FOM-independent slice; composite record, array, and variant-record
coverage is separately exposed by `cpp-tck.composite-data-elements-contract`
and retained in `java-tck.encoder-round-trip` for cross-language parity.
The promoted `cpp-tck.composite-data-elements-contract` runner exposes the
composite array, record, and variant-record wire and validation contract as an
independently selectable, provider- and FOM-independent slice.

The promoted `cpp-tck.directed-interaction-declarations-valid-inputs-after-resignation`
scenario and contract twin cover all six non-region class-scoped directed-
interaction publication/subscription overloads. They resolve the valid
object-class/interaction-class association from the adapter FOM, verify each
declaration succeeds while joined, and then verify
`FederateNotExecutionMember` after resignation with the same handles under both
callback models. The direct installed-package JSON/JUnit evidence is in
`.build/cpp-tck-directed-interaction-declarations-candidate/`, and the focused
verified CTest pair passed 4/4.

The promoted `cpp-tck.interaction-transportation-query-valid-inputs-after-resignation`
scenario and contract twin query a valid active peer's published adapter-FOM
interaction class, verify the `reportInteractionTransportationType` callback
and resolvable type handle, then verify `FederateNotExecutionMember` after the
requester resigns while the peer remains active. The direct installed-package
JSON/JUnit evidence is in
`.build/cpp-tck-interaction-transportation-query-candidate/`, and the focused
verified CTest pair passed 4/4.

The promoted `cpp-tck.support-switch-getter-lifecycle-boundaries` scenario and
contract twin call all 13 standard boolean support-switch getters while joined,
then verify `FederateNotExecutionMember` after resignation and `NotConnected`
after the federation is destroyed and the connection is closed. They do not
assume any provider-specific getter defaults or exercise region behavior. The
direct installed-package JSON/JUnit evidence is in
`.build/cpp-tck-support-switch-getters-candidate/`; focused candidate and
verified CTest runs passed 4/4 each for both callback models. At that checkpoint,
the catalog contained 796 scenario IDs (794 promoted, 2 candidates).

The promoted `cpp-tck.automatic-resign-directive-lifecycle-boundaries` pair
round-trips `DELETE_OBJECTS` while joined, restores `NO_ACTION` before resigning,
then verifies the standard membership and connection exceptions for both the
getter and setter (§§10.44–10.45). Direct installed-package JSON/JUnit evidence
and the focused candidate and verified CTest runs each passed 4/4 across both
callback models.

At that checkpoint, the catalog contained 798 scenario IDs (796 promoted, 2 candidates). One
remaining candidate is `cpp-tck.federate-lost-mom-report`. An initial adapter
attempt used an older install prefix and failed during federation creation;
fresh-prefix follow-up and the current blocker are recorded in the handoff below.
The pair remains unpromoted. Separately, the
publication-dependent order/transportation change cases still need a
canonical-clause precedence check; the official API header lists their
publication and membership exceptions without specifying precedence, so no
membership-only assertion has been added.

The promoted `cpp-tck.federation-mom-save-conditionals` scenario observes the
standard `HLAfederation` MOM object's `HLAnextSaveName/Time` and
`HLAlastSaveName/Time` conditionals. It verifies empty initial values, a
timestamped pending save, reliable RTI-originated reflection metadata, clearing
of the next values at save admission, and publication of the last values after
successful completion. It uses only the adapter-supplied standard MIM/FOM and
logical-time implementation with the official
`RTIambassador`/`FederateAmbassador` API.

The promoted `cpp-tck.joined-federate-mom-federate-state-save-restore` scenario
observes the standard `HLAfederateState` MOM attribute from a joined federate
across save initiation, save completion, restore initiation, and restore
completion. It verifies the state sequence `1 -> 3 -> 1 -> 5 -> 1`, conditional
initial-state reflection, suppression of the saving federate's own state
reflection, standard save/restore callbacks, and reliable RTI-generated
metadata in both callback models using only the standard MIM and official IEEE
C++ API.

The promoted `cpp-tck.joined-federate-mom-removed-object-count` scenario uses
the standard `HLAobjectRoot.HLAmanager.HLAfederate` MOM object to observe
`HLAobjectInstancesRemoved` after a receive-order ordinary object deletion. It
first queries `HLAfederateHandle` and verifies the standard
`FederateAmbassador::attributeIsOwnedByRTI` result for the RTI-owned MOM
object, then checks reliable RTI-originated reflection metadata, the
removed-object counter, and the ordinary removal callback. It requests a
one-second `HLAsetTiming` period for the observer and verifies that the
periodic reflection preserves the count, then disables periodic reporting. It
also exercises the same RTI-owned MOM object through
`RequestAttributeValueUpdate` with a standard `HLAreportServiceInvocation`
report, checking the MIM-defined report parameters without treating the
`HLAfederate` routing dimension as a parameter. The scenario uses only the
adapter-supplied standard MIM/FOM and official IEEE C++ API.

The promoted `cpp-tck.joined-federate-mom-removed-object-count-contract` runner
exposes that RTI-owned joined-federate MOM object-removal route as an
independently selectable pure standard C++ contract. It keeps the
`HLAfederateHandle`/`HLAobjectInstancesRemoved` ownership and reflection checks,
the direct and periodic count values, receive-order removal callback, standard
service report, and cleanup while taking the provider, FOM, MIM, endpoint,
callback, and logical-time configuration from the adapter.

The promoted `cpp-tck.joined-federate-mom-registered-object-count` scenario uses
the standard joined-federate MOM object to request
`HLAobjectInstancesRegistered` directly. It verifies the `HLAinteger32BE`
count at zero before registration, one after the first successful adapter-supplied
object registration, and two after the second, along with standard handle/name
lookups, reliable RTI-originated reflection metadata, and provider-neutral
cleanup in both callback models. It also configures the standard `HLAsetTiming`
period for the represented owner and checks a periodic reflection of two after
the second registration before disabling periodic reporting.

The promoted `cpp-tck.joined-federate-mom-registered-object-count-contract`
runner exposes the direct and periodic MOM registration-count route as an
independently selectable pure standard C++ contract. It takes the provider,
FOM, standard MIM, endpoint, callback, logical-time, and application object
configuration from the adapter; periodic delivery is enabled and disabled
through standard `HLAsetTiming` interactions, without private headers,
registries, or diagnostics.

The promoted `cpp-tck.joined-federate-mom-object-lifecycle` pair observes the
standard `HLAmanager.HLAfederate` object through ordinary active subscription.
It checks discovery and public object-name/class lookups, verifies the reflected
federate handle/name/type, a non-empty required `HLAfederateHost` Unicode value,
and `HLAFOMmoduleDesignatorList` without asserting a platform-specific hostname
spelling. It requests those values again through the discovered object handle,
then requests and verifies all 42 HLAfederate P-designated Table 8 attributes
for both joined federates. The `HLAreportServiceFile` check is limited to
requested-value publication; it does not resolve its Static/Conditional source
conflict (RL-041). The scenario confirms removal when two joined-federate
lifetimes resign. One Join supplies
the adapter's additional FOM module and the other supplies none, so the
expected designator lists are adapter-derived rather than provider-specific.
The scenario passes in both callback models against the installed package. The
expanded 42-attribute P-set request is C++-only; the existing Java lifecycle
scenario does not establish this full attribute-set coverage.

The promoted `cpp-tck.joined-federate-mom-time-state-durations` scenario uses
the standard joined-federate MOM object to observe `HLAtimeGrantedTime` and
`HLAtimeAdvancingTime` through direct AVU and one `HLAsetTiming` periodic
reflection. It verifies official four-octet nonnegative `HLAinteger32BE`
durations and reliable RTI-originated metadata in both callback models using
only the adapter-supplied standard MIM/FOM and official IEEE C++ API.

The promoted `cpp-tck.joined-federate-mom-time-state-durations-contract` runner
exposes that joined-federate MOM time-state route as an independently selectable
pure standard C++ contract. It keeps direct and periodic duration reporting,
official `HLAinteger32BE` decoding, RTI-originated reflection metadata,
adapter-supplied logical-time and standard MIM boundaries, and teardown without
provider-specific headers or diagnostics.

The promoted `cpp-tck.joined-federate-mom-galt-lits-periodic` scenario uses the
standard joined-federate MOM object to verify direct and periodic `HLAGALT` and
`HLALITS` values, including the undefined-value boundary after the sole time
regulator is disabled. It uses standard MIM/FOM lookup, `HLAsetTiming`, and
official logical-time/encoder types in both callback models.

The promoted `cpp-tck.joined-federate-mom-galt-lits-periodic-contract` runner
exposes that joined-federate MOM time-statistics route as an independently
selectable pure standard C++ contract. It keeps the direct and periodic
`HLAGALT`/`HLALITS` reflections, active-regulator and undefined-value
boundaries, and standard cleanup while taking the provider, FOM, MIM,
endpoint, callback, and logical-time configuration from the adapter.

The promoted `cpp-tck.joined-federate-mom-tso-length-periodic` scenario uses
the standard `HLATSOlength` MOM attribute to verify direct and periodic queued
timestamped-interaction counts, then verifies the count returns to zero after
the timestamp is granted. The interaction and parameter come from the adapter
FOM; all MOM, time, callback, and encoding behavior is exercised through the
official IEEE C++ API in both callback models.

The promoted `cpp-tck.joined-federate-mom-tso-length-periodic-contract` runner
exposes that joined-federate MOM queue-statistics route as an independently
selectable pure standard C++ contract. It keeps the direct and periodic
`HLATSOlength` reflections, queued timestamped interaction and post-grant
cleanup checks, and standard teardown while taking the provider, FOM, MIM,
endpoint, callback, and logical-time configuration from the adapter.

The TSO-length traceability follow-up maps the standard MIM declaration at
`HLAstandardMIM-2025.xml` lines 308-317 to IEEE 1516.1-2025 clause 11.4.1.
Two clean installed-package consumer builds passed the base and contract IDs
under both callback models; the second build also passed the corresponding
`HLAROlength` pair. This is repeated evidence against the same installed
provider, not independent-provider or conformance evidence.

The promoted `cpp-tck.joined-federate-mom-ro-length-periodic` scenario uses
the adapter-supplied ordinary interaction to hold receive-order deliveries,
checks direct and `HLAsetTiming`-periodic `HLAROlength` values, and verifies the
queue returns to zero after callback delivery. It exercises evoked and
immediate callback models using only the official C++ API. Two independent
installed-package consumer builds each passed all four focused CTest entries
(two scenario IDs across both callback models) and direct runs for both IDs
across both models. These are repeated runs against the same installed provider,
not independent-provider or conformance evidence.

The promoted `cpp-tck.joined-federate-mom-updates-sent-counts` scenario uses the
adapter-supplied ordinary object class and attribute with standard reliable and
best-effort transportation. It requests `HLArequestUpdatesSent` and verifies
the two `HLAreportUpdatesSent` transport buckets, nested standard
`HLAobjectClassBasedCounts` decoding, RTI-originated metadata, and the empty
response for a requester with no sent updates in both callback models.

The promoted `cpp-tck.joined-federate-mom-updates-sent-counts-contract` runner
exposes that joined-federate MOM update-accounting route as an independently
selectable pure standard C++ contract. It keeps the reliable and best-effort
transport buckets, nested standard `HLAobjectClassBasedCounts` decoding,
transportation-change confirmation, RTI-originated metadata, empty-response
boundary, and standard teardown while taking the provider, FOM, MIM, endpoint,
callback, and application class configuration from the adapter.

The promoted `cpp-tck.joined-federate-mom-interactions-received-counts` scenario
delivers one adapter-supplied ordinary interaction reliably and two after a
standard best-effort transport change. It requests
`HLArequestInteractionsReceived` and verifies the two
`HLAreportInteractionsReceived` transport buckets, nested standard
`HLAinteractionCounts` decoding, receiver metadata, and the empty response for
a requester with no received interactions in both callback models.

The promoted `cpp-tck.joined-federate-mom-interactions-received-counts-contract`
runner exposes that joined-federate MOM interaction-accounting route as an
independently selectable pure standard C++ contract. It keeps the reliable and
best-effort transport buckets, nested standard `HLAinteractionCounts` decoding,
transportation-change confirmation, receiver metadata, empty-response
boundary, and standard teardown while taking the provider, FOM, MIM, endpoint,
callback, and application interaction configuration from the adapter.

The promoted `cpp-tck.joined-federate-mom-interactions-sent-counts` scenario
sends one adapter-supplied ordinary interaction reliably and two after a
standard best-effort transport change. It requests
`HLArequestInteractionsSent` and verifies the two
`HLAreportInteractionsSent` transport buckets, nested standard
`HLAinteractionCounts` decoding, sender metadata, and the empty response for an
idle joined federate in both callback models.

The promoted `cpp-tck.joined-federate-mom-interactions-sent-counts-contract`
runner exposes that joined-federate MOM sent-interaction accounting route as an
independently selectable pure standard C++ contract. It keeps the reliable and
best-effort transport buckets, nested standard `HLAinteractionCounts` decoding,
transportation-change confirmation, sender metadata, empty-response boundary,
and standard teardown while taking the provider, FOM, MIM, endpoint, callback,
and application interaction configuration from the adapter.

The promoted `cpp-tck.joined-federate-mom-reflections-received-counts` scenario
delivers one adapter-supplied attribute reflection reliably and two after a
standard best-effort transport change. It requests
`HLArequestReflectionsReceived` and verifies the two
`HLAreportReflectionsReceived` transport buckets, nested standard
`HLAobjectClassBasedCounts` decoding, receiver metadata, and the empty response
for a requester with no received reflections in both callback models.

The promoted `cpp-tck.joined-federate-mom-reflections-received-counts-contract`
runner exposes that joined-federate MOM reflection-accounting route as an
independently selectable pure standard C++ contract. It keeps the reliable and
best-effort transport buckets, nested standard `HLAobjectClassBasedCounts`
decoding, receiver metadata, attribute-transportation confirmation,
empty-response boundary, and standard teardown while taking the provider, FOM,
MIM, endpoint, callback, and application object/attribute configuration from the
adapter.

The promoted `cpp-tck.joined-federate-mom-reflection-counts` scenario observes
the standard joined-federate MOM `HLAobjectInstancesReflected` and
`HLAreflectionsReceived` counters through direct attribute-value requests and
periodic `HLAsetTiming` reflections. It distinguishes repeated reflections of
one object from first reflections of another, includes a timestamped reflection,
and verifies both ordinary and timestamped callback paths using only the
adapter-supplied FOM, standard MIM, logical-time implementation, and official
IEEE C++ API.

The promoted `cpp-tck.joined-federate-mom-reflection-counts-contract` runner
exposes that direct/periodic joined-federate MOM reflection route as an
independently selectable pure standard C++ contract. It keeps the repeated-versus
first-reflection distinction, `HLAsetTiming` periodic delivery, timestamped
reflection ordering, standard time-advance callbacks, nested MOM data-element
decoding, and teardown while taking the provider, FOM, MIM, endpoint, callback,
logical-time, and application object/attribute configuration from the adapter.

The promoted `cpp-tck.joined-federate-mom-directed-interactions-received-counts`
scenario sends one ordinary and one directed interaction of the same
adapter-supplied class, proves that ordinary receipt is excluded from
`HLAreportDirectedInteractionsReceived`, and verifies the reliable directed
bucket plus empty best-effort and idle buckets through nested standard
`HLAinteractionCounts`. It uses only the adapter-supplied FOM, standard MIM,
and official IEEE C++ API.

The promoted `cpp-tck.joined-federate-mom-directed-interactions-received-counts-contract`
runner exposes that joined-federate MOM directed-interaction accounting route as
an independently selectable pure standard C++ contract. It keeps the ordinary
versus directed delivery distinction, reliable and best-effort directed buckets,
nested standard `HLAinteractionCounts` decoding, receiver metadata,
transportation-change confirmation, empty-response boundaries, and standard
teardown while taking the provider, FOM, MIM, endpoint, callback, and
application object/interaction configuration from the adapter.

The promoted `cpp-tck.joined-federate-mom-directed-interactions-sent-counts`
scenario sends one ordinary and two directed interactions of the same
adapter-supplied class, changes the class to best effort for an ordinary send,
and proves that only the directed sends enter
`HLAreportDirectedInteractionsSent`. It verifies the reliable directed bucket
plus empty best-effort and idle buckets through nested standard
`HLAinteractionCounts`, using only the adapter-supplied FOM/MIM and official
IEEE C++ API.

The promoted `cpp-tck.joined-federate-mom-directed-interactions-sent-counts-contract`
runner exposes that joined-federate MOM directed-interaction sent-accounting
route as an independently selectable pure standard C++ contract. It keeps the
ordinary-versus-directed filtering, reliable and best-effort directed buckets,
nested standard `HLAinteractionCounts` decoding, sender metadata,
transportation-change confirmation, empty-response boundaries, and standard
teardown while taking the provider, FOM, MIM, endpoint, callback, and
application object/interaction configuration from the adapter.

The promoted `cpp-tck.mom-transportation-type-change-request` scenario uses the
standard MIM request interactions for attribute and interaction transportation-
type changes. It verifies the corresponding confirmation callbacks, ordinary
object reflection and interaction delivery under best effort, reliable
per-federate transport isolation, and the RTI-originated service report. The
request payloads use official standard encodings while the adapter supplies the
FOM, MIM, endpoint, callback model, and logical-time implementation.

The promoted `cpp-tck.mom-transportation-type-change-request-contract` runner
exposes the same standard MIM transportation-change request, confirmation,
delivery-isolation, service-reporting, and cleanup checks as an independently
selectable pure standard C++ contract. Provider, FOM, MIM, endpoint, callback,
and application configuration remain adapter inputs.

The promoted `cpp-tck.timestamped-attribute-update-no-fanout` scenario proves
that a time-regulating producer receives a valid retraction handle for a
timestamped update with no eligible recipient, can legally retract it once,
and receives the standard `MessageCanNoLongerBeRetracted` boundary on reuse.
It also verifies that no local reflection or retraction callback is generated.
The scenario uses only the adapter-supplied ordinary FOM, logical-time
implementation, and official IEEE C++ API.

The promoted `cpp-tck.timestamped-attribute-update-ownership-transfer` scenario
accepts a timestamped attribute update, transfers ownership before the
constrained grant, and verifies exact value, tag, time, producer, order, and
retraction metadata after the new owner acquires the attribute. It uses only
the adapter-supplied FOM, logical-time implementation, and official
`RTIambassador`/`FederateAmbassador` API. The promoted
`cpp-tck.timestamped-attribute-update-ownership-transfer-contract` runner
exposes the same ownership, queued-delivery, callback, metadata, time-advance,
and retraction boundaries as an independently selectable pure standard contract.

The promoted `cpp-tck.timestamped-attribute-source-resignation` scenario queues
an ordinary timestamped attribute update, resigns the source with unconditional
divestiture, acquires the application attribute on the surviving federate, and
then verifies delivery from the resigned producer after an independent clock
advances. It checks ownership callbacks, post-resignation retraction rejection,
callback-before-grant ordering, and exact value, tag, time, producer, order,
transportation, and retraction metadata using only the adapter-supplied FOM,
logical-time implementation, and official `RTIambassador`/`FederateAmbassador`
API.

The promoted `cpp-tck.timestamped-attribute-source-resignation-fanout` scenario
queues one ordinary timestamped attribute update for two constrained recipients,
resigns the source, and verifies independent recipient grants, one reflection
per recipient, preserved value/tag/time/order/transportation metadata, and the
terminal retraction boundary. The promoted
`cpp-tck.timestamped-attribute-update-regulation-reenable` scenario queues an
ordinary timestamped update, disables and re-enables producer Time Regulation
with a changed lookahead, and verifies Query Lookahead, callback-before-grant
ordering, reflection metadata, and terminal retraction. Both scenarios use only
the adapter-supplied FOM, logical-time implementation, and official
`RTIambassador`/`FederateAmbassador` API.

The promoted `cpp-tck.timestamped-attribute-order-cohort` scenario queues
different-timestamp updates plus an equal-timestamp pair and verifies that two
independent constrained recipients each receive the complete timestamp-5
cohort before their grants, followed by the timestamp-7 update. It allows the
standard's unspecified order within the equal-timestamp cohort while checking
exact value, tag, producer, time/order, transportation, and retraction
metadata through only the adapter-supplied ordinary FOM, logical-time
implementation, and official `RTIambassador`/`FederateAmbassador` API.

The promoted `cpp-tck.timestamped-attribute-update-queued-passel-retraction`
scenario submits two adapter-defined timestamped attribute values, retracts the
first queued update before its grant, and verifies complete value coverage,
callback-before-grant ordering, and exact tag, time, producer, order,
transportation, and retraction metadata for the later delivery. It uses only the
adapter-supplied multi-attribute FOM, logical-time implementation, and official
`RTIambassador`/`FederateAmbassador` API.

The promoted `cpp-tck.timestamped-object-deletion-retraction-joined-owners`
scenario transfers one attribute to a joined member, delivers a timestamped
object removal to that member, and then has it resign before the producer
retracts the deletion. It verifies that the departed member receives no
retraction callback, joined members recover the object identity, and the
departed member's former attribute remains unowned. The scenario uses only the
adapter-supplied multi-attribute FOM, logical-time implementation, and official
IEEE C++ API.

The promoted `cpp-tck.timestamped-object-deletion-no-fanout-contract` runner
checks the exact lookahead boundary, no-recipient deletion retraction, object
name/identity restoration, local attribute-ownership restoration, and the
absence of retraction fan-out. The promoted
`cpp-tck.timestamped-object-deletion-tombstone-contract` runner checks the
terminal deletion tombstone, `MessageCanNoLongerBeRetracted`, and named
registration reuse. The promoted
`cpp-tck.timestamped-object-deletion-regulation-reenable-contract` runner
checks changed Query Lookahead, removal-before-grant ordering, removal
metadata, object identity cleanup, and terminal retraction after Time
Regulation re-enable. All three runners use only the adapter-supplied FOM and
logical-time implementation plus the official IEEE C++ API.

The promoted `cpp-tck.service-report-interaction` scenario uses only the
official `RTIambassador`/`FederateAmbassador` API and standard encoder types to
subscribe to `HLAreportServiceInvocation` from an adapter-supplied standard
MIM. It verifies the successful ordinary `SendInteraction` report in both
callback models; provider-specific MOM headers and registry surfaces are not
required. The adjacent promoted `cpp-tck.service-report-attribute-update`
scenario verifies the same standard report contract for an ordinary
`UpdateAttributeValues` service.
The promoted `cpp-tck.service-report-receive-order-interaction` scenario and
its contract twin extend that route with an independent ordinary receiver. The
focused installed-package lane passed 4/4 cases across `HLA_EVOKED` and
`HLA_IMMEDIATE`, verifying callback timing, standard MOM report payloads, and
  application interaction metadata with only adapter-supplied FOM/MIM inputs.
  The promoted `cpp-tck.service-report-timestamped-directed-interaction` scenario
  and its contract twin extend that route through time-regulated timestamped
  `SendDirectedInteraction`. Their focused installed-package lane passed 4/4
  cases across `HLA_EVOKED` and `HLA_IMMEDIATE`, verifying typed MOM supplied and
  returned arguments, retraction identity, target routing, and callback-before-
   grant ordering with a five-epsilon lookahead. The source remains limited to
   the official IEEE C++ API, standard MIM data elements, and the standard library.
The promoted `cpp-tck.service-report-timestamped-attribute-update` scenario and
its contract twin extend that boundary through a time-regulated timestamped
`UpdateAttributeValues`. Their focused installed-package lane passed 4/4 cases
across `HLA_EVOKED` and `HLA_IMMEDIATE` in
`.build\\cpp-tck-timestamped-attribute-report\\timestamped-attribute-service-report.json`,
verifying typed MOM supplied and returned arguments, the optional timestamp,
retraction identity, timestamped reflection metadata, and reflection-before-
grant ordering. The source remains limited to the official IEEE C++ API,
standard MIM data elements, and the standard library.
The promoted `cpp-tck.service-report-timestamped-delete-object-instance`
scenario and its contract twin extend that boundary through a time-regulated
timestamped `DeleteObjectInstance`. Their focused installed-package lane passed
4/4 cases across `HLA_EVOKED` and `HLA_IMMEDIATE` in
`.build\\cpp-tck-timestamped-delete-service-report\\timestamped-delete-service-report.json`,
verifying typed MOM supplied and returned arguments, the optional timestamp,
retraction identity, timestamped removal metadata, and removal-before-grant
ordering. The source remains limited to the official IEEE C++ API, standard MIM
data elements, and the standard library.
The promoted `cpp-tck.service-report-timestamped-interaction` scenario verifies
the successful standard MOM report for a timestamped `SendInteraction` call and
independently checks constrained delivery, logical-time grant ordering,
payload/tag/time/order/transport metadata, and the usable retraction handle
using only the adapter-supplied MIM, ordinary FOM, and logical-time
implementation.
The promoted `cpp-tck.service-report-attribute-update-failure` scenario drives
unknown-object and undefined-attribute inputs through the same standard API. It
verifies typed failure reports, exception names, serial progression, and
suppression of ordinary attribute reflection in both callback models.
The promoted `cpp-tck.service-report-timestamped-attribute-update-failure`
scenario extends that matrix through the standard timestamped
`UpdateAttributeValues` overload. It verifies the optional timestamp report
argument, invalid-logical-time lookahead rejection, serial progression, and
suppression of ordinary attribute reflection in both callback models.
The promoted `cpp-tck.service-report-timestamped-interaction-failure` scenario
extends the same report contract through timestamped `SendInteraction`. It
verifies invalid interaction-class, parameter, and logical-time failures, the
optional timestamp report argument, serial progression, and suppression of the
ordinary application callback in both callback models.
The promoted `cpp-tck.service-report-timestamped-delete-object-instance-failure`
scenario applies the same standard MOM contract to timestamped
`DeleteObjectInstance`. It verifies unknown-object and invalid-logical-time
failures, the optional timestamp report argument, serial progression, and
suppression of ordinary removal callbacks in both callback models.
The promoted `cpp-tck.service-report-interaction-failure` scenario drives
invalid interaction-class, parameter, and unpublished-class inputs through the
same standard API. It verifies typed failure reports, exception names, serial
progression, and suppression of the ordinary application callback in both
callback models.
The promoted `cpp-tck.service-report-regional-interaction` scenario extends
that public MOM interaction route to standard `SendInteractionWithRegions`.
It uses only adapter-supplied DDM dimensions/FOM and MIM, verifies the
successful regional service report in both callback models, and independently
checks overlap-qualified application delivery, payload/tag/producer metadata,
and the conveyed source `RegionHandleSet`.
The promoted `cpp-tck.service-report-regional-interaction-subscription`
scenario applies the same standard MOM route to
`SubscribeInteractionClassWithRegions` and
`UnsubscribeInteractionClassWithRegions`. It verifies the service type,
passive-subscription indicator, exact typed association arguments for active
and passive declarations, null returned argument, exception, serial
progression, and the absence of an application callback in both callback
models.
The promoted `cpp-tck.service-report-regional-interaction-contract` and
`cpp-tck.service-report-regional-interaction-subscription-contract` runners
expose those successful regional service-report routes as independently
selectable pure standard C++ contracts. The focused four-scenario lane passed
8/8 callback-model cases; provider, MIM, DDM FOM, dimensions, endpoint, and
callback configuration remain adapter inputs.
The promoted `cpp-tck.service-report-object-attribute-declaration` scenario and
its contract twin translate the public ordinary declaration service-report
matrix: five invalid-handle calls followed by subscribe, attribute-set
unsubscribe, and whole-class unsubscribe success cases. Their focused
installed-package lane passed 4/4 callback-model cases; the ordinary FOM,
standard MIM, provider, endpoint, and callback configuration remain adapter
inputs. The direct §11.5.1 mappings cover only the tested Table 5
statements/rows: page-292-l93-30 (argument-list count and records),
page-292-l99-32 (unused optional argument as `Null`, paired with the Federate
Save Begun empty-list scenario), page-292-l114-37 (`HLAreturnedArgument` is
`Null` for these no-return services), page-295-r005 (`AttributeHandleSet` as
an array of handles), and page-295-r006 (`AttributeHandleValueMap` as a
handle-to-binary pair list with a base64 value). The broader page-292-l117
encoding preamble and other Table 5 rows remain unmapped; this is not
whole-subsection coverage. The current MinGW primary/contract matrix passed
12/12 across both callback models; JSON/JUnit evidence is under
`out/mgw/cpp-tck-tce-stored-tso-verification-mingw-20261020/service-report-argument-list-encodings-current-source.*`.
The catalog-wide recheck reproduced 20 failures in five pre-existing
scenario families, independently of this four-case slice, so it is not recorded
as a new green aggregate.
The promoted `cpp-tck.service-report-directed-interaction-declaration` scenario
and its contract twin translate the corresponding public directed declaration
matrix: invalid object and interaction handles for subscription and
unsubscription, followed by selective subscription, selective unsubscribe, and
whole-class unsubscribe. Their focused installed-package lane passed 4/4
callback-model cases; the ordinary adapter-supplied FOM already declares the
directed interaction, so no provider-specific fixture or portable-source header
is involved.
The promoted `cpp-tck.service-report-directed-interaction-publication` scenario
and its contract twin cover the matching publication matrix: invalid object and
interaction handles, successful selective publication, selective unpublication,
and whole-class unpublication. Their focused installed-package lane passed 8/8
callback-model cases together with the declaration slice, using only the
adapter-supplied ordinary FOM and standard MIM.
The promoted `cpp-tck.service-report-interaction-publication` and
`cpp-tck.service-report-interaction-subscription` scenarios, together with their
contract twins, cover the ordinary interaction-class publication and subscription
declaration reports. Their focused installed-package lane passed 8/8 callback-
model cases across `HLA_EVOKED` and `HLA_IMMEDIATE`, including invalid-handle
failures, successful services, typed Null returns, serial progression, and the
standard passive-subscription indicator. The source uses only official IEEE C++
API headers and the standard library; provider, FOM, MIM, endpoint, and callback
configuration remain adapter inputs.
The promoted `cpp-tck.federation-mom-save-conditionals-contract` and
`cpp-tck.joined-federate-mom-federate-state-save-restore-contract` runners
likewise expose the save/restore MOM routes as independently selectable pure
standard C++ contracts. Their focused four-scenario lane passed 8/8
callback-model cases; the catalog-wide aggregate passed 666/666 CTest cases
plus 666 direct passes with only the two expected connection-loss skips.
The ownership contract-twin lane passed 8/8 callback-model cases in
`.build\\cpp-tck-all\\verified-evidence-standard-ownership-cancellation-continuation.json`.
The promoted timed regular-candidate contract twin passed 4/4 callback-model
cases in its focused lane. The timed confirmation-cancellation contract twin
also passed 4/4 callback-model cases, and the timed pre-delivery cancellation
contract twin passed 4/4. Evoked mode retains each full cancellation route;
immediate mode verifies the standard unavailable cancellation-window boundary
and synchronous ordinary ownership handoff after queued delivery.
The promoted `cpp-tck.service-report-regional-interaction-failure` scenario
drives invalid interaction-class, parameter, and region inputs through the same
standard API. It verifies typed failure reports, exception names, serial
progression, and suppression of the regional application callback in both
callback models.
The promoted `cpp-tck.service-report-request-attribute-value-update` scenario
verifies the same standard report contract for a successful
`RequestAttributeValueUpdate` call and independently checks the standard
`provideAttributeValueUpdate` callback, using only the adapter-supplied MIM and
ordinary FOM. It exercises both standard overloads—the known-object overload
and the object-class overload—then checks independent MOM reports, serial
progression, and preservation of the object/class, attribute set, and request
tag in each provider callback.
The promoted `cpp-tck.service-report-reserve-object-instance-name` scenario
verifies the standard report contract for a successful
`ReserveObjectInstanceName` invocation and independently checks the standard
`objectInstanceNameReservationSucceeded` callback, using only the
adapter-supplied MIM and ordinary FOM.
The promoted `cpp-tck.service-report-release-object-instance-name` scenario
verifies the same standard report contract for a successful
`ReleaseObjectInstanceName` invocation after a standard reservation-success
callback, again using only the adapter-supplied MIM and ordinary FOM.
The promoted `cpp-tck.service-report-release-multiple-object-instance-names`
scenario verifies the same standard report contract for a successful
`ReleaseMultipleObjectInstanceNames` invocation after a standard
multiple-reservation-success callback, using only the adapter-supplied MIM and
ordinary FOM.
The promoted `cpp-tck.service-report-register-object-instance` scenario verifies
the same standard report contract for a successful ordinary
`RegisterObjectInstance` call and independently checks the matching discovery
callback, using only the adapter-supplied standard MIM and ordinary FOM.
The timestamped companion verifies that report delivery remains receive-order
while the ordinary interaction follows timestamped delivery, retraction, and
grant ordering.

The promoted `cpp-tck.service-report-local-delete-object-instance` scenario
verifies the standard MOM report for a successful `localDeleteObjectInstance`
call. It checks the seven standard report parameters, service identity and
type, reliable transport, success and empty-exception values, serial number,
and callback metadata using only the adapter-supplied standard MIM and the
official API.

The promoted `cpp-tck.service-report-delete-object-instance` scenario applies
the same standard MOM callback contract to a successful ordinary
`deleteObjectInstance` call and independently verifies the normal removal
callback, using only the adapter-supplied MIM and ordinary FOM.

The promoted `cpp-tck.service-report-delete-object-instance-failure` scenario
extends that contract to invalid and stale ordinary deletion calls. It verifies
the standard failure indicator, `ObjectInstanceNotKnown` exception text,
returned-argument encoding, serial progression around the successful deletion,
and the normal removal callback, using only the adapter-supplied MIM and
ordinary FOM.

The promoted `cpp-tck.service-report-local-delete-object-instance-failure`
scenario applies the same standard MOM failure contract to
`localDeleteObjectInstance`. It verifies unknown and stale handle failures
around a successful local deletion, the standard supplied and returned
argument encodings, exception text, serial progression, and ordinary object
discovery using only the adapter-supplied MIM and FOM.

The promoted `cpp-tck.service-report-interaction-failure-contract`,
`cpp-tck.service-report-attribute-update-failure-contract`, and
`cpp-tck.service-report-regional-interaction-failure-contract` runners expose
the ordinary MOM failure routes as independently selectable pure standard C++
contracts. They retain the standard typed report, exception, serial, and
application-callback assertions while taking MIM, FOM, DDM, endpoint, and
callback configuration from the adapter.

The timestamped failure-contract runners extend the same pure boundary to
timestamped `UpdateAttributeValues`, `SendInteraction`, and
`DeleteObjectInstance`. They take the logical-time implementation from the
adapter and preserve optional timestamp, exception, serial, and callback-
suppression assertions without adding provider-specific dependencies.

The promoted `cpp-tck.service-report-timestamped-interaction-contract` runner
exposes the successful timestamped interaction MOM route as an independently
selectable pure standard C++ contract. It retains the typed report,
timestamped-delivery, logical-time-grant, payload, retraction, and callback
assertions while taking MIM, FOM, endpoint, callback, and logical-time
configuration from the adapter.

The promoted `cpp-tck.service-report-request-attribute-value-update-contract`,
`cpp-tck.service-report-release-multiple-object-instance-names-contract`,
`cpp-tck.service-report-release-object-instance-name-contract`, and
`cpp-tck.service-report-reserve-object-instance-name-contract` runners expose
the remaining ordinary MOM success routes as independently selectable pure
standard C++ contracts. They retain the typed report, serial, and provider-
callback assertions while taking MIM, FOM, endpoint, and callback configuration
from the adapter.

The promoted `cpp-tck.service-report-local-delete-object-instance-contract`,
`cpp-tck.service-report-local-delete-object-instance-failure-contract`, and
`cpp-tck.service-report-delete-object-instance-failure-contract` runners expose
ordinary and local object-deletion MOM success/failure routes as independently
selectable pure standard C++ contracts. They retain typed report, exception,
serial, returned-argument, and cleanup assertions while taking MIM, FOM,
endpoint, and callback configuration from the adapter.

The promoted `cpp-tck.attribute-value-update-request-baseline` scenario isolates
the ordinary object-instance Request Attribute Value Update overload. It verifies
that a known registered object solicits exactly the current owner’s attributes,
preserves the request tag, and does not echo requester-owned or unowned attributes.
The promoted `cpp-tck.object-class-attribute-value-update-request-baseline`
scenario separately expands the class overload across two concrete subclass
instances, verifies one callback per current owner with inherited-attribute
filtering, and checks requester-owned suppression. Both scenarios use only the
official API and adapter-supplied ordinary/rich FOM inputs.

The promoted `cpp-tck.attribute-value-update-response` scenario completes the
ordinary attribute-value request/response route. It verifies provider callback
object, attribute-set, and request-tag metadata, confirms that no reflection
arrives before the provider responds, and checks the returned value, response
tag, reliable transport, producer identity, and empty region metadata through
the official API and adapter-supplied ordinary FOM.

The promoted `cpp-tck.attribute-value-update-request-multi-requester` scenario
extends that route to two active requesters. It preserves their independent
request tags in separate provider callbacks, verifies that the provider
callback does not loop back to either requester, and checks that the ordinary
response reaches both subscribers with standard value, tag, producer,
transportation, and no-region metadata. Its corresponding
`cpp-tck.attribute-value-update-request-multi-requester-contract` runner
exposes the same boundary as an independently selectable pure standard C++
contract while taking provider, FOM, endpoint, and callback configuration from
the adapter.

The corresponding `cpp-tck.attribute-value-update-request-baseline-contract`,
`cpp-tck.object-class-attribute-value-update-request-baseline-contract`, and
`cpp-tck.attribute-value-update-response-contract` runners expose those three
ordinary request/response boundaries as independently selectable pure standard
C++ contracts while taking provider, FOM, endpoint, and callback configuration
from the adapter.

The promoted `cpp-tck.regional-attribute-value-update-response-recheck` scenario
extends that route through standard DDM. It requests a response while the
subscriber overlaps the registered object, moves the committed subscriber
region out of overlap before the provider responds, and verifies that the
response is suppressed. After restoring overlap, a fresh request proves the
value, tag, reliable transport, and producer metadata through only the official
`RTIambassador`/`FederateAmbassador` API and adapter-supplied DDM FOM.

The promoted `cpp-tck.regional-attribute-update-callback-ddm-recheck` scenario
and its pure contract twin cover direct ordinary regional Update/Reflect
eligibility at callback delivery after a committed subscription-region mutation.
They verify evoked queued-callback suppression, immediate-delivery boundaries,
restored-overlap delivery, source-region designators, and value/tag/producer/
transportation metadata. The focused lane passed 4/4 callback-model cases; the
candidate-inclusive catalog gate passed all 818 CTest cases and recorded 816
direct passes plus the two expected adapter-managed connection-loss skips. The
source uses only official IEEE C++ headers and the standard library, with
provider, dimensional FOM, endpoint, callback, and logical-time configuration
supplied by the adapter.

The promoted `cpp-tck.object-attribute-subscription-lifecycle` scenario
verifies the same passive/active/downgrade/unsubscribe lifecycle for ordinary
object attributes: passive declarations suppress discovery and reflection,
activation discovers the existing object and reflects its pre-subscription
values filtered to the active subscribed set, discovers a later object
registered while passive, and keeps later multi-attribute updates filtered.
Downgrade suppresses later updates, reactivation restores reflection, and
unsubscribe removes delivery. It uses only the adapter-supplied ordinary FOM
and standard object callbacks.

The promoted `cpp-tck.object-publication-registration-fence` scenario verifies
that whole-class `unpublishObjectClass` removes the standard registration
fence: registration fails with `ObjectClassNotPublished`, republishing restores
registration, and the subscriber receives discovery with stable object/class/
name lookups. It uses only the adapter-supplied ordinary FOM and standard
object-management callbacks.

The promoted `cpp-tck.object-publication-registration-fence-contract` runner
exposes that same publication and registration boundary as an independently
selectable pure standard C++ contract. It uses only official API headers and
the standard library while taking provider, FOM, endpoint, and callback
configuration from the adapter.

The promoted `cpp-tck.interaction-publication-send-fence` scenario verifies
that whole-class `unpublishInteractionClass` fences `sendInteraction` with
`InteractionClassNotPublished`, while republication restores ordinary parameter
delivery, producer identity, tag, and transportation metadata. It uses only the
adapter-supplied ordinary FOM and standard interaction callbacks.

The promoted `cpp-tck.interaction-publication-send-fence-contract` runner
exposes that publication boundary as an independently selectable pure standard
C++ contract. It uses only official API headers and the standard library while
taking provider, FOM, endpoint, and callback configuration from the adapter.

The promoted `cpp-tck.directed-interaction-publication-send-fence` scenario
verifies the corresponding directed boundary. Whole-class directed
unpublication makes `sendDirectedInteraction` fail with
`InteractionClassNotPublished`; republication restores targeted parameter
delivery, target identity, producer identity, tag, and transportation
metadata. It uses only the adapter-supplied ordinary FOM and standard
directed-interaction/object-management callbacks.

The promoted `cpp-tck.directed-interaction-publication-send-fence-contract`
runner exposes that targeted publication boundary as an independently
selectable pure standard C++ contract. It uses only official API headers and
the standard library while taking provider, FOM, endpoint, and callback
configuration from the adapter.

The promoted `cpp-tck.directed-interaction-target-lifecycle` scenario verifies
targeted delivery across universal subscription, callback-model subscription
removal and restoration, source publication removal and restoration, and target
deletion/removal cleanup. The promoted
`cpp-tck.directed-interaction-target-lifecycle-contract` runner exposes that
same target lifecycle as an independently selectable pure standard C++ contract
with provider, FOM, endpoint, and callback configuration supplied by the
adapter.

The promoted `cpp-tck.directed-interaction-multi-recipient-fifo` scenario sends
two ordinary directed interactions to one registered target and verifies that
two active universal subscribers receive both in producer order with stable
target, parameter, tag, producer, and transportation metadata; the sender
receives no loopback. The corresponding
`cpp-tck.directed-interaction-multi-recipient-fifo-contract` runner exposes the
same fan-out behavior as an independently selectable pure standard C++ contract
using only adapter-supplied provider, FOM, endpoint, and callback configuration.

The promoted `cpp-tck.directed-interaction-mixed-subscription-fanout` scenario
combines one by-ownership subscriber, two universal subscribers, and one
unsubscribed observer. It verifies ordered metadata-preserving delivery for a
shared target and confirms that a second target reaches only the universal
subscribers. Its corresponding contract runner remains limited to official API
headers, the standard library, and adapter-supplied provider/FOM/endpoint/
callback configuration.

The promoted `cpp-tck.directed-interaction-subscription-kind-contract`
runner exposes the by-ownership and universal directed-interaction
subscription boundary as an independently selectable pure standard C++
contract. It uses only official API headers and the standard library while
taking provider, FOM, endpoint, and callback configuration from the adapter.

The promoted `cpp-tck.joined-federate-mom-object-instances-that-can-be-deleted-report`
scenario exercises the standard joined-federate MOM request/report route for
`HLArequestObjectInstancesThatCanBeDeleted` and
`HLAreportObjectInstancesThatCanBeDeleted`. It registers two adapter-supplied
objects, verifies the public standard `HLAobjectClassBasedCounts` decoding at
two, one, and zero deletable instances, and checks reliable report metadata and
ordinary deletion cleanup under both callback models. Its contract twin uses
only official `RTIambassador`/`FederateAmbassador` APIs, standard MIM names and
data elements, the C++ standard library, and adapter-supplied provider, FOM,
endpoint, callback, and logical-time configuration.

The promoted `cpp-tck.joined-federate-mom-object-instances-updated-report`
scenario requests the standard update-responsibility report for a subject that
updates two adapter-supplied object instances, repeating one instance's update.
It decodes the standard `HLAobjectClassBasedCounts` fixed records through public
standard APIs and verifies that the result is one class entry with a count of
two—not three update invocations. The adapter's selected attribute is declared
as standard `HLAbyte`, matching the portable P0 FOM. Combined candidate and
separate fresh verified installed-package builds of both MOM count pairs passed
8/8 CTest cases across evoked and immediate callback models. Direct results are
in
`.build/cpp-tck-joined-federate-mom-object-count-reports-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-joined-federate-mom-object-count-reports-verified-20260927/verified-results.json`
(with matching JUnit XML files).

The promoted `cpp-tck.joined-federate-mom-object-instances-reflected-report`
scenario uses three joined federates: a subject registers two instances and
sends three receive-order updates, one target actively subscribes and receives
all three reflect callbacks, and a distinct requester addresses that target
through the standard `HLAfederate` request parameter. The requester decodes
`HLAobjectClassBasedCounts` with public APIs and verifies one reliable class
entry for two distinct instances despite the repeated reflection. The
adapter-selected attribute is standard `HLAbyte`; no region APIs are used.
The combined candidate and separate installed-package verification builds each
passed 8/8 CTest cases across evoked and immediate callback models. Direct
results are in
`.build/cpp-tck-joined-federate-mom-object-count-reports-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-joined-federate-mom-object-count-reports-verified-20260927/verified-results.json`
(with matching JUnit XML files).

The promoted `cpp-tck.joined-federate-mom-object-instances-reflected-timestamped-report`
checks the pinned MIM rule that counts instances for which the target has had a
Reflect Attribute Values invocation, with no exclusion for timestamp order. A
subject sends three timestamped updates—two for one object and one for another—
to a time-constrained target; the target validates each callback and its
delivery-before-grant ordering. A distinct requester queries that target and
the test expects one reliable class-count record for two distinct instances.

The promoted `cpp-tck.joined-federate-mom-object-instances-updated-timestamped-report`
extends the updated-object MOM report through standard timestamped delivery. A
subject registers two objects, sends a timestamped update for each, and the
constrained observer validates both `reflectAttributeValues` records, including
logical time and retraction metadata. A third federate requests the standard
`HLAreportObjectInstancesUpdated`; the test decodes the MIM's class-based counts
with public standard APIs and expects two distinct updated instances. A fresh
candidate build passed 4/4 focused CTest cases across evoked and immediate
callbacks; an independent fresh installed-package build passed 28/28 cases for
the updated/reflected MOM regression family. Candidate and verification evidence
is in
`.build/cpp-tck-mom-updated-tso-candidate-20260927-a/candidate-results.json`
and
`.build/cpp-tck-mom-updated-tso-verified-20260927-b/verified-candidate-only-results.json`;
both scenario-isolated evidence checks passed.

The promoted `cpp-tck.joined-federate-mom-updated-object-count-periodic` pair
checks direct and `HLAsetTiming`-periodic values for
`HLAobjectInstancesRegistered`, `HLAobjectInstancesUpdated`, and
`HLAupdatesSent`. It samples the counts before and after two registrations,
repeated updates to one object, and an update to a second object; the final
snapshot is 2 registered objects, 2 distinct updated objects, and 3 update
invocations. Two fresh installed-package builds passed the focused 4/4 CTest
matrix under evoked and immediate callbacks, and direct evidence passed for both
callback models.

The promoted `cpp-tck.joined-federate-mom-discovered-object-count-periodic`
pair checks direct count deltas for two application object discoveries and a
third discovery after the receiver locally deletes and then rediscovers the
first object. It also verifies the standard `HLAsetTiming` periodic report and
MOM reflection metadata. The direct baseline is sampled after joined-federate
MOM discovery setup, avoiding an assumption about whether the provider includes
those setup discoveries. Two fresh installed-package consumer builds each
passed the focused 4/4 CTest matrix under evoked and immediate callbacks; direct
evidence also passed for both scenarios and callback models in each build.

The promoted `cpp-tck.joined-federate-mom-deleted-object-count-periodic` pair
checks direct `HLAobjectInstancesDeleted` count deltas after two successful
Delete Object Instance calls and its final `HLAsetTiming` periodic value. Each
deletion is correlated with an ordinary removal callback at a second federate;
the initial count is treated as a baseline rather than assuming provider-
specific setup accounting. Two fresh installed-package consumer builds each
passed the focused 4/4 CTest matrix under evoked and immediate callbacks, and
direct evidence passed for both scenarios and callback models in each build.

The promoted `cpp-tck.joined-federate-mom-deletable-object-count` scenario
exercises the standard joined-federate MOM
`HLAobjectInstancesThatCanBeDeleted` attribute through
`requestAttributeValueUpdate`. It verifies typed reliable reflections for
zero, one, and two live objects, then one and zero after ordinary deletion.
At the two-object state it sends the standard `HLAsetTiming` interaction for
the represented owner and verifies the periodic MOM reflection preserves the
count before disabling the period.
Its contract twin uses only official `RTIambassador`/`FederateAmbassador`
APIs, standard MIM names and data elements, the C++ standard library, and
adapter-supplied provider, FOM, endpoint, callback, and logical-time
configuration.

The promoted `cpp-tck.receive-order-attribute-update` scenario exercises the
ordinary public attribute-update path with two consecutive updates from an
adapter-supplied publisher to an active subscriber. It verifies FIFO reflection
ordering, object/attribute/value/tag/producer/transportation metadata, no
publisher loopback, and standard cleanup in both callback models. Its contract
twin uses only official `RTIambassador`/`FederateAmbassador` APIs and the
standard library; provider, FOM, endpoint, and callback configuration remain
adapter inputs.

The promoted `cpp-tck.receive-order-interaction` scenario exercises the
ordinary public interaction path with two consecutive sends from an
adapter-supplied publisher to an active subscriber. It verifies FIFO delivery,
class/parameter/value/tag/producer/transportation metadata, no sender
loopback, and standard cleanup in both callback models. Its contract twin uses
only official `RTIambassador`/`FederateAmbassador` APIs and the standard
library; provider, FOM, endpoint, and callback configuration remain adapter
inputs.

The promoted `cpp-tck.receive-order-object-removal` scenario exercises the
ordinary public object-removal path after adapter-supplied registration and
discovery. It verifies the removed object identity, removal tag, producer
metadata, no publisher loopback, and standard cleanup in both callback models.
Its contract twin uses only official `RTIambassador`/`FederateAmbassador` APIs
and the standard library; provider, FOM, endpoint, and callback configuration
remain adapter inputs.

The adapter also registers each selected catalog scenario as a separate CTest
for each selected callback model. The Python runner invokes that matrix with
`ctest -L \"^portable-cpp-tck$\"`; the scenario-set choice belongs to the
adapter, while the portable executable and source do not know how a provider
was selected.

The current Java parity audit covers 17 Java scenario IDs directly and maps
`java-tck.synchronization` to the promoted synchronization-point extension.
The Java catalog still marks DDM, MOM, and save/restore as unsupported, so
those three IDs remain out of the cross-language run set until their Java
capabilities are defined.

In the catalog, `promotion=promoted` is the verified baseline gate;
`default_status` separately describes availability: `run` needs no optional
adapter capability, `adapter-required` is a later extension, and `unsupported`
is never added to the matrix. This keeps promotion order visible without
changing the reusable test source.

The JSON and JUnit outputs are suitable for CI artifact collection. Skipped
time-management or connection-loss cases are explicit in both formats and do
not masquerade as passes.
The same case also instantiates every one of the 109 official derived HLA
exception classes and verifies its standard message/name, copy and assignment,
polymorphic-base, and stream behavior.
It also instantiates the official `NullFederateAmbassador` and invokes every
standard callback overload once, covering the callback contract without a provider
or FOM dependency.
The standard `Authorizer` and `AuthorizerFactory` extension interfaces are
exercised through local implementations and `AuthorizationResult` dispatch, without
loading a provider authorizer library.
The official `EncoderException` contract and abstract `DataElement` clone,
same-type, encoding, boundary, hash, and decode operations are also exercised
with a local standard-library-only element.
The abstract `LogicalTime`, `LogicalTimeInterval`, and `LogicalTimeFactory`
interfaces are likewise exercised through local implementations, including
boundary values, arithmetic, comparisons, difference, both encoding overloads,
both decoding overloads, diagnostics, and standard error boundaries.
The same standard-value inventory checks `VariableLengthData` empty construction,
copy independence, borrowed storage, custom-deleter adoption, and the default
array-deleter `takeDataPointer` overload without provider or FOM dependencies.
The promoted `cpp-tck.variable-length-data-contract` runner exposes that value
contract as an independently selectable, provider- and FOM-independent slice.
The promoted `cpp-tck.logical-time-contract` runner similarly exposes the
concrete standard logical-time value and factory contract as an independently
selectable, provider- and FOM-independent slice; RTI time-role and
time-advance behavior remains in `java-tck.logical-time-factory` and
`java-tck.time-advance`.
The promoted `cpp-tck.exception-hierarchy-contract` runner exposes the complete
official C++ exception hierarchy as an independently selectable,
provider- and FOM-independent slice; its cross-language parity anchor is
`java-tck.overloads-and-exceptions`.
The promoted `cpp-tck.enum-contract` runner exposes the official C++
enumeration families as an independently selectable, provider- and
FOM-independent slice; its parity anchor is
`java-tck.api-surface-inventory`.
The promoted `cpp-tck.handle-and-collection-contract` runner exposes the
official C++ handle, range, map, set, pair-vector, and federation/restore-vector
value contract as an independently selectable, provider- and FOM-independent
slice; its parity anchor is `java-tck.api-surface-inventory`.
The promoted `cpp-tck.configuration-and-authorization-contract` runner
exposes the official C++ configuration, federation-record, credential,
authorization, and `Authorizer`/`AuthorizerFactory` contract as an independently
selectable, provider- and FOM-independent slice.
The promoted `cpp-tck.authorizer-factory-factory-contract` runner exposes the
official C++ `HLAauthorizerFactoryFactory` selection, naming, creation, and
unsupported-name contract as an independently selectable, provider- and
FOM-independent slice.
The promoted `cpp-tck.runtime-identity-contract` runner exposes the official
C++ `rtiName()`/`rtiVersion()` callability, non-empty-value, and process-stability
contract as an independently selectable, provider-neutral slice.
The promoted `cpp-tck.rti-ambassador-factory-contract` runner exposes the
official C++ `RTIambassadorFactory` construction and repeatable ambassador
creation contract as an independently selectable, provider- and FOM-independent
slice.
The promoted `cpp-tck.logical-time-factory-factory-contract` runner exposes the
official logical-time factory-factory default and integer selection, reference-
factory forwarding, unknown-name rejection, and initial-value construction as an
independently selectable, provider- and FOM-independent slice.
The promoted `cpp-tck.logical-time-data-elements-contract` runner exposes the
standard `HLAlogicalTime` and `HLAlogicalTimeInterval` DataElement wrapper
round-trip, nested-buffer, clone/copy, type-compatibility, boundary, and
truncation contract as an independently selectable adapter-backed slice.
The promoted `cpp-tck.connection-callback-contract` runner exposes the standard
connection and callback-control surface as an independently selectable,
adapter-backed slice.
The promoted `cpp-tck.federation-lifecycle-contract` runner exposes the standard
federation create/join/resign/destroy, automatic-resign directive, federation and
member report, federate lookup, and missing-federation boundary surface as an
independently selectable adapter-backed slice.
The promoted `cpp-tck.declaration-management-contract`,
`cpp-tck.object-management-contract`, `cpp-tck.attribute-interaction-contract`,
and `cpp-tck.directed-interaction-contract` runners expose the standard P0
declaration, ordinary object, ordinary delivery, and directed-interaction
surfaces as independently selectable adapter-backed slices.
The promoted `cpp-tck.null-federate-ambassador-contract` runner exposes the
official C++ `NullFederateAmbassador` callback and overload contract as an
independently selectable, provider- and FOM-independent slice.
The promoted `cpp-tck.data-element-contract` runner exposes the official
C++ `DataElement` base clone, type, encoding, boundary, hash, and decode
contract as an independently selectable, provider- and FOM-independent
slice.
The promoted `cpp-tck.basic-data-elements-contract` runner exposes the scalar
basic-data-element wire and validation contract as an independently selectable,
provider- and FOM-independent slice; composite record, array, and variant-record
coverage is separately exposed by `cpp-tck.composite-data-elements-contract`
and retained in `java-tck.encoder-round-trip` for cross-language parity.
The promoted `cpp-tck.composite-data-elements-contract` runner exposes the
composite array, record, and variant-record wire and validation contract as an
independently selectable, provider- and FOM-independent slice.

The promoted `cpp-tck.support-switch-setter-lifecycle-boundaries` scenario and
contract twin exercise all eight writable standard support-switch setters,
using observed getter values while joined and checking the declared membership
and connection exceptions after resignation and disconnect. No provider
defaults are assumed; the adapter avoids service-report subscriptions for the
Set Service Reporting call. Candidate and verified CTest runs each passed 4/4
across evoked and immediate callback models, and the installed-package JSON and
JUnit evidence is in
`.build/cpp-tck-support-switch-setters-verified/`. At that checkpoint the catalog had 800
scenario IDs (798 promoted, 2 candidates). API-surface and Java-parity audits
remain valid; the two remaining candidate IDs are the federate-lost report
scenario and its contract twin.

The promoted `cpp-tck.automatic-resign-directive-enum-values` scenario and
contract twin round-trip all six `ResignAction` enumerators and verify
`InvalidResignAction` for the next value. They restore `NO_ACTION` before
resignation and do not test object or ownership cleanup. Candidate and verified
CTest runs each passed 4/4 across evoked and immediate callback models; direct
installed-package JSON/JUnit evidence is in
`.build/cpp-tck-automatic-resign-values-verified/`. At that checkpoint, the catalog had 802
scenario IDs (800 promoted, 2 candidates).

The promoted `cpp-tck.advisory-switch-value-round-trips` scenario and contract
twin toggle each of the four core relevance/scope advisory switches from its
observed value, verify the changed value, and restore it. They generate no
object, interaction, or region traffic. Candidate and verified CTest runs each
passed 4/4 across evoked and immediate callback models; installed-package
JSON/JUnit evidence is in
`.build/cpp-tck-advisory-switch-values-verified/`. At that checkpoint, the catalog had 804
scenario IDs (802 promoted, 2 candidates).

The promoted `cpp-tck.duplicate-federate-name-join-boundary` scenario and
contract twin verify the standard `FederateNameAlreadyInUse` response for an
active name, followed by a successful join under a distinct name. The scenario
reuses the `java-tck.federation-membership` parity target. Candidate and
verified CTest runs each passed 4/4 across evoked and immediate callback models;
installed-package JSON/JUnit evidence is in
`.build/cpp-tck-duplicate-federate-name-verified/`. At that checkpoint, the catalog had 806
scenario IDs (804 promoted, 2 candidates).

The promoted `cpp-tck.repeated-join-by-member-boundary` scenario and contract
twin require `FederateAlreadyExecutionMember` when one joined ambassador repeats
the named join, then confirm the original membership can resign normally. It
reuses `java-tck.federation-membership`. Candidate and verified CTest runs each
passed 4/4 across evoked and immediate callback models; installed-package
JSON/JUnit evidence is in `.build/cpp-tck-repeated-join-verified/`. At that
checkpoint, the catalog had 808 scenario IDs (806 promoted, 2 candidates).

The promoted `cpp-tck.foreign-federate-name-lookup-boundary` scenario and
contract twin join federates in separate executions, confirm each name resolves
through its own execution, and require `NameNotFound` when the other execution's
name is queried (§10.2). This is a C++ TCK extension with no direct Java parity
target. Candidate and verified installed-package CTest runs each passed 4/4
across evoked and immediate callback models; direct JSON/JUnit evidence is in
`.build/cpp-tck-foreign-federate-name-verified/`. The catalog now has 810
scenario IDs (808 promoted, 2 candidates).

The promoted `cpp-tck.foreign-object-instance-name-lookup-boundary` scenario and
contract twin reserve and register a named object in each of two executions,
confirm each name resolves locally, and require `ObjectInstanceNotKnown` for a
name belonging only to the other execution (§10.7). The standard name-reservation
callback is serviced in both callback models. This is a C++ TCK extension with
no direct Java parity target. Candidate and verified installed-package CTest
runs each passed 4/4; direct JSON/JUnit evidence is in
`.build/cpp-tck-foreign-object-name-verified/`. At that checkpoint, the catalog
had 812 scenario IDs (810 promoted, 2 candidates).

The promoted `cpp-tck.foreign-object-instance-handle-lookup-boundary` scenario
and contract twin register one local object and two objects in another
execution. Selecting a foreign handle unequal to the local handle avoids
assuming handles are globally unique; `getObjectInstanceName` resolves it in
the foreign execution and returns `ObjectInstanceNotKnown` locally (§10.8).
This C++ extension has no direct Java parity target. Candidate and verified
installed-package CTest runs each passed 4/4 across both callback models; direct
JSON/JUnit evidence is in
`.build/cpp-tck-foreign-object-handle-verified/`. The catalog now has 814
scenario IDs (812 promoted, 2 candidates).

The promoted `cpp-tck.local-delete-object-instance-name-lookup-boundary`
scenario and contract twin confirm that a subscriber's `getObjectInstanceName`
returns `ObjectInstanceNotKnown` after that federate locally forgets a discovered
object, while the publishing federate can still resolve it (§6.18 and §10.8).
This C++ extension has no direct Java parity target. Candidate and verified
installed-package CTest runs each passed 4/4 across evoked/immediate callback
models; direct JSON/JUnit evidence is in
`.build/cpp-tck-local-delete-name-candidate/` and
`.build/cpp-tck-local-delete-name-verified/`. The catalog now has 816 scenario
IDs (814 promoted, 2 candidates).

The promoted `cpp-tck.remote-delete-known-object-class-lookup-boundary` scenario
and contract twin wait for the standard `removeObjectInstance` callback after
ordinary remote deletion, then verify `getKnownObjectClassHandle` reports
`ObjectInstanceNotKnown` for the removed handle both to the deleting federate
and the subscriber (§6.16, §6.17, §10.6). This C++
extension has no direct Java parity target. Candidate and verified
installed-package CTest runs each passed 4/4 across evoked/immediate callback
models; direct JSON/JUnit evidence is in
`.build/cpp-tck-remote-delete-class-candidate/` and
`.build/cpp-tck-remote-delete-class-verified/`.

The promoted `cpp-tck.remote-delete-object-instance-name-lookup-boundary`
scenario and contract twin cover the inverse directions left out by the
existing deletion scenario: the deleting federate's `getObjectInstanceHandle`
after delete returns, and the subscriber's `getObjectInstanceName` after its
removal callback, both report `ObjectInstanceNotKnown` (§6.16–6.17, §10.7–10.8).
This C++ extension has no direct Java parity target. Candidate and verified
installed-package CTest runs each passed 4/4 across evoked/immediate callback
models; direct JSON/JUnit evidence is in
`.build/cpp-tck-remote-delete-name-candidate/` and
`.build/cpp-tck-remote-delete-name-verified/`. The catalog now has 820 scenario
IDs (818 promoted, 2 candidates).

The promoted `cpp-tck.resign-delete-object-lookup-boundary` scenario and
contract twin resign the object owner with `DELETE_OBJECTS`, wait until the
surviving federate receives `removeObjectInstance`, and verify that
`getObjectInstanceHandle`, `getObjectInstanceName`, and
`getKnownObjectClassHandle` all report `ObjectInstanceNotKnown` for the removed
object (§4.12, §6.17, §§10.6–10.8). This C++ extension has no direct Java parity
target. Candidate and verified installed-package CTest runs each passed 4/4
across evoked/immediate callback models; direct JSON/JUnit evidence is in
`.build/cpp-tck-resign-delete-lookup-candidate/` and
`.build/cpp-tck-resign-delete-lookup-verified/`. The catalog now has 822
scenario IDs (820 promoted, 2 candidates).

The promoted `cpp-tck.resign-no-action-owned-attributes-rejection-boundary`
scenario and contract twin confirm §4.12's `FederateOwnsAttributes` rejection
when an owner requests `NO_ACTION` while another federate remains joined. The
test also confirms the rejected resignation leaves the object queryable, then
performs a successful `DELETE_OBJECTS` resignation. Keeping a second member in
the federation avoids the separate final-federate rule. No direct Java TCK case
currently covers this exception boundary. Candidate and verified
installed-package CTest runs each passed 4/4 across evoked/immediate callback
models; direct JSON/JUnit evidence is in
`.build/cpp-tck-resign-no-action-two-member-candidate/` and
`.build/cpp-tck-resign-no-action-two-member-verified/`. The catalog has 824
scenario IDs at that checkpoint (822 promoted, 2 candidates).

The promoted `cpp-tck.resign-delete-objects-then-divest-cross-object-effects`
scenario and contract twin exercise `DELETE_OBJECTS_THEN_DIVEST` across distinct
object instances: both surviving subscribers observe removal of the departing
federate's registered object, while the other federate's object remains
queryable and its formerly owned attribute can be acquired. Candidate and
independent installed-package builds each passed 4/4 tests across evoked and
immediate callback models. Direct JSON/JUnit evidence is in
`.build/cpp-tck-resign-delete-then-divest-candidate/` and
`.build/cpp-tck-resign-delete-then-divest-verified/`. This C++ extension has no
direct Java counterpart. The catalog now has 826 scenario IDs (824 promoted,
2 candidates).

The promoted `cpp-tck.resign-unconditionally-divest-attributes-preserves-objects`
scenario and contract twin verify that a member can resign with
`UNCONDITIONALLY_DIVEST_ATTRIBUTES` while owning an attribute on another
member's registered object. The object remains known, no removal callback is
observed, and a surviving federate acquires the released attribute with the
expected callback tag. Candidate and independent installed-package builds each
passed 4/4 tests across evoked and immediate callback models. Direct JSON/JUnit
evidence is in `.build/cpp-tck-resign-unconditional-divest-candidate/` and
`.build/cpp-tck-resign-unconditional-divest-verified/`. The catalog now has 828
scenario IDs (826 promoted, 2 candidates).

The promoted `cpp-tck.resign-cancel-pending-ownership-acquisitions-action`
scenario and contract twin issue a regular ownership request, resign its
requester with `CANCEL_PENDING_OWNERSHIP_ACQUISITIONS`, and then release the
attribute from the original owner. A different joined federate acquires it,
showing the resigned request left no stale acquisition state. Candidate and
independent installed-package builds each passed 4/4 tests across evoked and
immediate callback models. Direct JSON/JUnit evidence is in
`.build/cpp-tck-resign-cancel-pending-acq-candidate/` and
`.build/cpp-tck-resign-cancel-pending-acq-verified/`. The catalog now has 830
scenario IDs (828 promoted, 2 candidates). This C++ extension has no direct
Java counterpart.

The promoted `cpp-tck.resign-cancel-then-delete-then-divest-cross-object-effects`
scenario and contract twin exercise all three effects of the compound action.
The departing member has a pending regular acquisition on the owner's second
object, owns an attribute on the owner's retained object, and has registered a
separate object. Both surviving subscribers observe exactly one removal for
the departing object; both owner objects remain known; a successor acquires
the divested attribute and then acquires the other attribute after its owner
releases it, showing the resigned request left no stale reservation. Candidate
and independent fresh installed-package builds each passed 4/4 tests across
evoked and immediate callback models. Direct JSON/JUnit evidence is in
`.build/cpp-tck-resign-cancel-delete-divest-candidate/corrected-results.json`
and `.build/cpp-tck-resign-cancel-delete-divest-verified/results.json`. This
C++ extension has no direct Java counterpart. The catalog now has 844 scenario
IDs (842 promoted, 2 candidates).

The portable ownership suite now has the isolated positive negotiated-
divestiture slice `cpp-tck.negotiated-divestiture-confirmation-flow` and its
contract twin. They check the acquisition tag on the owner's confirmation
request, retained ownership before confirmation, the owner's confirmation tag
on the successor's acquisition notification, and ownership at both federates
after transfer. The pair maps to the existing Java parity ID
`java-tck.ownership`; provider, FOM, endpoint, and callback configuration remain
adapter inputs. Both the candidate and fresh promoted `verified` installed-
package lanes passed 4/4 cases across evoked and immediate callback models. The
promoted evidence is in
`.build/cpp-tck-negotiated-divestiture-verified/results.json` and
`.build/cpp-tck-negotiated-divestiture-verified/results.xml`.

The ordinary release-denial route is now isolated as
`cpp-tck.attribute-ownership-release-denied` and its contract twin. They check
the requester tag on Request Attribute Ownership Release, the denial tag on
Attribute Ownership Unavailable, and unchanged ownership after the denial. The
pair maps to Java parity ID `java-tck.ownership` and passed both the candidate
and fresh promoted `verified` installed-package lanes (4/4 callback-model
cases). Evidence is in `.build/cpp-tck-release-denied-verified/results.json`
and `.build/cpp-tck-release-denied-verified/results.xml`.

The ordinary one-acquirer Divestiture If Wanted route is now isolated as
`cpp-tck.attribute-ownership-divestiture-if-wanted` and its contract twin. They
check the pending acquisition tag, exact RTI-returned transferred set, the
owner-supplied divestiture tag on the acquisition notification, and ownership
transfer. This parity-linked pair passed both candidate and fresh promoted
`verified` installed-package lanes (4/4 callback-model cases). Evidence is in
`.build/cpp-tck-if-wanted-verified/results.json` and
`.build/cpp-tck-if-wanted-verified/results.xml`.

The ordinary Attribute Ownership Query owner-report path is isolated as
`cpp-tck.attribute-ownership-query-owner-report` and its contract twin. They
check the exact object, queried attribute set, and federate handle delivered by
Inform Attribute Ownership without changing ownership. The pair maps to
`java-tck.ownership` and passed the candidate and fresh promoted `verified`
installed-package lanes (4/4 callback-model cases). Evidence is in
`.build/cpp-tck-query-owner-verified/results.json` and
`.build/cpp-tck-query-owner-verified/results.xml`.

The mixed ownership-query result is isolated as
`cpp-tck.attribute-ownership-query-unowned-result` and its contract twin. With
all FOM names supplied by the adapter, the owner publishes one of two
attributes; the observer's query must return exact owned and not-owned subsets,
must not classify the ordinary unowned attribute as RTI-owned, and must leave
ownership unchanged. This pair also maps to `java-tck.ownership` and passed
candidate and fresh promoted `verified` installed-package lanes (4/4
callback-model cases). Evidence is in
`.build/cpp-tck-query-unowned-verified/results.json` and
`.build/cpp-tck-query-unowned-verified/results.xml`.

The distinct RTI-owned query result is isolated as
`cpp-tck.attribute-ownership-query-rti-owned-result` and its contract twin.
Using only the standard MIM's joined-federate object and adapter-supplied model,
MIM, and logical-time configuration, it verifies the exact
`attributeIsOwnedByRTI` callback and that the attribute is not owned by the
querying federate. This is a C++ extension with no Java counterpart. Candidate
and fresh promoted `verified` installed-package lanes both passed 4/4
callback-model cases; evidence is in
`.build/cpp-tck-query-rti-owned-verified/results.json` and
`.build/cpp-tck-query-rti-owned-verified/results.xml`.

The parity audit reports all 21 Java scenario IDs represented in the portable
C++ catalog. Java ownership's final negotiated-divestiture cancellation is
covered by the promoted `cpp-tck.negotiated-divestiture-cancellation` standard
API scenario, which verifies the transition back to the ordinary release
callback and ownership retention.

The federation-wide Auto Provide MOM setter is now covered by the promoted pair
`cpp-tck.federation-auto-provide-mom-switch` and
`cpp-tck.federation-auto-provide-mom-switch-contract`. The standard-MIM
`HLAsetSwitches` interaction is sent by joined federates to turn the switch off,
on, then off; discovery persists while disabled and exactly one correctly
scoped `provideAttributeValueUpdate` callback arrives while enabled. Candidate
and separate verified builds both passed 4/4 CTest cases across evoked and
immediate callback models. Direct results are in
`.build/cpp-tck-federation-auto-provide-mom-switch-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federation-auto-provide-mom-switch-verified-20260927/verified-results.json`
(with matching JUnit XML files).

The joined-federate Service Reporting switch is covered by the promoted pair
`cpp-tck.federate-service-reporting-mom-switch` and its contract twin. The
standard `HLAsetSwitches` parameter is sent false-to-true-to-false and checked
through the public getter. Candidate and separate verified installed-package
builds both passed 4/4 CTest cases across evoked and immediate callback models;
direct results are in
`.build/cpp-tck-federate-service-reporting-mom-switch-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-service-reporting-mom-switch-verified-20260927/verified-results.json`
(with matching JUnit XML files).

The joined-federate Exception Reporting switch is covered by the promoted pair
`cpp-tck.federate-exception-reporting-mom-switch` and its contract twin. The
standard MIM parameter is sent false-to-true-to-false; the public getter
confirms each transition and three neighboring switch values remain unchanged.
`HLAreportException` delivery is tested separately by
`cpp-tck.federate-exception-report-delivery`. Candidate and separate verified
installed-package builds both passed 4/4 CTest cases across evoked and
immediate callback models. Direct results are in
`.build/cpp-tck-federate-exception-reporting-mom-switch-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-exception-reporting-mom-switch-verified-20260927/verified-results.json`
(with matching JUnit XML files).

Standard `HLAreportException` delivery and Exception Reporting switch gating
are covered by the promoted pair `cpp-tck.federate-exception-report-delivery`
and its contract twin. With the switch at its standard false default, a typed
`NameNotFound` produces no report; enabling the switch through standard
`HLAsetSwitches` yields exactly one reliable RTI-originated report with service
and exception text and the exact joined-federate handle; disabling it suppresses
the next report. Candidate and separate verified installed-package builds both
passed 4/4 CTest cases across evoked and immediate callback models. Direct
results are in
`.build/cpp-tck-federate-exception-report-delivery-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-exception-report-delivery-verified-20260927/verified-results.json`
(with matching JUnit XML files).

Malformed standard MOM parameter reporting is covered by the promoted pair
`cpp-tck.federate-mom-exception-report-delivery` and its contract twin. The test
sends an out-of-range `HLAresignAction` value and an invalid `HLAswitch` value;
each produces one reliable `HLAreportMOMexception`, identifies the fully
qualified `HLAsetSwitches` interaction, and sets `HLAparameterError` true. Both
public switch values remain unchanged. The test does not constrain the
synchronous exception type or the provider-generated exception wording.
Candidate and combined fresh verified installed-package builds passed 4/4 CTest
cases for this pair across evoked and immediate callback models. Direct results are in
`.build/cpp-tck-federate-mom-exception-report-delivery-candidate-2-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-mom-exception-reporting-verified-20260927/verified-results.json`
(with matching JUnit XML files).

The standard Service Reporting precondition is covered by the promoted pair
`cpp-tck.federate-mom-exception-report-service-precondition` and its contract
twin. While subscribed to `HLAreportServiceInvocation`, a well-formed request to
enable Service Reporting produces one reliable `HLAreportMOMexception` with
`HLAparameterError` false and leaves the switch disabled. After removing that
subscription, the same request succeeds and the switch can be restored. The
test does not constrain synchronous exception type or wording. Candidate and
combined fresh verified installed-package builds passed 4/4 CTest cases for
this pair across evoked and immediate callback models. Direct results are in
`.build/cpp-tck-federate-mom-exception-report-service-precondition-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-mom-exception-reporting-verified-20260927/verified-results.json`
(with matching JUnit XML files).

Missing-parameter standard MOM reporting is covered by the promoted pair
`cpp-tck.federate-mom-exception-missing-parameter` and its contract twin. The
test sends `HLArequestSynchronizationPointStatus` without its declared
`HLAsyncPointName`, receives one reliable `HLAreportMOMexception` identifying
the fully qualified request class, verifies `HLAparameterError` is true, and
confirms no synchronization-status response was generated. It does not constrain
synchronous exception type or provider-generated wording. Candidate and fresh
verified installed-package builds passed 4/4 CTest cases across evoked and
immediate callback models. Direct results are in
`.build/cpp-tck-federate-mom-exception-missing-parameter-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-mom-exception-missing-parameter-verified-20260927/verified-results.json`.

Federation-level missing-parameter MOM reporting is covered by the promoted pair
`cpp-tck.federation-mom-exception-missing-fom-module-indicator` and its contract
twin. The test sends `HLArequestFOMmoduleData` without its declared
`HLAFOMmoduleIndicator`, receives one reliable `HLAreportMOMexception` with the
fully qualified request class and `HLAparameterError` true, and confirms no
FOM-module content report was generated. It does not constrain synchronous
exception type or provider-generated wording. Candidate and fresh verified
installed-package builds passed 4/4 CTest cases across evoked and immediate
callback models. Direct results are in
`.build/cpp-tck-federation-mom-exception-missing-fom-module-indicator-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federation-mom-exception-missing-fom-module-indicator-verified-20260927/verified-results.json`.

Federate-scoped FOM-module retrieval is covered by the promoted pair
`cpp-tck.federate-mom-fom-module-content-report` and its contract twin. A subject
federate joins the adapter-supplied additional FOM module; a distinct requester
addresses it through the inherited standard `HLAfederate` parameter and requests
module index 0. The test verifies reliable `HLAreportFOMmoduleData` delivery,
the module indicator, standard FOM XML content, and the target handle if the
report includes that inherited parameter. Candidate and fresh verified
installed-package builds each passed 4/4 CTest cases across evoked and immediate
callback models. Direct results are in
`.build/cpp-tck-federate-mom-fom-module-content-report-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-mom-fom-module-content-report-verified-20260927/verified-results.json`
(with matching JUnit XML files).

The standard object-instance-information query is covered by the promoted pair
`cpp-tck.federate-mom-object-instance-information` and its contract twin. It
checks the requesting federate's owned object, another object it knows but does
not own, and the NULL report after local deletion. The test decodes the MIM's
nested `HLAattributeHandleList` with public RTIambassador handle decoders and
verifies the MIM-required class omission for the NULL response. Candidate and
fresh verified installed-package builds both passed 4/4 CTest cases across
evoked and immediate callback models. Direct results are in
`.build/cpp-tck-federate-mom-object-instance-information-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-mom-object-instance-information-verified-20260927/verified-results.json`
(with matching JUnit XML files).

The federate-level publication query is covered by the promoted pair
`cpp-tck.federate-mom-publication-query` and its contract twin. A distinct
requester asks about a subject that publishes one adapter-selected object
class/attribute and interaction class. The test decodes and checks both ordinary
publication reports, then verifies the standard zero-count/omitted-class/empty-
list response for directed interactions, which the subject did not publish.
It uses no directed-publication service or DDM regions. Candidate and fresh
verified installed-package builds both passed 4/4 CTest cases across evoked and
immediate callback models. Direct results are in
`.build/cpp-tck-federate-mom-publication-query-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-mom-publication-query-verified-20260927/verified-results.json`
(with matching JUnit XML files).

The Send Service Reports to File switch is covered by the promoted pair
`cpp-tck.federate-send-service-reports-to-file-mom-switch` and its contract
twin. The test sets false and true, restores the observed starting value, reads
back the public switch, and confirms neighboring switches stay unchanged while
Service Reporting remains off. It does not claim report routing or file
creation. Candidate and separate verified installed-package builds both passed
4/4 CTest cases across evoked and immediate callback models. Direct results are
in
`.build/cpp-tck-federate-send-service-reports-to-file-mom-switch-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-send-service-reports-to-file-mom-switch-verified-20260927/verified-results.json`
(with matching JUnit XML files).

The Automatic Resign Action MOM switch is covered by the promoted pair
`cpp-tck.federate-automatic-resign-action-mom-switch` and its contract twin.
It sends standard `HLAresignAction` values `NO_ACTION` and `DELETE_OBJECTS`
encoded as `HLAinteger32BE`, verifies each through the public directive getter,
and restores the observed initial value before resignation. It does not test
resignation side effects. Candidate and separate verified installed-package
builds both passed 4/4 CTest cases across evoked and immediate callback models.
Direct results are in
`.build/cpp-tck-federate-automatic-resign-action-mom-switch-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-federate-automatic-resign-action-mom-switch-verified-20260927/verified-results.json`
(with matching JUnit XML files). At that prior checkpoint the catalog contained
874 IDs (872 promoted, 2 candidates).

The promoted `cpp-tck.joined-federate-mom-object-instances-reflected-multi-class-report`
scenario and contract twin extend the class-based report to two adapter-supplied
object classes. A distinct requester verifies the decoded standard MIM report
maps two reflected instances to each class, while repeated updates to one
instance per class do not inflate the counts. The application attributes are
standard `HLAbyte`; the report uses standard MIM data elements and the public
object-class handle decoder. No DDM region services are invoked. Separate fresh
candidate and verification builds each passed all 12 focused CTest cases across
evoked and immediate callback models; direct results are in
`.build/cpp-tck-joined-federate-mom-reflected-multi-class-candidate2-20260927/candidate-results.json`
and
`.build/cpp-tck-joined-federate-mom-reflected-multi-class-verified-20260927/verified-results.json`
(with matching JUnit XML files). Candidate-only direct evidence passed the TCK
evidence validator before promotion.

The promoted `cpp-tck.joined-federate-mom-object-instances-updated-multi-class-report`
scenario and contract twin apply the same two-class mapping to the standard
`HLAreportObjectInstancesUpdated` report. A subject registers two instances per
class, performs six ordinary receive-order updates with repeated updates to one
instance per class, and a subscribed observer confirms all callbacks. A distinct
requester verifies the decoded standard MIM count is exactly two for each
registered class. No DDM region services are called. Separate fresh candidate
and verification builds each passed all 16 focused CTest cases across evoked
and immediate callback models; direct results are in
`.build/cpp-tck-joined-federate-mom-updated-multi-class-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-joined-federate-mom-updated-multi-class-verified-20260927/verified-results.json`
(with matching JUnit XML files). Candidate-only direct evidence passed the TCK
evidence validator before promotion.

Before zero-update response promotion, the catalog contained 878 IDs (876
promoted, 2 candidates).

The promoted `cpp-tck.joined-federate-mom-object-instances-updated-null-report`
scenario and contract twin join a subject with no successful updates and a
distinct requester. The requester receives exactly one reliable standard
`HLAreportObjectInstancesUpdated` and verifies its `HLAobjectInstanceCounts`
parameter is undefined or decodes as an empty standard variable array, matching
the MIM NULL-response shape. Separate fresh candidate and verification builds
each passed all 20 focused CTest cases across evoked and immediate callback
models; direct results are in
`.build/cpp-tck-joined-federate-mom-updated-null-candidate-20260927/candidate-results.json`
and
`.build/cpp-tck-joined-federate-mom-updated-null-verified-20260927/verified-results.json`
(with matching JUnit XML files). Candidate-only evidence passed the TCK
evidence validator before promotion.

The no-reflections response is now promoted as the symmetric NULL-report case.
The subject performs no standard Reflect Attribute Values invocations; the
distinct requester receives exactly one reliable
`HLAreportObjectInstancesReflected` and checks that `HLAobjectInstanceCounts`
is undefined or decodes as an empty standard variable array. Two fresh
installed-package builds each passed all 24 focused CTest cases across evoked
and immediate callback models. Candidate-only evidence is in
`.build/cpp-tck-joined-federate-mom-reflected-null-candidate-20260927/candidate-only-results.json`;
the fresh verification evidence is in
`.build/cpp-tck-joined-federate-mom-reflected-null-verified-20260927/verified-results.json`.
A fresh installed-package consumer build passed 32/32 CTest cases across the
promoted MOM report regression and both timestamped report pairs. Direct
evoked/immediate evidence passed separately for all 14 promoted scenarios and
both candidates; both evidence validators passed.

The promoted `cpp-tck.joined-federate-mom-interactions-received-mim-attribute`
pair checks the initial zero, a direct value of three after three delivered
application interactions, a periodic value of five after two more callbacks,
and the unchanged direct value after periodic reporting is disabled. It maps
the standard MIM attribute at lines 350-359 directly to clause 11.4.1 and uses
only the adapter-backed official C++ API surface. Two independent installed-
package consumer builds each passed all four focused CTest cases, and direct
runs passed for both scenario IDs under both callback models.

The promoted `cpp-tck.joined-federate-mom-interactions-sent-mim-attribute`
pair captures a direct baseline after enabling periodic reporting, then checks
that three accepted ordinary application sends add exactly three and that the
periodic value matches. It maps to the standard MIM entry at lines 362-373 and
clause 11.4.1; DDM accounting is explicitly outside this ordinary-send slice.
Two independent installed-package consumer builds each passed all four
focused CTest cases, with direct runs of both IDs under both callback models.

The promoted `cpp-tck.joined-federate-mom-directed-interactions-received-mim-attribute`
pair checks zero initially, confirms one ordinary callback raises only
`HLAinteractionsReceived`, then checks three and five delivered directed
callbacks in `HLAdirectedInteractionsReceived` alongside total counts four and
six. It maps the two standard MIM attributes to clause 11.4.1 (lines 376-386
and 350-359 respectively), and keeps the P0 directed target free of DDM regions.
Two independent installed-package consumer builds each passed all four focused
CTest cases and direct runs of both IDs under both callback models:
`.build/cpp-tck-directed-received-verify-a-20260927/` and
`.build/cpp-tck-directed-received-verify-b-20260927/`.

The promoted `cpp-tck.joined-federate-mom-directed-interactions-sent-mim-attribute`
pair checks zero initially, confirms one ordinary send increments only
`HLAinteractionsSent`, then checks three and five directed sends in
`HLAdirectedInteractionsSent` alongside total counts four and six. The two MIM
entries map to clause 11.4.1 (lines 389-400 and 362-373); the no-region test
does not claim DDM-related `HLAinteractionsSent` accounting. Two independent
installed-package consumer builds each passed all four focused CTest cases and
direct runs of both IDs under both callback models:
`.build/cpp-tck-directed-sent-verify-a-20260927/` and
`.build/cpp-tck-directed-sent-verify-b-20260927/`.

The promoted `cpp-tck.joined-federate-mom-updates-sent-mim-attribute` pair
checks zero before application updates, three after three successful invocations
(including two updates to the same object), and five after two further updates
under `HLAsetTiming` periodic reporting. Each call is correlated with exactly one
ordinary reflection callback. The standard MIM entry maps to clause 11.4.1
(lines 335-347). Two independent installed-package builds each passed all four
focused CTest cases and direct runs of both IDs under both callback models:
`.build/cpp-tck-updates-sent-verify-a-20260927/` and
`.build/cpp-tck-updates-sent-verify-b-20260927/`.

The promoted `cpp-tck.joined-federate-mom-object-instances-updated-mim-attribute`
pair checks zero before updates, one after two updates to the first object, two
after updating a second object, and three after updating a third object twice.
Its periodic value is observed before any post-update direct query.

The promoted `cpp-tck.joined-federate-mom-object-instances-reflected-mim-attribute`
pair checks one reflection for the first application object, no increment for a
second reflection to that same object, then one increment for each new object.
A separate monitor federate observes the subject's MOM value so MOM
self-reflections cannot contaminate the application reflection count. Both
attributes map to IEEE 1516.1-2025 clause 11.4.1; the MIM entries are at lines
416-428 for `HLAobjectInstancesUpdated` and 430-442 for
`HLAobjectInstancesReflected`. Two independent installed-package verification
builds each passed 20/20 focused CTest cases across the ten scenario IDs and
both callback models, with direct evidence also passing for each ID in both
callback models:
`.build/cpp-tck-object-instances-reflected-candidate-a-20260927/` and
`.build/cpp-tck-object-instances-reflected-candidate-b-20260927/`.

The promoted `cpp-tck.joined-federate-mom-object-instances-deleted-mim-attribute`
pair checks zero before deletion, values one and two after the first two
successful receive-order calls, and an actual periodic value of three after the
third call before any post-traffic direct request. Every delete is paired with
exactly one observer-side removal callback carrying the submitted tag and
publisher handle. The MIM mapping is clause 11.4.1, lines 444-456;
`deleteObjectInstance` maps to clause 6.17, lines 832-847. Two independent
installed-package builds each passed all four focused CTest cases under evoked
and immediate callbacks, and direct evidence passed for both IDs and both
callback models:
`.build/cpp-tck-object-instances-deleted-candidate-a-20260927/` and
`.build/cpp-tck-object-instances-deleted-candidate-b-20260927/`.

The promoted `cpp-tck.joined-federate-mom-object-instances-discovered-mim-attribute`
pair checks the post-join baseline, two distinct object discoveries, and a
third discovery when an observer locally deletes and then becomes eligible to
discover the same object again. Direct values and an actual `HLAsetTiming`
periodic reflection agree at each checked total, including after reporting is
disabled. The scalar maps to IEEE 1516.1-2025 clause 11.4.1, lines 486-500;
`localDeleteObjectInstance` maps to clause 6.18. Both fresh installed-package
candidate builds passed all four focused CTest cases and direct evidence for
both scenarios under both callback models:
`.build/cpp-tck-object-instances-discovered-candidate-a-20260927/` and
`.build/cpp-tck-object-instances-discovered-candidate-b-20260927/`.
After promotion, the seven-pair verified regression passed 28/28 CTest cases
and direct evidence for all 14 IDs under both callback models in each build:
`.build/cpp-tck-object-instances-discovered-candidate-a-20260927/` and
`.build/cpp-tck-object-instances-discovered-candidate-b-20260927/`.

The promoted `cpp-tck.joined-federate-mom-object-instances-removed-mim-attribute`
pair checks a baseline-relative `HLAobjectInstancesRemoved` count after each of
three successful receive-order deletions, requiring exactly one matching
receiver removal callback with the sent tag and publisher handle for each
object. An actual periodic reflection after the third callback reports the
same total, and a direct request after disabling the period preserves it. The
MIM maps to IEEE 1516.1-2025 clause 11.4.1, lines 458-469; deletion maps to
clause 6.17, lines 832-847, and the callback to clause 6.9.3. Timestamped
removal/retraction and service-reporting variants remain separate. Two fresh
installed-package candidate builds each passed 4/4 focused CTest cases and
direct evidence for both scenarios under both callback models:
`.build/cpp-tck-object-instances-removed-candidate-a-20260927/` and
`.build/cpp-tck-object-instances-removed-candidate-b-20260927/`.
After promotion, the combined eight-pair verified regression passed 32/32
CTest cases and direct evidence for all 16 IDs under both callback models in
each build:
`.build/cpp-tck-object-instances-removed-candidate-a-20260927/` and
`.build/cpp-tck-object-instances-removed-candidate-b-20260927/`.

The promoted `cpp-tck.joined-federate-mom-reflections-received-mim-attribute`
pair checks a post-join baseline, then requires `HLAreflectionsReceived` to
advance once after each of three receive-order Reflect Attribute Values
callbacks. Two updates target the same object to distinguish callback
invocations from distinct object instances. Direct values and the final actual
`HLAsetTiming` periodic reflection agree, and the direct count is unchanged
after periodic reporting is disabled. The standard MIM (IEEE 1516.2-2025)
maps to clause 11.4.1, lines 320-331; the IEEE 1516.1-2025 update, direct
request, and reflection callback map to clauses 6.10, 6.21, and 6.9.3.
Timestamped updates and DDM remain out of scope.
Two fresh installed-package candidate builds each passed 4/4 focused CTest
cases and direct evidence for both scenarios under both callback models:
`.build/cpp-tck-reflections-received-candidate-a-20260927/` and
`.build/cpp-tck-reflections-received-candidate-b-20260927/`.
After promotion, the combined nine-pair verified regression passed 36/36
CTest cases and direct evidence for all 18 IDs under both callback models in
each independent build:
`.build/cpp-tck-reflections-received-candidate-a-20260927/` and
`.build/cpp-tck-reflections-received-candidate-b-20260927/`.

The catalog now contains 920 IDs (918 promoted, 2 candidates).

Keep `cpp-tck.federate-lost-mom-report` and its contract twin as candidates. A
fresh package install at
`.build/package-smoke-install-current-20260927/` confirmed both federates select
the adapter endpoint; the ownership anchor passed in both callback models. The
candidate reaches transport-loss cleanup and observes `ConnectionLost`, but
times out waiting for the subscribed standard `HLAreportFederateLost` report.
The current process-service fixture does not project that RTI-originated MOM
interaction, so do not synthesize it in the fixture or promote the case. Resume
this slice when server-side report delivery is available.

The promoted `cpp-tck.federate-automatic-resign-action-mim-attribute` pair
verifies the standard MIM's conditional `HLAautomaticResignAction` value. The
monitor subscribes to the standard federate MOM object, checks the initial
direct `HLAinteger32BE` value against `getAutomaticResignDirective`, then checks
one conditional reflection after `setAutomaticResignDirective` changes the
action and another after it restores the initial value. It also verifies
reliable receive-order reflection metadata and does not use `HLAsetSwitches`.
Two independent fresh builds against the installed package each passed all
4/4 focused CTest cases and both scenario IDs in evoked and immediate callback
modes. Build evidence is in
`.build/cpp-tck-federate-automatic-resign-action-mim-attribute-candidate-a-20260927/`
and
`.build/cpp-tck-federate-automatic-resign-action-mim-attribute-candidate-b-20260927/`.

The promoted `cpp-tck.federate-exception-reporting-mim-attribute` pair checks
the standard MIM's conditional `HLAexceptionReporting` value. The direct
`HLAinteger32BE` value agrees with the public getter before a standard setter
change and after restoring the initial state; exactly one reliable MOM
reflection accompanies each change. It does not generate service exceptions.
The MIM mapping is IEEE 1516.2-2025 clause 11.4.1, lines 619-627 and 3143-3155;
the public setter/getter and request/callback paths map to IEEE 1516.1-2025
clauses 10.48, 10.49, 6.21, 5.8, and 6.9.3. Two independent fresh candidate
builds each passed 4/4 focused CTest cases and both IDs in both callback models.
The post-promotion regression of both MOM-attribute pairs and their switch
counterparts passed 16/16 CTest cases and all eight IDs in evoked and immediate
modes. Evidence is in
`.build/cpp-tck-federate-exception-reporting-mim-attribute-candidate-a-20260928/`,
`.build/cpp-tck-federate-exception-reporting-mim-attribute-candidate-b-20260928/`,
and `.build/cpp-tck-conditional-federate-mom-attributes-verified-20260928/`.

The promoted `cpp-tck.federate-service-reporting-mim-attribute` pair covers the
conditional `HLAserviceReporting` MIM scalar. It compares direct `HLAinteger32BE`
requests with the public switch getter, checks exactly one reliable conditional
reflection after changing and restoring the switch, and deliberately does not
subscribe to service-invocation reports. Two independent fresh installed-package
builds passed 4/4 focused CTest cases, and the combined post-promotion regression
passed 24/24 cases for the three scalar MOM-attribute pairs and their switch
counterparts. Evidence is in
`.build/cpp-tck-federate-service-reporting-mim-attribute-candidate-a-20260928/`,
`.build/cpp-tck-federate-service-reporting-mim-attribute-candidate-b-20260928/`,
and `.build/cpp-tck-conditional-federate-mom-attributes-service-reporting-verified-20260928/`.

The promoted `cpp-tck.federate-object-class-relevance-advisory-mim-attribute`
pair applies the same conditional MOM value checks to
`HLAobjectClassRelevanceAdvisory`, mapped to MIM clause 11.4.1 lines 535-544
and API clauses 10.34/10.35, 6.21, 5.8, and 6.9.3. Two independent fresh
installed-package builds passed 4/4 focused CTest cases; its post-promotion
regression with the advisory-switch pair also passed.

The promoted `cpp-tck.federate-attribute-relevance-advisory-mim-attribute` pair
checks `HLAattributeRelevanceAdvisory` through direct standard-MIM requests, the
public getter/setter, and conditional reflections. Its exact mappings are MIM
clause 11.4.1 lines 547-556 and API clauses 10.36, 10.37, 6.21, 5.8, and 6.9.3.
Two independent fresh installed-package builds each passed 4/4 focused CTest
cases across both callback models; evidence is in
`.build/cpp-tck-federate-attribute-relevance-advisory-mim-attribute-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-attribute-relevance-advisory-mim-attribute-candidate-b-clean-20260928/`.
The post-promotion regression of the advisory-switch pair and both conditional
MOM-attribute pairs passed 12/12 CTest cases across evoked and immediate models;
evidence is in `.build/cpp-tck-relevance-advisory-mom-verified-clean-20260928/`.
At that checkpoint the catalog contained 926 scenario IDs (924 promoted, 2
candidates). The promoted `cpp-tck.federate-attribute-scope-advisory-mim-attribute`
pair checks the conditional `HLAattributeScopeAdvisory` value, mapped to MIM
clause 11.4.1 lines 559-568 and API clauses 10.38, 10.39, 6.21, 5.8, and 6.9.3.
Two independent fresh installed-package builds each passed 4/4 focused CTest
cases across both callback models, and the post-promotion advisory regression
passed 16/16 cases across the core switch pair and all three conditional MOM
attribute pairs. Evidence is in
`.build/cpp-tck-federate-attribute-scope-advisory-mim-attribute-candidate-a-clean-20260928/`,
`.build/cpp-tck-federate-attribute-scope-advisory-mim-attribute-candidate-b-clean-20260928/`,
and `.build/cpp-tck-relevance-advisory-mom-regression-verified-clean-20260928/`.
The promoted `cpp-tck.federate-interaction-relevance-advisory-mim-attribute`
pair checks conditional `HLAinteractionRelevanceAdvisory`, mapped to MIM clause
11.4.1 lines 571-580 and API clauses 10.40, 10.41, 6.21, 5.8, and 6.9.3. Two
independent fresh installed-package builds passed 4/4 focused cases each across
both callback models. The post-promotion regression covering the core advisory
switch pair and all four conditional MOM-attribute pairs passed 20/20 cases;
evidence is in
`.build/cpp-tck-federate-interaction-relevance-advisory-mim-attribute-candidate-a-clean-20260928/`,
`.build/cpp-tck-federate-interaction-relevance-advisory-mim-attribute-candidate-b-clean-20260928/`,
and `.build/cpp-tck-advisory-mom-regression-verified-clean-20260928/`.
The promoted `cpp-tck.federate-asynchronous-delivery-mim-attribute` pair reads
the initial `HLAboolean` from the standard MIM rather than assuming a default,
uses Enable/Disable Asynchronous Delivery to change and restore that observed
state, and verifies the conditional reflection and direct-request value. It
maps MIM clause 11.4.1 lines 185-200 and the HLAboolean representation at
3046-3056 to API clauses 8.15, 8.16, 6.21, 5.8, and 6.9.3. Two independent
fresh installed-package builds passed 4/4 focused cases each across both
callback models; the post-promotion regression with the existing asynchronous-
delivery/callback-servicing pair passed 8/8 cases. Evidence is in
`.build/cpp-tck-federate-asynchronous-delivery-mim-attribute-candidate-a-clean-20260928/`,
`.build/cpp-tck-federate-asynchronous-delivery-mim-attribute-candidate-b-clean-20260928/`,
and `.build/cpp-tck-asynchronous-delivery-mom-regression-verified-clean-20260928/`.
The promoted `cpp-tck.federate-time-constrained-mim-attribute` pair reads the
initial `HLAtimeConstrained` value from the standard MIM, changes and restores
that observed state through Enable/Disable Time Constrained, and verifies one
conditional reflection and a direct request after each transition. It also
waits for exactly one `timeConstrainedEnabled` callback per enable. Two
independent fresh installed-package builds passed 4/4 focused cases each; the
post-promotion regression across the time-role callback, asynchronous-delivery,
and time-constrained MOM pairs passed 16/16. Evidence is in
`.build/cpp-tck-federate-time-constrained-mim-attribute-candidate-a-clean-20260928/`,
`.build/cpp-tck-federate-time-constrained-mim-attribute-candidate-b-clean-20260928/`,
and `.build/cpp-tck-time-constrained-mom-regression-verified-clean-20260928/`.
The promoted `cpp-tck.federate-time-regulating-mim-attribute` pair reads the
initial `HLAtimeRegulating` value from the standard MIM, changes and restores
that observed state through Enable/Disable Time Regulation using the
adapter-selected standard factory's epsilon lookahead, and verifies one
conditional reflection and a direct request after each transition. It also
waits for exactly one `timeRegulationEnabled` callback per enable. Two
independent fresh installed-package builds passed 4/4 focused cases each; the
post-promotion regression across time-role callbacks, asynchronous delivery,
and both conditional time-role MOM pairs passed 20/20. Evidence is in
`.build/cpp-tck-federate-time-regulating-mim-attribute-candidate-a-clean-20260928/`,
`.build/cpp-tck-federate-time-regulating-mim-attribute-candidate-b-clean-20260928/`,
and `.build/cpp-tck-time-regulating-mom-regression-verified-clean-20260928/`.
The promoted `cpp-tck.federate-lookahead-mim-periodic` pair checks the standard
MIM `HLAlookahead` report after `HLAsetTiming`, then again after a standard
Modify Lookahead increase verified by Query Lookahead. It decodes the
`HLAtimeInterval` bytes with the adapter-selected standard logical-time
factory, so no implementation-specific time encoding or array framing is
assumed. Two independent installed-package consumer builds passed 4/4 focused
cases each; the regression across both time-role MOM pairs, callback-controls
time role, asynchronous delivery, and the new lookahead pair passed 24/24.
Evidence is in
`.build/cpp-tck-federate-lookahead-mim-periodic-candidate-a-clean-20260928/`,
`.build/cpp-tck-federate-lookahead-mim-periodic-candidate-b-clean-20260928/`,
and `.build/cpp-tck-federate-lookahead-mim-periodic-regression-clean-20260928/`.
The portable Java parity catalog has no periodic `HLAlookahead` scenario, so
the pair is recorded as a C++ extension. At that promotion, the catalog
contained 938 scenario IDs (936 promoted, 2 candidates). The connection-loss
MOM report pair remains unpromoted until RTI-originated report delivery is
observable.

The promoted `cpp-tck.federate-logical-time-mim-periodic` pair checks the
standard-MIM `HLAlogicalTime` value before and after two successful grants. A
standard time-regulating monitor advances alongside the time-constrained
subject; each reported logical time is decoded with the adapter-selected
`LogicalTimeFactory` and compared with both the grant and Query Logical Time.
The portable Java parity catalog has no equivalent periodic logical-time
scenario, so this pair is recorded as a C++ extension. Two independent clean
installed-package consumer builds passed 4/4 focused CTest cases each, and the
related time-management regression passed 24/24. Evidence is in
`.build/cpp-tck-federate-logical-time-mim-periodic-candidate-a-clean-20260928/`,
`.build/cpp-tck-federate-logical-time-mim-periodic-candidate-b-clean-20260928/`,
and
`.build/cpp-tck-federate-logical-time-mim-periodic-regression-clean-20260928/`.
The promoted `cpp-tck.federate-time-manager-state-mim-attribute` pair checks
the conditional standard MIM `HLAtimeManagerState` values (`TimeAdvancing=1`,
`TimeGranted=0`) for Time Advance Request, Time Advance Request Available, Next
Message Request, Next Message Request Available, and Flush Queue Request. It
uses the adapter-selected standard logical-time factory and validates the
request's matching standard grant callback and reflection metadata. The flush
path specifically checks `flushQueueGrant`, not `timeAdvanceGrant`. A first
clean installed-package consumer build passed 4/4 focused CTest cases and the
direct run in both callback models; an independent clean regression build
passed 20/20 across the pair and adjacent time-role/periodic MOM scenarios, with
direct evidence for all ten selected IDs. Evidence is in
`.build/cpp-tck-federate-time-manager-state-a-clean-20260928/` and
`.build/cpp-tck-federate-time-manager-state-b-regression-20260928/`. There is no
Java counterpart for this conditional MIM attribute, so the pair is recorded
as a C++ extension.
The Java parity audit still represents all 21 Java scenario IDs. The catalog
now contains 942 IDs (940 promoted, 2 candidates). The standard periodic
`HLAGALT`/`HLALITS` and Query GALT/LITS route already has a promoted portable
pair, including its undefined-value boundary, so no duplicate was added. Next
bounded handoff: the adapter-managed process-loss fixture is now configured,
and a clean installed-package consumer build reaches the focused report test.
The base `cpp-tck.federate-lost-mom-report` scenario and contract twin were
tested separately; each times out waiting for the subscribed standard
`HLAreportFederateLost` interaction in both evoked and immediate callback
models. The fixture's subsequent observer-Resign error is cleanup fallout from
that TCK failure. The process fixture currently does not project the
RTI-originated MOM report, so keep this pair as candidates and do not synthesize
the callback in the fixture. The CMake fixture-only selection guard now
recognizes both candidate IDs. The native-gap survey found no directly portable
candidate among 297 Catch2 stems, while the API-surface audit confirms all 164
official `RTIambassador` methods and 56 callbacks are referenced and Java
parity remains 21/21. Next, identify an unasserted normative requirement before
translating another native test; do not treat internal-only native cases as
portable HLA evidence.

The promoted `cpp-tck.federation-mom-static-identity` pair verifies the
standard `HLAfederation` MOM object, requests and checks all 16 attributes
designated P in Table 8, and decodes the four required static identity strings:
`HLAfederationName`, `HLARTIversion`, `HLAMIMdesignator`, and
`HLAtimeImplementationName`. The other 12 values are checked for publication
presence only; this does not establish complete Table 8 TCK coverage or
conformance. The identity checks include the created federation name, a non-empty
RTI version without prescribing its format, `HLAstandardMIM`, the exact
adapter-supplied time-implementation name, reliable callback metadata, and
standard Unicode encoding without provider-specific assertions. The complete
16-attribute P-set request is C++-only; the existing Java identity scenario does
not establish this attribute-set coverage. The identity and joined-federate
MOM primary/contract pairs passed 8/8 focused MinGW CTest executions under both
callback models against the installed package at
`out/mgw/umbra-tck-current-install-20261022`; the provider was not rebuilt.
This is bounded installed-package evidence, not conformance or Java parity. The
new promoted
`cpp-tck.federation-mom-static-switches` pair covers the four required static
federation switch attributes. It decodes each standard `HLAswitch` through
`HLAinteger32BE` and accepts only `Disabled=0` or `Enabled=1`, without asserting
provider-specific defaults. The promoted
`cpp-tck.federation-mom-federates-in-federation` pair covers the required
conditional federation roster: the requested initial value includes the
creator and observer, a join reflection includes the third member, and a resign
reflection returns to the two-member roster. Roster order is deliberately
ignored; each standard federate-handle reference is decoded through the official
`RTIambassador::decodeFederateHandle`. Two independent installed-package builds
each passed all 12 focused CTest cases across the three federation MOM scenario
pairs and both callback models:
`.build/cpp-tck-federate-time-manager-state-a-clean-20260928/` and
`.build/cpp-tck-federate-time-manager-state-b-regression-20260928/`. The roster
array is traversed using the standard `HLAinteger32BE` and `HLAvariableArray`
decode APIs because the nested-array convenience decoder stopped before the end
of this valid MIM value. The promoted
`cpp-tck.federation-mom-fom-module-designator-list` pair requests the federation's
initial FOM-module designators, observes their conditional refresh after a join
adds an adapter-supplied module, then confirms a direct request agrees. It uses
the standard `HLAvariableArray` and `HLAunicodeString` encoders and compares the
set without assuming ordering. The focused four-pair federation-MOM attribute lane
passed 16/16 focused CTest cases in each independent installed-package build
tree under evoked and immediate callback models.

The promoted `cpp-tck.federate-mom-subscription-query` pair uses the
adapter-selected application FOM and update-rate FOM with the standard MIM to
report one active object-attribute subscription and one active interaction
subscription for a named subject federate. It also verifies the zero-count
directed-interaction NULL response, including its omitted object-class
parameter and empty interaction-class list. The scenario uses no DDM regions
or provider-specific interfaces. Two independent installed-package consumer
builds each passed all 4 focused CTest cases across both callback models; the
regression with the existing publication-query pair passed 8/8. Evidence is in
`.build/cpp-tck-federate-mom-subscription-query-candidate-a-clean-20260928/`
and `.build/cpp-tck-federate-mom-subscription-query-candidate-b-clean-20260928/`.

The promoted `cpp-tck.joined-federate-mom-object-lifecycle` pair also checks the
required static `HLAfederateHost` Unicode value for non-emptiness without
asserting platform-specific hostname spelling. Its focused 4/4 callback-model
matrix passed in both independent installed-package trees. The portable Java
parity audit still represents all 21 Java scenario IDs.

The passive-subscription pair extends the standard `HLArequestSubscriptions`
coverage without adding a provider interface: the queried object-class report
must identify the adapter-selected attribute as passive (`HLAactive=false`)
while preserving its selected update-rate name. It also confirms the active
ordinary interaction report and the required empty directed-interaction NULL
response. Two independent installed-package consumer trees each passed 8/8
focused CTest cases across both callback models, and direct evidence passed all
four active/passive scenario IDs in both callback models. Evidence is in
`.build/cpp-tck-federate-mom-passive-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-passive-subscription-query-candidate-b-clean-20260928/`.
The passive-interaction pair validates the adapter-selected interaction class
as a passive subscription while retaining an active object-attribute
subscription. Its standard `HLAinteractionClassList` record must contain the
selected interaction handle paired with `HLAactive=false`. Two independent
installed-package consumer trees each passed 12/12 focused CTest cases across
both callback models, and direct evidence passed all six active/passive-object/
passive-interaction scenario IDs in both callback models. Evidence is in
`.build/cpp-tck-federate-mom-passive-interaction-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-passive-interaction-subscription-query-candidate-b-clean-20260928/`.
The empty-subscription pair now verifies all three standard `HLArequestSubscriptions`
report shapes: the object report has only a zero `HLAnumberOfClasses` and omits
the four optional object parameters; the ordinary interaction report carries
an empty `HLAinteractionClassList`; and the directed-interaction NULL response
has zero classes, omits `HLAobjectClass`, and carries an empty class list. Two
independent installed-package consumer trees each passed 16/16 focused CTest
cases across the active, passive-object, passive-interaction, and empty states
in both callback models. Direct evidence passed all eight scenario IDs in both
callback models. Evidence is in
`.build/cpp-tck-federate-mom-empty-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-empty-subscription-query-candidate-b-clean-20260928/`.
The promoted directed-subscription pair verifies one populated
directed-interaction subscription through standard `HLArequestSubscriptions`:
exactly one object class and one interaction class are decoded and matched to
adapter-selected FOM handles; the empty NULL response remains covered by its
prior scenario. Two independent installed-package consumer trees passed 20/20
focused CTest regressions across the active, passive-object,
passive-interaction, empty, and populated-directed states in both callback
models. Direct evidence passed all ten scenario IDs in both callback models.
Evidence is in
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-b-clean-20260928/`.
The newly promoted multiple-directed-subscription pair covers two distinct
object-class groups, each paired with its FOM-defined directed interaction.
The MIM reports one interaction per object-class group and the total number of
subscribed object classes; set-based unsubscribe removes the primary group and
the next request must retain exactly the secondary group. Two independent
installed-package consumer trees passed all 24/24 focused CTest regressions
across active, passive-object, passive-interaction, empty, single-directed, and
multiple-directed states under evoked and immediate callbacks. Direct evidence
passed both new scenario IDs in both callback models. Evidence is in
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-b-clean-20260928/`.
The newly promoted multiple-directed-publication pair verifies two FOM-linked
object-class groups through standard `HLArequestPublications`. Each
`HLAreportDirectedInteractionPublication` identifies its object class and one
matching interaction class, while `HLAnumberOfClasses` reports two published
object classes. Two independent installed-package consumer trees passed the
32/32 focused publication-and-subscription regressions across evoked and
immediate callbacks. Direct evidence passed both new scenario IDs in both
callback models. Evidence is in
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-b-clean-20260928/`.
The partial-unpublication pair calls the standard set-based
`unpublishObjectClassDirectedInteractions` overload on a 2025 FDD-valid
derived class. The derived class inherits `TckInteraction` from its base and
defines `TckSecondaryDirectedInteraction`; a distinct publication on the base
class remains active. The test removes only the inherited interaction from the
derived class, then verifies that its class-specific interaction and the
independent base-class publication remain, with both directed reports carrying
`HLAnumberOfClasses == 2`; ordinary object/interaction publication reports also
remain unchanged. Two independent installed-package consumer trees each passed
16/16 focused CTest executions across ordinary and multiple directed
publication/subscription cases under evoked and immediate callbacks. The new
pair also passed candidate-only direct evidence validation in both trees
before promotion. Its API and requirement contracts validate against the
existing Requirements Lab export. Evidence is in
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-b-clean-20260928/`.

The promoted full-unpublication pair extends that lifecycle: after verifying
the populated and partial states, it removes all remaining directed
publications through the standard class-scoped overload, then checks the
single IEEE 1516.2-2025 `HLAreportDirectedInteractionPublication` NULL response
exactly (zero class count, omitted object-class parameter, empty interaction
list). It also proves that ordinary object-attribute and interaction
publications remain unchanged. Both independent installed-package consumer
trees passed 20/20 focused publication/subscription CTest executions across
evoked and immediate callbacks; candidate-only direct evidence and both
Requirements Lab contracts validated in each tree. Evidence is in
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-b-clean-20260928/`.

The newly promoted full-unsubscription pair verifies the directed equivalent:
after populated and partial states, it removes the remaining directed
subscription using the official class-scoped 2025 API, then checks the exact
IEEE 1516.2-2025 NULL report (zero class count, omitted object-class parameter,
empty interaction list), while ordinary object-attribute and interaction
subscription reports remain present and unchanged. Both independent
installed-package consumer trees passed 16/16 focused CTest executions across
evoked and immediate callbacks; candidate-only direct evidence and both
Requirements Lab contracts validated before promotion. Evidence is in
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-b-clean-20260928/`.

The catalog now contains 980 IDs (978 promoted, 2 candidates); Java parity
remains 21/21. The API-surface audit still accounts for all 164 official
RTIambassador methods and 56 FederateAmbassador callbacks. The promoted
passive-to-active interaction subscription pair changes one adapter-selected
interaction class from passive to active, requests fresh MIM reports, and
checks the HLAinteractionClassList status transition while requiring exactly
one fresh report of each standard subscription kind. Both independent
installed-package consumer trees passed 4/4 focused CTest executions across
evoked and immediate callbacks; direct candidate evidence and both
Requirements Lab contracts validated before promotion. Evidence is in
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-b-clean-20260928/`.

The promoted multiple-interaction pair uses the standard MIM's
`HLAreportServiceInvocation` interaction alongside the adapter-selected
application interaction. It verifies the list contains exactly those two
distinct handles with active=true for the application interaction and
active=false for the MIM interaction, independent of list ordering. Both
installed-package consumer trees passed 4/4 focused CTest executions across
evoked and immediate callbacks; the candidate evidence and both Requirements
Lab contracts validated before promotion. Evidence is in
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-b-clean-20260928/`.

The promoted partial-unsubscription pair starts with those two mixed-state
classes, unsubscribes only the passive `HLAreportServiceInvocation` class, and
issues a fresh request. The report must contain exactly the still-active
application interaction, while the request still yields exactly one object,
interaction, and directed-subscription report. Both installed-package
consumer trees passed 4/4 focused CTest executions across evoked and immediate
callbacks; direct candidate evidence and both Requirements Lab contracts
validated before promotion. Evidence is in
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-b-clean-20260928/`.

The promoted full-unsubscription pair extends that sequence by removing the
remaining active application interaction and verifying that the final MIM
interaction-subscription report contains only the HLAinteractionClassList
parameter with an empty decoded list. Each request still yields exactly one
object, interaction, and directed-subscription report. Both installed-package
consumer trees passed 4/4 focused CTest executions across evoked and immediate
callbacks; candidate evidence and both Requirements Lab contracts validated
before promotion. Evidence is in
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-a-clean-20260928/`
and
`.build/cpp-tck-federate-mom-directed-subscription-query-candidate-b-clean-20260928/`.

The promoted object-attribute partial-unsubscription pair uses two adapter-
selected attributes on the ordinary, dimensionless P0 `TckObject` class. It
removes one attribute using `unsubscribeObjectClassAttributes`, then queries
again and verifies the 1516.2-2025 MIM report retains the class, active state,
update-rate name, and only the still-subscribed attribute. It does not load the
DDM multi-attribute fixture or call any region service. Both independent
installed-package consumer trees passed 4/4 focused CTest executions across
evoked and immediate callbacks; direct evoked/immediate evidence, the API and
requirements contracts, catalog/source-boundary checks, Java parity, and API
surface audit all passed before promotion. Evidence is in
`.build/cpp-tck-object-attribute-partial-unsubscribe-candidate-a-20260928/`
and
`.build/cpp-tck-object-attribute-partial-unsubscribe-candidate-b-20260928/`.

The promoted full object-attribute unsubscription pair starts with those two
adapter-selected attributes, removes both in one
`unsubscribeObjectClassAttributes` call, and checks the exact 1516.2-2025 MIM
NULL report: zero classes, with class, active, update-rate, and attribute-list
parameters omitted. It also verifies the ordinary interaction and directed-
interaction NULL reports remain present. No DDM fixture or region service is
used. Both independent installed-package consumer trees passed 4/4 focused
CTest executions across evoked and immediate callbacks; direct both-model
evidence, both Requirements Lab contracts, catalog/source-boundary checks,
Java parity, and API surface audit all passed before promotion. Evidence is in
`.build/cpp-tck-object-attribute-full-unsubscribe-candidate-a-20260928/` and
`.build/cpp-tck-object-attribute-full-unsubscribe-candidate-b-20260928/`.

The promoted whole-class unsubscription pair separately invokes
`unsubscribeObjectClass` after establishing an active two-attribute object
subscription. It verifies the same exact object-class NULL response and checks
the ordinary interaction and directed-interaction NULL reports remain present.
This exercises the whole-class service independently of the attribute-set
overload, with the same dimensionless P0 FOM and no region services. Both
independent installed-package consumer trees passed 4/4 focused CTest executions
across evoked and immediate callbacks; direct both-model evidence, both
Requirements Lab contracts, catalog/source-boundary checks, Java parity, and
API surface audit all passed before promotion. Evidence is in
`.build/cpp-tck-object-class-unsubscribe-candidate-a-20260928/` and
`.build/cpp-tck-object-class-unsubscribe-candidate-b-20260928/`.

The promoted complete-object-class subscription pair uses the standard
`subscribeObjectClassAttributes` service with all three adapter-configured
ordinary P0 `TckObject` attributes (`Value`, `Name`, `PayRate`). The 2025 C++
API has no separate `subscribeObjectClass` method, so this verifies the
whole-class-equivalent attribute set without inventing an API surface. A fresh
standard MIM query confirms the exact three-handle list, active state, and
update-rate designator. Both independent installed-package consumer trees
passed 4/4 focused CTest executions across evoked and immediate callbacks;
direct both-model evidence, both Requirements Lab contracts, catalog/source-
boundary checks, Java parity, and API-surface audit passed before promotion.
This ordinary dimensionless P0 scenario uses no DDM region services. Evidence
is in `.build/cpp-tck-object-class-all-subscription-candidate-a-20260928/` and
`.build/cpp-tck-object-class-all-subscription-candidate-b-20260928/`.

The promoted passive complete-object-class subscription pair uses
`subscribeObjectClassAttributes` with the adapter FOM's full ordinary class
attribute set and `active=false`; the fresh standard MIM report must preserve
that passive state, update-rate designator, class handle, and exact three-
attribute list. This is distinct from the existing passive single-attribute
case and uses only the dimensionless P0 fixture. Both independent installed-
package consumer trees passed 4/4 focused CTest executions across evoked and
immediate callbacks; direct both-model evidence, both Requirements Lab
contracts, catalog/source-boundary checks, Java parity, and API-surface audit
passed before promotion. Evidence is in
`.build/cpp-tck-object-class-passive-all-subscription-candidate-a-20260928/`
and `.build/cpp-tck-object-class-passive-all-subscription-candidate-b-20260928/`.

The promoted object-class subscription activation pair begins with a passive
subscription to all three adapter-configured P0 attributes, requests and checks
the initial passive MIM state, then repeats the standard 2025
`subscribeObjectClassAttributes` call for the same set with `active=true`. A
fresh report verifies the active state, all three handles, and the unchanged
update-rate designator. Both independent installed-package consumer trees
passed 4/4 focused CTest executions across evoked and immediate callbacks;
direct both-model evidence, both 2025 contracts, catalog/source-boundary
checks, Java parity, and API-surface audit passed before promotion. Evidence is
in `.build/cpp-tck-object-class-activation-candidate-a-20260928/` and
`.build/cpp-tck-object-class-activation-candidate-b-20260928/`.

The catalog now contains 992 IDs (990 promoted, 2 candidates); Java parity
remains 21/21. The ordinary object-class publication completeness pair now
checks exactly the three adapter-configured application attributes plus the
inherited `HLAprivilegeToDeleteObject` named by the IEEE 1516.2-2025 MIM. Two
independent installed-package consumer trees passed the focused verified-set
CTest matrix (4/4 each) and direct execution under both callback models. The
2025 API/MIM contracts, catalog evidence, API-surface audit, Java parity, and
source boundary all validate. Evidence is in
`.build/cpp-tck-complete-object-class-publication-candidate-a-20260928/` and
`.build/cpp-tck-complete-object-class-publication-candidate-b-20260928/`.

Next bounded handoff: add a distinct ordinary attribute-publication transition
query that publishes the adapter-configured application set, unpublishes one
attribute, and verifies the exact post-transition standard MIM report (while
accounting for the inherited HLA privilege attribute); keep it DDM-free and
ground every assertion in IEEE 1516.1-2025 / IEEE 1516.2-2025.

Follow-up complete: `cpp-tck.federate-mom-object-class-attribute-unpublication-query`
now performs that transition. After unpublishing adapter-selected `Name`, a
fresh 1516.2-2025 MIM query must report exactly `Value`, `PayRate`, and inherited
`HLAprivilegeToDeleteObject`, with no duplicate or unrelated publication
reports. Both independent installed-package consumer trees passed the promoted
verified-set gate (4/4 focused CTest executions each) and direct both-callback
evidence. The official-header API contract, 1516.1-2025 / 1516.2-2025
requirement mappings, catalog evidence, API-surface audit, Java parity, and
source-boundary check are green. Evidence is in
`.build/cpp-tck-object-class-attribute-unpublication-candidate-a-20260928/`
and `.build/cpp-tck-object-class-attribute-unpublication-candidate-b-20260928/`.
The catalog now contains 994 IDs (992 promoted, 2 candidates); Java parity
remains 21/21.

Next bounded handoff: test full unpublication of the adapter-configured
ordinary application-attribute set and verify the exact subsequent 2025 MIM
publication report, including the standard inherited HLA privilege attribute.
Confirm the expected empty/non-empty report shape against the 2025 MIM before
encoding the oracle; do not use 1516e or DDM behavior as a basis.

Follow-up complete: the 2025 MIM says a publication query returns one report
per object class containing published attributes, and a NULL response with
count zero when none remain. Therefore, after unpublishing all three
adapter-configured application attributes, the test requires the exact NULL
shape: one count parameter set to zero, with the object-class and attribute
list parameters omitted. This supersedes the tentative inherited-privilege
expectation in the prior handoff; the separate partial-unpublication case
continues to verify the inherited `HLAprivilegeToDeleteObject` handle while
the object class still has published application attributes. The new pair
passed the promoted verified-set CTest gate (4/4) in two independent
installed-package consumer trees and direct evoked/immediate execution. The
2025 API/MIM contracts, API-surface audit, Java parity, and source-boundary
checks pass. Evidence is in
`.build/cpp-tck-object-class-full-attribute-unpublication-candidate-a-20260928/`
and `.build/cpp-tck-object-class-full-attribute-unpublication-candidate-b-20260928/`.
The catalog now contains 996 IDs (994 promoted, 2 candidates); Java parity
remains 21/21.

Follow-up complete: the new whole-class declaration transition calls the
official IEEE 1516.1-2025 `RTIambassador::unpublishObjectClass` service, then
issues a fresh publication query. The test requires exactly one reliable
object-class publication report in the exact IEEE 1516.2-2025 MIM NULL shape
(class count zero, object-class and attribute-list parameters omitted), plus
the unchanged interaction and directed-interaction publication reports. Both
the focused scenario and its contract twin passed CTest and direct evoked and
immediate callback execution in two independent installed-package consumer
build trees. The 2025 API/MIM requirement contracts, catalog validation,
official API-surface audit, Java parity audit, and source-boundary check are
green. Evidence is in
`.build/cpp-tck-whole-class-unpublication-candidate-a-20260928/` and
`.build/cpp-tck-whole-class-unpublication-candidate-b-20260928/`. The catalog
now contains 998 IDs (996 promoted, 2 candidates); Java parity remains 21/21.

Follow-up complete: the new whole ordinary interaction-class transition calls
the official IEEE 1516.1-2025 `RTIambassador::unpublishInteractionClass` API,
then verifies a fresh IEEE 1516.2-2025 `HLArequestPublications` query. The
interaction-publication report must be the exact NULL response: one
`HLAinteractionClassList` parameter with an empty encoded list. The object
publication remains present. The directed report is checked against its exact
MIM-defined NULL or populated shape without imposing an unverified cross-service
side effect. The pair passed all four focused CTest cases and direct evoked and
immediate runs in two independent installed-package consumer build trees. The
2025 contracts, catalog, API-surface audit, Java parity, and source-boundary
checks are green. Evidence is in
`.build/cpp-tck-interaction-class-unpublication-candidate-a-20260928/` and
`.build/cpp-tck-interaction-class-unpublication-candidate-b-20260928/`. The
catalog now contains 1000 IDs (998 promoted, 2 candidates); Java parity remains
21/21.

Follow-up complete: the new case publishes two adapter-supplied ordinary
interaction classes, unpublishes the secondary through
`RTIambassador::unpublishInteractionClass`, and requires a fresh 2025 MIM
interaction-publication report containing exactly the still-published primary
class. It also checks that the ordinary object publication remains present and
the directed report has an exact MIM-defined NULL or populated shape, without
assuming an unverified cross-service side effect. Both scenario IDs passed all
four focused CTest callback-model cases and direct evoked/immediate execution
in two independent installed-package consumer trees. The 2025 API/MIM
contracts, catalog, API-surface audit, Java parity, and source-boundary checks
are green. Evidence is in
`.build/cpp-tck-interaction-class-partial-unpublication-candidate-c-20260928/`
and `.build/cpp-tck-interaction-class-partial-unpublication-candidate-d-20260928/`.
The promoted interaction-publication cases also passed the 10-scenario shared
publication regression set in both consumer trees, covering 20 CTest callback
model cases per tree plus direct evoked/immediate runs. The catalog now contains
1002 IDs (1000 promoted, 2 candidates); Java parity remains 21/21.

Follow-up complete: the new case starts with two distinct adapter-supplied
ordinary interaction publications, withdraws both using the standard
`RTIambassador::unpublishInteractionClass` service, then verifies the exact
IEEE 1516.2-2025 `HLAreportInteractionPublication` NULL response: one
`HLAinteractionClassList` parameter with an empty encoded list. The independent
object-publication and directed-publication reports are checked as well. The
scenario pair and its full 12-scenario publication regression group passed in
two independent installed-package consumer builds, with 24 CTest callback
model cases per tree and direct evoked/immediate execution. Both 2025 API/MIM
contracts, catalog evidence validation, API-surface audit, Java parity, and
source-boundary checks are green. Evidence is in
`.build/cpp-tck-multiple-interaction-class-full-unpublication-candidate-e-20260928/`
and `.build/cpp-tck-multiple-interaction-class-full-unpublication-candidate-f-20260928/`.
The catalog now contains 1006 IDs (1004 promoted, 2 candidates); Java parity
remains 21/21.

Follow-up complete: `cpp-tck.interaction-publication-send-transition` sends
the adapter-selected ordinary interaction while its class is published and
checks the receiver's class, parameter, value, tag, and producer. It then
unpublishes the class and requires the exact `InteractionClassNotPublished`
exception from the same ordinary Send Interaction overload. Finally, it
republishes the class and verifies delivery recovers, including evoked callback
servicing behavior. Both scenario IDs passed all four evoked/immediate CTest
cases in each of two independent installed-package consumer builds (8/8
total). The IEEE 1516.1-2025 API and requirements contracts, catalog
validation, official API-surface audit, Java parity audit, and source-boundary
checks are green.

The adjacent timestamped interaction gate also passes on the installed-package
adapter: `cpp-tck.timestamped-interactions` and its standard contract twin,
plus `cpp-tck.timestamped-interaction-retraction-fanout` and its contract twin,
all passed under both `HLA_EVOKED` and `HLA_IMMEDIATE` (8/8 executions). The
focused direct-run evidence is
`out/mgw/cpp-tck-integrated-20261015/timestamped-interaction-core-fanout-current.json`
with matching JUnit output. This reused the existing GCC/Ninja consumer build
and did not rebuild the provider or portable TCK; results are local
installed-package evidence, not interoperability or conformance evidence. The
next slice is a separate timestamped Send Interaction publication-state case,
checking `InteractionClassNotPublished` after unpublication and ensuring the
failed send creates no delivered callback, then confirming delivery after
republishing.

The promoted pair `cpp-tck.interaction-active-and-passive-subscription-modes`
and its contract twin declare active and passive subscription modes on distinct
federates, then verify ordinary class and parameter delivery only at the active
receiver. Both IDs passed all four
evoked/immediate CTest cases in each of two independent installed-package
consumer builds (8/8 total) against a provider rebuilt from this checkout. The
2025 API and requirements contracts and focused catalog validation are green.
Passive-recipient delivery and unmapped callback metadata are intentionally not
asserted: the cited 2025 clauses establish declaration mode and Receive
Interaction class/parameter data, not those additional expectations.

The existing ordinary-interaction callback-control pair
`cpp-tck.callback-controls` is also verified in both callback models and both
independent installed-package consumer builds (8/8). Its catalog now resolves
to Java scenario `java-tck.attribute-interaction`; the implementation-only
connection contract was removed from its references, and the callback-gating
assertions map directly to IEEE 1516.1-2025 §10.60.6. The evoked-model servicing
path remains separately described by the standard callback API contract.

MinGW portability verification then used GCC 15.2/Ninja and a clean consumer
against the scratch-installed provider package. One consolidated run of five
promoted scenario/contract pairs—callback controls, interaction publication
and send transition, active/passive interaction subscription, ordinary
attribute Update/Reflect, and multi-recipient object registration/discovery—
passed all 20 focused CTests across evoked and immediate callback models
(20/20). The run used `tools/run_cpp_tck.py` and the installed-package adapter.
These reruns exercise existing promoted cases; they do not add or promote
scenario IDs.

Two additional promoted object-management slices also passed with the same
MinGW-installed package: `cpp-tck.object-registration-discovery-lifecycle` and
its contract, plus `cpp-tck.named-registration` and its contract, passed 8/8
focused CTests across both callback models. No scenario IDs changed promotion
state.

The MinGW gate then passed another 22/22 focused CTests in both callback
models: federation lifecycle contract, federation-list services and contract,
federate lookup lifecycle and contract, plus object-name reservation lifecycle
and contract. These are additional installed-package reruns of existing
promoted scenarios; catalog inventory and promotion state are unchanged.

The `cpp-tck.federate-lost-mom-report` candidate was retried with the MinGW-built
portable executable and process fixture. This time Create and both Joins
succeeded; the observer then timed out waiting for the subscribed
`HLAreportFederateLost` interaction in both callback models. The fixture's
subsequent observer-Resign diagnostic is cleanup after that timeout, not the
initial failure. By contrast, the already-promoted
`cpp-tck.connection-loss-cleanup` scenario and its standard contract passed
both callback models (4/4 executions) through the same MinGW process fixture.
Source tracing isolates the remaining gap: the embedded loss path calls
`planFederateLostReport` before membership removal and queues its report, while
the process service's loss-dispatch path forwards cleanup work but no
Federate-Lost report. Keep the report pair unpromoted until process-profile
delivery is implemented and the same standard assertions pass; do not weaken
the portable assertions to accommodate the missing delivery.

The 2025 API-surface, Java parity, focused callback-controls catalog, and direct
requirements-contract audits were rerun successfully. Both existing installed-
package consumer trees again passed the four callback-controls tests each
(8/8 total). GCC 15.2 and Ninja are now available through Scoop. The portable
TCK translation unit compiles against only the official IEEE 1516.1-2025
headers, and the provider's MinGW static-library target builds in a separate
scratch tree using `_int64=__int64` and GNU assembler large-object mode. The
complete provider package was installed into a scratch prefix, and a fresh
portable TCK consumer linked against it and passed its CTest help smoke test
(1/1). Then `tools/run_cpp_tck.py` configured and built a fresh installed-
package consumer with GCC 15.2/Ninja and ran the promoted
`cpp-tck.callback-controls` interaction scenario plus its standard contract in
both callback models; all four focused CTest cases passed (4/4). This verifies
that slice against the MinGW-built installed package, not merely at compile or
smoke-test level. The MinGW current-process adapter also verifies ordinary
connection-loss cleanup in both callback models; the Federate-Lost report
remains gated on the process service delivery gap described above.

The promoted custom-transportation interaction-delivery scenario and its
standard contract passed 4/4 focused CTests with the installed-package adapter
under GCC 15.2/Ninja, covering both evoked and immediate callbacks. The
adapter supplied the rich FOM that declares `TckBestEffort`; the portable test
used only the standard API and checked received transportation identity.
The directed-interaction custom-transportation scenario and its standard
contract then passed another 4/4 CTests under the same matrix. These runs add
no scenario IDs or promotion changes. Next verify the promoted timestamped
directed-interaction transportation pair under both callback models before
starting another transportation slice.

The promoted timestamped directed-interaction custom-transportation scenario
and its standard contract passed 4/4 focused CTests under the same installed-
package MinGW matrix, including both callback models. The portable checks
retain the timestamped delivery/retraction and directed target assertions;
provider and time-implementation choices remain adapter-owned. No scenario
IDs or promotion state changed. Next verify the ordinary timestamped
interaction transportation pair before moving into region-dependent cases.

The promoted timestamped ordinary-interaction custom-transportation scenario
and its standard contract passed 4/4 focused CTests with both callback models.
The portable assertions cover timestamped receipt, logical-time/order data,
retraction identity, and adapter-declared transport identity. No scenario IDs
or promotion states changed. Next verify the custom-transportation alternate
time-advance pair before moving into region-dependent cases.

The promoted timestamped custom-transportation interaction alternate-advance
scenario and its standard contract passed 4/4 focused CTests with both
callback models. The test exercises Flush Queue, Time Advance Request
Available, and Next Message Request Available while checking timestamped
interaction receipt and transport identity. No scenario IDs or promotion
states changed. Next verify the equivalent timestamped attribute alternate-
advance pair before moving into region-dependent cases.

The promoted timestamped attribute custom-transportation alternate-advance
scenario and its standard contract passed 4/4 focused CTests with both
callback models. The checks cover ordinary attribute Update/Reflect through
Flush Queue, Time Advance Request Available, and Next Message Request
Available, retaining the standard timestamp, grant, retraction, and transport
identity assertions. No scenario IDs or promotion states changed. Next
continue the focused portable service audit with transport delivery complete
for ordinary and timestamped interaction/attribute routes, before enabling
region-dependent variants.

The promoted ownership-acquisition-if-available scenario and its standard
contract passed 4/4 focused CTests with both callback models. The follow-on
attribute ownership acquisition-cancellation scenario and contract also passed
4/4. Both pairs passed their direct TCK evidence/mapping audits; provider,
FOM, and callback configuration stayed in the installed-package adapter. No
scenario IDs or promotion states changed. Next verify the standard ownership
release/divestiture transition pair before broader ownership transfer cases.

The promoted attribute ownership divest-if-wanted scenario and its standard
contract passed 4/4 focused CTests with both callback models. Its direct
evidence/mapping audit passed with no findings. The portable test remains
limited to standard ownership services and callbacks; provider and FOM
configuration stay in the adapter. No scenario IDs or promotion states
changed. Next verify unconditional attribute divestiture and its contract.

The promoted unconditional attribute divestiture scenario and its standard
contract passed 4/4 focused CTests with both callback models. The direct TCK
evidence/mapping audit passed; portable assertions retain the required
ownership-transfer callbacks and resulting attribute ownership state. No
scenario IDs or promotion states changed. Next verify the standard
query-attribute-ownership owner-report pair.

The promoted query-attribute-ownership owner-report scenario and its standard
contract passed 4/4 focused CTests under both callback models. Direct TCK
evidence and requirement mapping validation passed with no findings. No
scenario IDs or promotion states changed. Next verify the complementary
unowned-attribute query result pair.

The promoted query-attribute-ownership unowned-result scenario and its
standard contract passed 4/4 focused CTests under both callback models. The
direct evidence/mapping audit passed without findings. No scenario IDs or
promotion states changed. Next verify the RTI-owned attribute query-result
pair to complete the standard ownership-query triad.

The promoted query-attribute-ownership RTI-owned-result scenario and its
standard contract passed 4/4 focused CTests under both callback models. This
completes the owner/unowned/RTI-owned query triad: all three scenario-contract
pairs passed their direct evidence/mapping audits. No scenario IDs or
promotion states changed. Next verify the standard denied-release boundary.

The promoted attribute-ownership release-denied scenario and its standard
contract passed 4/4 focused CTests across evoked and immediate callbacks. Its
direct evidence/mapping audit passed with no findings; the denial is asserted
through standard service results and callbacks. No scenario IDs or promotion
states changed. Next verify the timestamped ownership-transfer Update/Reflect
pair.

The promoted timestamped attribute-update ownership-transfer scenario and
its standard contract passed 4/4 focused CTests with both callback models.
Its direct evidence/mapping audit passed without findings. No scenario IDs or
promotion states changed. Next run the broader standard ownership-service
boundary pair before moving to additional transfer variants.

The promoted resign-cancel-pending-ownership-acquisitions-action pair passed
4/4 installed-package CTests under GCC 15.2/Ninja with both callback models;
its direct evidence/mapping audit is clean. The synchronization-points pair
and explicit-set late-join pair then passed 8/8, and federation-save-restore,
callback-controls-save-restore, callback-controls-save-restore-failures, and
federation-save-restore-interlocks passed another 16/16. All six pairs passed
their direct evidence audits. This brings the focused installed-package gate
to 146 CTests. The resumed run added four timestamped save/restore pairs
(16/16) and revalidated `cpp-tck.object-name-reservation-lifecycle` plus its
contract (4/4), reaching 166. This run then passed
`cpp-tck.object-management-contract` (2/2), the attribute-value request
baseline pair (4/4), named-registration multi-recipient and local-delete pairs
(8/8), and the object-class attribute-value request pair (4/4), bringing the
focused installed-package gate to 184 CTests. All direct evidence/mapping
audits are clean. This run then passed the attribute-value-update-response
and multi-requester request/response pairs (8/8) and the ordinary multi-
attribute request/response pair (4/4), bringing the focused installed-package
gate to 196 CTests. The promoted QueryAttributeOwnership and
CancelAttributeOwnershipAcquisition report pairs then passed 8/8; the
ConfirmDivestiture service-report pair passed 4/4 in both callback models and
was promoted after direct evidence audit. The focused gate now totals 208
CTests. Catalog inventory is 1,010 scenarios (1,008 promoted, 2 candidate);
the official API audit covers all 164 RTIambassador methods and 56
FederateAmbassador callbacks, and Java parity remains 21/21. The ordinary
object-value request/response slice has green gates for instance and class
requests, multi-requester fan-out, multi-attribute values, response metadata,
and local deletion/named-recipient behavior. The Java batch-name-reservation
addition remains under the existing `java-tck.object-management` ID; its API
compile and catalog validation pass, but behavioral execution still needs an
external Java provider. ConfirmDivestiture process-endpoint parity is now
verified: the adapter-owned three-federate process fixture ran both promoted
report IDs under `HLA_EVOKED` and `HLA_IMMEDIATE` (4/4 direct results), and the
installed-package CTest gate passed the same pair under both callback models
(4/4). Reproduce that boundary gate with:

```text
python tools/run_cpp_tck.py --package-prefix <installed-package> --generator Ninja --cxx-compiler <mingw-g++> --scenario cpp-tck.service-report-confirm-divestiture --scenario cpp-tck.service-report-confirm-divestiture-contract --callback-model both --ownership-service-report-fixture <fixture-executable>
```

The same process fixture now verifies the already-promoted Query Attribute
Ownership and Cancel Attribute Ownership Acquisition report pairs. Successful
process calls emit their typed service reports through the standard reporting
route. All four scenario/contract IDs pass under both callback models: 8/8
installed-package CTests and 8/8 process results. Evidence is in
`out/mgw/evidence/ownership-service-report-fixed.json`; the Confirm Divestiture
regression remains green at 4/4 CTests and 4/4 process results in
`out/mgw/evidence/ownership-service-report-confirm-regression.json`.
Reproduce the full ownership service-report process gate with:

```text
python tools/run_cpp_tck.py --package-prefix <installed-package> --generator Ninja --cxx-compiler <mingw-g++> --scenario cpp-tck.service-report-query-attribute-ownership --scenario cpp-tck.service-report-query-attribute-ownership-contract --scenario cpp-tck.service-report-cancel-attribute-ownership-acquisition --scenario cpp-tck.service-report-cancel-attribute-ownership-acquisition-contract --scenario cpp-tck.service-report-confirm-divestiture --scenario cpp-tck.service-report-confirm-divestiture-contract --callback-model both --ownership-service-report-fixture <fixture-executable>
```

the C++ TCK still supplies the FOM, MIM, endpoint, and callback configuration
through its adapter inputs and contains no process-fixture dependency. Keep this
external-consumer evidence separate from embedded-only implementation claims.
The adapter-required `cpp-tck.federate-lost-mom-report` pair is now promoted.
`ProcessFederationService::connectionLost` captures the registry's standard
Federate-Lost routing plan before membership cleanup and projects the encoded
RTI-owned receive-order report through the process interaction path. The
portable base and contract scenarios passed 4/4 direct installed-package
executions across `HLA_EVOKED` and `HLA_IMMEDIATE`; candidate-evidence
validation reported no findings. The previously promoted connection-loss
cleanup pair also passed its 4/4 direct regression executions. This closes the
last candidate: the catalog now contains 1,010 promoted IDs and zero
candidates. Reproduce with the process-loss fixture via `tools/run_cpp_tck.py`
and the two scenario IDs. These adapter-required cases
run through the Python process adapter rather than standalone CTest selectors.
Provider, FOM, endpoint, fault injection, and callback configuration remain
adapter-owned; the portable TCK contains no fixture or private-provider code.

The promoted `cpp-tck.pending-alternate-time-advance-state` pair checks that a
pending TAR blocks Time Advance Request Available, Next Message Request
Available, Flush Queue Request, and a second TAR with the standard
`InTimeAdvancingState` exception; rejected calls do not deliver a grant, and
the original TAR completes after the regulator advances. Two fresh GCC
15.2/Ninja installed-package consumers each passed both callback-model tests
(4/4 total); focused evidence audits are clean. Evidence is in
`out/mgw/evidence/pending-advance-parity-20260929.json` and
`out/mgw/evidence/pending-advance-parity-b-20260929.json`. The catalog remains
at 1,020 promoted IDs and zero candidates; the Java catalog now contains 24
scenarios, including this mixed-advance interaction counterpart.

The promoted `cpp-tck.timestamped-interaction-mixed-advances` pair sends one
queued timestamped interaction to three constrained receivers using Flush
Queue, Time Advance Request Available, and Next Message Request Available. It
checks callback-before-grant ordering, payload/tag and producer identity,
timestamp/order/retraction metadata, grant times, and logical-time query
consistency. Two fresh GCC 15.2/Ninja installed-package consumers each passed
both callback-model tests (4/4 total), and both focused evidence audits were
clean. Evidence is in
`out/mgw/evidence/timestamped-interaction-baseline-a-20260929.json` and
`out/mgw/evidence/timestamped-interaction-baseline-b-20260929.json`. Its Java
counterpart compiles against the official API JAR and catalog validation passes;
runtime remains capability-gated until a Java provider adapter is configured.

The promoted `cpp-tck.timestamped-interactions` scenario now has a focused Java
counterpart for its delivered/queued retraction behavior. Two fresh MinGW 15.2 /
Ninja installed-package consumers each passed 2/2 focused CTests and 2/2 direct
scenario executions across both callback models (4/4 in each path overall),
and both focused evidence audits are clean. Evidence is in
`out/mgw/evidence/timestamped-interactions-a-20260929.json` and
`out/mgw/evidence/timestamped-interactions-b-20260929.json`. The Java source
compiles against the official API JAR and catalog validation passes at 26
scenarios; provider runtime remains capability-gated and unverified.

The promoted `cpp-tck.timestamped-attribute-update-alternate-advances` scenario
now covers Flush Queue, TARA, NMRA, and NMR. The NMR requester receives the
timestamp-five update, grants at five, then sends its own timestamp-seven update
with lookahead one while its logical time remains five. Its owned object and
attribute are adapter-FOM objects and the test cleans up with the standard
`CANCEL_THEN_DELETE_THEN_DIVEST` resignation action. The Java parity case mirrors
the same NMR/post-grant service sequence using standard update/reflection
callbacks.
The C++ scenario passed evoked and immediate callback modes (2/2) against the
installed package in
`out/mgw/tck-dse-ro-regional-20261016/early-nmr-attribute-update-green-20261016.json`.
The Java source compiles against the pinned 2025 API JAR; runtime remains
adapter-dependent.
Two fresh MinGW 15.2/Ninja installed-package consumers each passed 2/2 focused
CTests and 2/2 direct scenario executions across both callback models (4/4 in
each path overall); both evidence audits are clean. Evidence is in
`out/mgw/evidence/timestamped-attribute-alternate-a-20260929.json` and
`out/mgw/evidence/timestamped-attribute-alternate-b-20260929.json`. The Java
scenario compiles against the official API JAR and the catalog validates at 27
scenarios; its provider runtime remains unsupported and unverified.

The promoted `cpp-tck.timestamped-interaction-cross-producer-order` scenario
now has a Java focused-parity counterpart. Two fresh MinGW 15.2/Ninja
installed-package consumers each passed 2/2 focused CTests and 2/2 direct
scenario runs across both callback models (4/4 in each path overall); both
evidence audits are clean. Evidence is in
`out/mgw/evidence/timestamped-cross-producer-a-20260929.json` and
`out/mgw/evidence/timestamped-cross-producer-b-20260929.json`. The Java source
compiles against the official API JAR and catalog validation passes at 27
scenarios; Java provider runtime remains unsupported and unverified.

The promoted `cpp-tck.interaction-order-classification` pair closes the bounded
clause 8.1.4 interaction-order slice. At the same receiver, it proves that the
ordinary Send Interaction overload reaches only the receive-order callback,
then that the timestamped overload reaches the timestamped callback with exact
time/order/retraction metadata before its matching grant. Two independent
GCC 15.2/Ninja installed-package consumer trees each passed 4/4 focused CTests
across `HLA_EVOKED` and `HLA_IMMEDIATE` (8/8 total); both evidence audits were
clean. Evidence is in
`out/mgw/evidence/interaction-order-classification-a-20260929.json` and
`out/mgw/evidence/interaction-order-classification-b-20260929.json`. The
catalog now has 1,015 promoted IDs, zero candidates, and Java parity is 22/22.

The promoted `cpp-tck.attribute-update-order-classification` pair closes the
attribute-update counterpart of that clause 8.1.4 gap. At one receiver, an
ordinary update is confined to the receive-order callback with no timestamped
delivery; a later timestamped update is confined to the timestamped callback
with exact time/order/retraction metadata and reflection-before-grant. Two
independent GCC 15.2/Ninja installed-package consumer trees each passed 4/4
focused CTests across `HLA_EVOKED` and `HLA_IMMEDIATE` (8/8 total), and both
candidate evidence audits were clean. Evidence is in
`out/mgw/evidence/attribute-update-order-classification-a-20260929.json` and
`out/mgw/evidence/attribute-update-order-classification-b-20260929.json`. The
catalog now has 1,017 promoted IDs, zero candidates, and Java parity remains
22/22.

The promoted `cpp-tck.object-removal-order-classification` pair closes the
object-removal counterpart of the clause 8.1.4 classification gap and checks
the asynchronous-delivery gate in clause 8.15.3. With the receiver time
constrained and asynchronous delivery disabled, one ordinary delete remains
held until `enableAsynchronousDelivery`. After delivery is disabled again, a
second ordinary delete remains held until time advance; the timestamped delete
and held receive-order delete are both observed at that receiver, with exact
time/order/retraction metadata and the timestamped removal before its matching
grant. Two independent GCC 15.2/Ninja installed-package consumer trees each
passed 6/6 focused CTests across `HLA_EVOKED` and `HLA_IMMEDIATE` (12/12 total),
including the Java-parity runner alias, and both evidence audits were clean.
Evidence is in
`out/mgw/evidence/object-removal-order-classification-a-20260929.json` and
`out/mgw/evidence/object-removal-order-classification-b-20260929.json`. The
catalog now has 1,020 promoted IDs, zero candidates, and the Java catalog has
24 scenarios. The earlier timeout was expected with asynchronous delivery disabled;
the receiver's enable-asynchronous-delivery and time-advance release paths are
now explicit assertions. The official API surface audit confirms all 164
`RTIambassador` methods and all 56 `FederateAmbassador` callbacks are present in
the portable C++ TCK catalog and source.

The shared `java-tck.timestamped-object-removal` runner alias also passed both
callback models in two independent installed-package consumer trees (4/4 focused
CTests as part of the 12/12 total). The Java implementation compiles against
the official 1516.1-2025 API, but remains unsupported until a Java provider and
FOM adapter supply behavioral evidence.

The pinned IEEE 1516.1-2025 clause-8 requirement
`requirement-candidate-content-clauses-08-time-management-page-178-l15-2`
states that logical time is not advanced until the corresponding Time Advance
Grant or Flush Queue Grant service invocation. `cpp-tck.time-advance-contract`
now queries both federates under `HLA_EVOKED` while their requests are pending
and verifies that neither logical time has changed. Two independent GCC 15.2 /
Ninja installed-package consumers passed both callback models (4/4 focused
CTest cases total); direct-run JSON and JUnit evidence are in
`out/mgw/evidence/time-advance-contract-{a,b}-20261010.{json,xml}`. This is
portable standard-API evidence against Umbra's embedded provider, not external
conformance certification.

The cataloged `cpp-tck.timestamped-interaction-mixed-advances` scenario was
also verified without source changes against the same two independent package
consumers. Both `HLA_EVOKED` and `HLA_IMMEDIATE` passed in each consumer (4/4
focused CTests total); the five referenced timestamped-interaction and advance
Requirements-Lab contracts all validate against the pinned bundle. Its
direct-run JSON and JUnit artifacts are in
`out/mgw/evidence/timestamped-interaction-mixed-advances-{a,b}-20261010.{json,xml}`.

The portable `cpp-tck.modify-lookahead-contract` now checks the gradual
three-epsilon to one-epsilon decrease over successive grants and the zero
lookahead boundary. The embedded grant commit preserves an exclusive timestamp
floor when a deferred zero becomes active. Two fresh GCC 15.2/Ninja consumers
passed both callback models (4/4 CTests each); direct JSON/JUnit audits and the
1,020-scenario catalog audit are clean. API and clause-8.20.4 requirement
contracts validate against the pinned bundle. Build history records 40.85s and
36.39s compile times for the TCK translation unit; the quality capture still
reports six pre-existing source-size blockers.

The `cpp-tck.modify-lookahead-service-report-contract` case now observes the
accepted deferred lower-lookahead request through the standard
`HLAreportServiceInvocation` interaction, verifies its service/argument/result
records and federate identity, and confirms the active lookahead is unchanged
until advancement. Its pinned Requirements Lab contracts and 1,021-case
catalog validate. Both callback models passed in two fresh GNU 15.2/Ninja
installed-package consumers (2/2 focused CTests each). This is local Umbra
package evidence, not external-provider certification; the scenario is
explicitly marked as having no Java counterpart.

The timestamped interaction mixed-advance scenario and standard-contract
companion passed in two fresh GNU 15.2/Ninja consumers of the October 10
installed package. Both callback models passed in each consumer (4/4 focused
CTest cases per consumer); direct JSON/JUnit, the 1,021-case catalog, Java
parity, and standard API-surface audits validate. The Java counterpart is
`java-tck.timestamped-interaction-mixed-advances`. This is local package
evidence, not external-provider certification.

The timestamped interaction Flush Queue/future-input pair also passed without
source changes in two fresh GNU 15.2/Ninja consumers of the October 10
installed package, under both callback models (4/4 focused CTests per
consumer). The direct outputs are
`out/mgw/cpp-tck-flush-future-input-{a,b}-20261010.{json,xml}`; both validate
against the 1,021-case catalog. Its API-reference contract was repaired to
name the exact official timestamped Send Interaction signature, and the
pinned contract check passes. This remains local package evidence, not
external-provider certification.

The timestamped interaction TSO-designator terminalization, cross-producer
ordering, and retraction-fanout pairs also passed in two independent GNU
15.2/Ninja consumers, with both callback models green (4/4 focused CTests per
consumer per pair). Direct JSON/JUnit artifacts are retained under
`out/mgw/cpp-tck-{tso-terminalization,cross-producer-order,retraction-fanout}-{a,b}-20261010.{results.json,junit.xml}`
and validate against the 1,021-scenario catalog. Cross-producer ordering
resolves to Java parity ID `java-tck.timestamped-interaction-cross-producer-order`.
The three API-reference contracts were corrected to the exact standard
timestamped Send Interaction declaration and validate against the pinned Lab
bundle; no upstream resync occurred.

Next bounded handoff: verify
`cpp-tck.timestamped-interaction-no-fanout` and its
standard-contract companion in two independent installed-package consumers,
preserving both callback models and any declared Java parity link.
Keep the TCK provider-neutral and do not resync unchanged Requirements Lab
inputs.

The timestamped interaction no-fan-out pair also passed directly using the
already-built MinGW consumer, with both callback models (4/4 scenario
executions); focused result validation is green. No configure or build was
performed for that reuse check. The timestamped interaction source-resignation
pair and its fan-out companion then passed from the same consumer, with both
callback models (8/8 scenario executions total) and valid focused evidence.
Both scenario pairs retain exact Java parity links. Subsequent focused runs
also passed the timestamped interaction Time Regulation and Time Constrained
re-enable pairs, Flush Queue/future-input, TARA/TAR equal-time parity cases,
TSO terminalization, and cross-producer ordering (28/28 executions total).
The TARA equal-time catalog description and requirements contract now clearly
distinguish a later equal-time arrival after grant from the separate
already-queued equal-time-before-grant rule; the Java and C++ scenario IDs
continue to represent the same later-arrival behavior.

Timestamped directed-interaction verification also advanced: the general
directed interaction pair passed (4/4), retraction and fan-out pairs passed
(8/8), and source-resignation, immediate source-resignation, both time-role
re-enable pairs, TAR/NMR, and derived-object-target pairs passed (28/28).
The initial directed alternate-advances run failed both callback models because
it placed the TARA target exactly at the directed TSO timestamp without a
portable observation that the TSO was queued before the request. That equality
case has been removed from this scenario: TARA now requests time 5 for a TSO at
time 3, establishing the strict-before boundary. The Java twin uses the same
timestamps and grant assertions; the separate equal-boundary interaction case
retains its distinct semantics. The producer's TAR(2) grant is observed before
the receiver requests TARA, ensuring the message is eligible at the source
before alternate advances begin. The corrected pair passed under both callback
models against the October 14 installed package; focused result validation and
Java compilation against the pinned 2025 API also pass. Evidence is
`out/mgw/cpp-tck-integrated-20261015/timestamped-directed-alternate-advances-strict-boundary-20261015.json`
with matching JUnit output. The earlier failed result remains diagnostic only.
These are local adapter witnesses, not interoperability or conformance
evidence.

The timestamped-interaction Time Regulation disable/re-enable scenario and its
standard-contract twin passed both callback models (4/4 executions) against the
October 14 installed package. Focused JSON/JUnit validation is green in
`out/mgw/cpp-tck-integrated-20261015/timestamped-interaction-regulation-reenable-20261016.json`.
The Java parity source compiled against the pinned 2025 API JAR, and the
catalog links resolve. This verifies only the local adapter profile; Java
provider runtime, external interoperability, and conformance are not claimed.

The paired Time Constrained disable/re-enable case then passed with its standard
contract twin under both callback models (4/4); the linked Java scenario source
compiled against the pinned API. Its standard contract now carries the exact
Requirements Lab API-surface mapping and passes the Lab contract check. The
adjacent timestamped interaction Flush Queue future-input pair also passed in
both callback models (4/4), with focused evidence at
`out/mgw/cpp-tck-integrated-20261015/timestamped-interaction-fqr-future-input-20261016.json`;
its standard contract and the two Time Regulation changed-lookahead contracts
match the pinned bundle. These are local installed-package witnesses only.

The promoted timestamped-interaction publication-precondition pair and its
standard-contract twin verify that a published timestamped send returns a valid
retraction handle, then that the same service throws
`InteractionClassNotPublished` after unpublication without generating a
callback for the rejected call. Both callback models passed (4/4 executions)
against the October 14 installed package; focused JSON/JUnit and catalog
validation pass. Evidence is
`out/mgw/cpp-tck-integrated-20261015/timestamped-interaction-publication-transition-20261016.json`
with matching JUnit output. Its Java parity scenario compiles against the
pinned 2025 API, but Java provider runtime evidence remains pending. The
requirements/API contracts match the pinned Requirements Lab bundle. Neither
test claims post-republication delivery or timestamped ordering. These are
local adapter witnesses, not external provider certification or conformance
evidence.

A fresh timestamped-interaction lifecycle regression passed the core interaction
and retraction case, retraction fan-out, and source-resignation single- and
multi-recipient cases, including all four standard-contract twins, under both
callback models (16/16 executions). Focused evidence validation is green in
`out/mgw/cpp-tck-integrated-20261015/timestamped-interaction-lifecycle-regression-20261015.json`
with matching JUnit output. The Java TCK compiles against the pinned 2025 API
JAR, and the shared scenario IDs retain Java parity links. Results are local
installed-package witnesses only.

The ordinary timestamped-interaction alternate-advance regression then passed
its mixed FQR/TARA/NMRA case and separate equal-boundary TAR and later-arrival
TARA cases, including all three standard-contract twins, under both callback
models (12/12 executions). Focused evidence validation is green in
`out/mgw/cpp-tck-integrated-20261015/timestamped-interaction-time-boundaries-full-20261015.json`
with matching JUnit output. The Java TCK rebuilt against the pinned 2025 API
JAR; its shared scenario IDs retain parity links to these C++ cases. These are
local installed-package witnesses, not interoperability or conformance
evidence.

The custom-transport directed-interaction alternate-advance scenario and its
standard-contract twin now pass both callback models (4/4 executions). The
adapter-supplied rich FOM declares the custom transport, and the case verifies
that transport identity alongside target, timestamp/order, retraction, and
grant behavior. Its TARA target is strictly later than the TSO timestamp, and
the producer's pre-message TAR grant is observed before recipient requests.
Focused evidence validation is green in
`out/mgw/cpp-tck-integrated-20261015/custom-transport-directed-advances-20261015.json`
with matching JUnit output. The Java parity twin compiles against the pinned
2025 API JAR; both remain adapter-local evidence, not interoperability or
conformance results.

The earlier FQR/timed-save `InvalidLogicalTime` diagnostic is no longer
reproducible against the current MinGW installed-package build. The promoted
primary/contract pair passes under both callback models with
`HLAinteger64Time` and `HLAfloat64Time` (8 executions total); current JSON/JUnit
evidence is in
`out/mgw/cpp-tck-fom-merge-config-20261020/fqr-timed-save-both-models-integer64-20261020.{json,xml}`
and
`out/mgw/cpp-tck-fom-merge-config-20261020/fqr-timed-save-both-models-float64-20261020.{json,xml}`.
Both result files pass `cpp_tck.py` validation. This remains bounded evidence
for FQR's actual/optimistic times and timed-save callback ordering, not a
provider-independent conformance result; the 2026-10-16 diagnostic is
historical, not current status. No Java provider-runtime result is claimed.

The timestamped Send Interaction / preferred RECEIVE-order conversion scenario
and its standard-contract twin passed against the installed package under both
callback models (4/4 executions). The scenario verifies that the supplied
logical time is retained, delivery uses timestamped callback metadata with
RECEIVE sent/received order, and no retraction handle is returned. Focused
evidence is `out/mgw/tck-dse-ro-regional-20261016/preferred-receive-conversion-verified-20261016.json`
with matching JUnit output. The Java parity source compiles against the
official IEEE 1516.1-2025 API JAR, and the Java catalog/source-purity validator
passes. These results are local adapter witnesses only.

The asynchronous-delivery/TSO-exclusion scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/asynchronous-delivery-tso-exclusion-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity validation are green. This verifies scenario execution
only; no Java provider-runtime or cross-RTI interoperability result is claimed.

The ordinary timestamped attribute-update scenario and its standard-contract
twin also passed against the installed package under both callback models
(4/4 executions). Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-attribute-update-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation passed; the Java TCK
catalog/source-purity validator passed, and the Java TCK compiled against the
pinned official API JAR. This is adapter-local execution evidence, not a Java
runtime or cross-RTI interoperability result.

The timestamped object-deletion/removal scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-object-deletion-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation is green, and the
scenario retains its Java parity entry; no Java provider-runtime result is
claimed.

The Time Granted `Send Message` state-preservation scenario and its standard
contract twin passed against the installed package under both callback models
(4/4 executions). The focused case verifies a receive-order interaction can
be delivered while the sender remains at logical time 10 with one grant, then
the sender can request and receive grant 20. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/send-message-time-state-preservation-granted-verified-20261016.json`
with matching JUnit output. The claim is limited to the Time Granted state and
ordinary Send Message; no Java provider-runtime or broader state/service-family
result is claimed.

Eighteen additional standard slices passed as scenario/contract pairs under
both callback models (72/72 executions): ordinary interaction subscription;
object/attribute/update-rate lookup success and failure; ordinary attribute
update success and failure; Request Attribute Value Update; ownership query
and acquisition cancellation; timestamped attribute-update failure; object
deletion success and failure; federate/object-class lookup success and
failure; interaction/parameter lookup success and failure; federation MOM
save-status; the standard-invalid FOM input corpus; and post-resignation
service boundaries. The result JSON files are, respectively,
`service-report-interaction-subscription-verified-20261016.json`,
`service-report-object-attribute-update-rate-lookups-verified-20261016.json`,
`service-report-object-attribute-update-rate-lookup-failures-verified-20261016.json`,
`service-report-attribute-update-verified-20261016.json`,
`service-report-attribute-update-failure-verified-20261016.json`,
`service-report-request-attribute-value-update-verified-20261016.json`,
`service-report-query-attribute-ownership-verified-20261016.json`,
`service-report-cancel-attribute-ownership-acquisition-verified-20261016.json`,
`service-report-timestamped-attribute-update-failure-verified-20261016.json`,
`service-report-delete-object-instance-verified-20261016.json`,
`service-report-delete-object-instance-failure-verified-20261016.json`,
`service-report-federate-object-class-lookups-verified-20261016.json`,
`service-report-federate-object-class-lookup-failures-verified-20261016.json`,
`service-report-interaction-parameter-lookup-failures-verified-20261016.json`,
`service-report-interaction-parameter-lookups-verified-20261016.json`,
`federation-mom-save-status-verified-20261016.json`,
`fom-standard-invalid-input-corpus-verified-20261016.json`, and
`post-resignation-service-boundaries-verified-20261016.json`, all in
`out/mgw/tck-dse-ro-regional-20261016/`. Every focused C++ result
validation passed; Java catalog validation passed, with no Java
provider-runtime result claimed.

Two process-adapter automatic-resignation pairs passed under both callback
models (8/8 executions): automatic resignation with the delete-objects
directive, and automatic unconditional divestiture. Each used the existing
current-process fixture; the standard TCK executable receives only adapter-
supplied endpoint, FOM, time, callback, and scenario configuration. Separate
scenario and contract evidence is in
`automatic-resign-directive-delete-objects-adapter-verified-20261016.json`,
`automatic-resign-directive-delete-objects-contract-adapter-verified-20261016.json`,
`connection-loss-automatic-unconditional-divestiture-adapter-verified-20261016.json`,
and
`connection-loss-automatic-unconditional-divestiture-contract-adapter-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`. All four focused C++ result
validations and the Java catalog validation passed; no Java provider-runtime
result is claimed.

The asynchronous-delivery controls and callback-servicing scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/asynchronous-delivery-verified-20261016.json`
with matching JUnit output. This is the ordinary asynchronous-delivery service
contract; the separate async-versus-TSO boundary evidence is recorded above.
Java parity is cataloged, but no Java provider-runtime result is claimed.

The asynchronous-delivery backlog check now queues three distinct receive-order
interactions before enabling asynchronous delivery and requires all three to
arrive exactly once with their payload and tags intact. The scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). Evidence is
`out/mgw/tck-dse-ro-regional-20261016/asynchronous-delivery-three-message-backlog-20261016.json`
with matching JUnit output. C++ catalog/result and Java catalog/source-purity
validation pass, and the Java parity source compiles against the pinned API;
no Java provider-runtime result is claimed.

The timestamped-interaction Flush Queue future-input scenario and its standard
contract twin passed against the installed package under both callback models
(4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-interaction-flush-queue-future-input-verified-20261016.json`
with matching JUnit output. The case verifies future timestamped delivery
before the Flush Queue grant, frontier metadata, and the post-grant send bound.
C++ catalog/result validation and Java catalog/source-purity checks passed;
Java parity is cataloged, but no Java provider-runtime result is claimed.

The timestamped-interaction TSO retraction-designator terminalization scenario
and its standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-interaction-tso-designator-terminalization-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The timestamped-interaction TAR equal-boundary scenario and its standard
contract twin passed against the installed package under both callback models
(4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-interaction-tar-equal-boundary-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The first 2026-10-17 TARA equal-boundary run failed and remains historical
evidence only; its filename does not imply a pass. The current-source fix keeps
an equal-time TSO eligible when it arrives after a TARA grant, so a later
TARA request can deliver it before its own grant. The primary and contract
scenarios now pass under both callback models (4/4 executions). Evidence is
`out/mgw/cpp-tck-time-constrained-retains-queued-tso-20261020/tara-equal-late-current-source-evoked-20261020.json`
for the focused HLA_EVOKED check and
`out/mgw/cpp-tck-time-constrained-retains-queued-tso-20261020/page185-l14-five-service-current-source-20261020.json`
for the full mapped service matrix. This is not a Java-runtime or provider-
conformance claim.

The timestamped-interaction retraction-fan-out scenario and its standard
contract twin passed against the installed package under both callback models
(4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-interaction-retraction-fanout-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped-interaction no-fan-out scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-interaction-no-fanout-verified-20261016.json`
with matching JUnit output. The test verifies valid send/retraction handles
and terminal retraction behavior without eligible recipient fan-out. C++
catalog/result validation and Java catalog/source-purity checks passed; Java
parity is cataloged, but Java provider runtime was not tested.

The timestamped-interaction publication/send-transition scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). It verifies timestamped send while published
and `InteractionClassNotPublished` after unpublishing, with no recipient
callback from the rejected send. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-interaction-publication-send-transition-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped-interaction source-resignation scenario and its standard
contract twin passed against the installed package under both callback models
(4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-interaction-source-resignation-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped directed-interaction immediate-source-resignation scenario
and its standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-interaction-immediate-source-resignation-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped directed-interaction retraction scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-interaction-retraction-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped directed-interaction TAR/NMR scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-interaction-tar-nmr-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped directed-interaction retraction-fanout scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-interaction-retraction-fanout-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped directed-interaction source-resignation fan-out scenario and
its standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-interaction-source-resignation-fanout-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped directed-interaction source-resignation scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-interaction-source-resignation-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped directed-interaction Time Constrained re-enable scenario and
its standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-interaction-reenable-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped directed-interaction Time Regulation re-enable scenario and
its standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-interaction-regulation-reenable-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but Java
provider runtime was not tested.

The timestamped-interaction cross-producer order scenario and its standard
contract twin passed against the installed package under both callback models
(4/4 executions). The first attempt timed out because the C++ fixture set
`timeSeven` to initial + one epsilon while the Java parity case and expected
ordering use initial + seven; the fixture is corrected to seven. Final focused
evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-interaction-cross-producer-order-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; no Java provider-runtime result is
claimed.

The mixed-order attribute passel retraction scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). This is adapter-local API behavior evidence for preserving the
already-delivered receive-order attribute while retracting the queued
timestamp-order effect; the referenced contract remains experimental and this
run is not conformance evidence. Focused results are
`out/mgw/tck-dse-ro-regional-20261016/mixed-order-attribute-passel-retraction-verified-20261016.json`
with matching JUnit output. Java parity compiles against the pinned official
API, but no Java provider-runtime result is claimed.

The timestamped directed-interaction derived-object target scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). It exercises timestamped directed delivery
to a target object in a derived class, including the target identity and
callback metadata. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-interaction-derived-object-target-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The foundational timestamped directed-interaction scenario and its standard
contract twin passed against the installed package under both callback models
(4/4 executions). The cases exercise directed publication/subscription,
recipient selection, timestamped delivery, invalid target/handle boundaries,
and retraction. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-interactions-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The timestamped directed-interaction delay-subscription-evaluation scenario
and its standard-contract twin passed against the installed package under
both callback models (4/4 executions). The cases verify that a queued directed
interaction is re-evaluated at the time-constrained grant boundary after
subscription removal, using the standard switch. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/delay-subscription-evaluation-timestamped-directed-interaction-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ordinary directed-interaction mixed-subscription fan-out scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify class-scoped delivery to
the appropriate by-ownership and universal subscribers, including recipient
independence. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/directed-interaction-mixed-subscription-fanout-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ordinary directed-interaction multi-recipient FIFO scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify that two universal
subscribers independently receive the producer's directed interactions in
order. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/directed-interaction-multi-recipient-fifo-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ordinary directed-interaction target-lifecycle scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases fence directed delivery across
subscription removal, unpublication, and target-object deletion. Focused
evidence is
`out/mgw/tck-dse-ro-regional-20261016/directed-interaction-target-lifecycle-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ordinary directed-interaction derived-object-target scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify delivery to a target
registered in a derived object class, including discovery and parameter
delivery. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/directed-interaction-derived-object-target-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The directed-interaction callback-control scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). The cases verify callback suppression while disabled and delivery
after callbacks are re-enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-directed-interaction-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ordinary attribute-update callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify reflection suppression
while callbacks are disabled and delivery after callbacks are enabled and
serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-attribute-update-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ordinary object-removal callback-control scenario and its standard-
contract twin passed against the installed package under both callback models
(4/4 executions). The cases verify removal callback suppression while
callbacks are disabled and release after callbacks are enabled and serviced.
Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-object-removal-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ordinary object-discovery callback-control scenario and its standard-
contract twin passed against the installed package under both callback models
(4/4 executions). The cases verify discovery callback suppression while
callbacks are disabled and release after callbacks are enabled and serviced.
Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-object-discovery-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The successful object-name-reservation callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify that reservation-success
callbacks remain gated while disabled and are released when callbacks are
enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-object-name-reservation-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The failed object-name-reservation callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify that failed-reservation
callbacks remain gated while disabled and are released after callbacks are
enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-object-name-reservation-failure-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The multiple object-name-reservation callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify that batched successful
and failed reservation callbacks remain gated while disabled and are released
when callbacks are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-multiple-object-name-reservation-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The declaration-relevance advisory callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases cover object-registration and
interaction relevancy callbacks while declarations are disabled and after
they are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-declaration-advisories-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The attribute-relevance advisory callback-control scenario and its standard-
contract twin passed against the installed package under both callback models
(4/4 executions). The cases cover per-object attribute relevance and update-
rate advisories while callbacks are disabled and after they are enabled and
serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-attribute-relevance-advisories-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The attribute-value-update-request callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify that the standard
request-to-update callback is gated while callbacks are disabled and released
after callbacks are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-attribute-value-request-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The auto-provide callback-control scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). The cases verify attribute-value request behavior under the
adapter-supplied standard auto-provide switch while callbacks are disabled and
after they are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-auto-provide-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The attribute-ownership assumption callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify that the assumption request
and its callback remain gated while callbacks are disabled and are released
after callbacks are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-ownership-assumption-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ownership-unavailable callback-control scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). The cases verify that the ownership-unavailable callback is
gated while callbacks are disabled and released after callbacks are enabled
and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-ownership-unavailable-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ownership release-request callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify that a release-request
callback is gated while callbacks are disabled and released after callbacks
are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-ownership-release-request-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ownership acquisition-cancellation callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify the cancellation outcome
and associated callback gating/release through the standard ownership API.
Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-ownership-acquisition-cancellation-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ownership release-denied callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify release-denied callback
gating and delivery when callbacks are enabled and serviced. Focused evidence
is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-ownership-release-denied-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ownership-acquisition-notification callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify the ownership release
request/acquisition flow and gate the acquisition-notification callback until
callbacks are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-ownership-acquisition-notification-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ownership-divestiture-confirmation callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify the divestiture
confirmation outcome and callback gating/release using the standard ownership
API. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-ownership-divestiture-confirmation-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The ownership-query callback-control scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). The cases verify ownership-query callbacks remain gated while
disabled and are released when callbacks are enabled and serviced. Focused
evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-ownership-query-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The synchronization callback-control scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). The cases verify synchronization registration, announcement,
achievement, and completion callbacks are gated while disabled and released
after callbacks are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-synchronization-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The time-advance callback-control scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). The cases verify time-advance grant delivery is gated while
callbacks are disabled and released after callbacks are enabled and serviced.
Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-time-advance-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The save/restore callback-control scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). The cases verify standard save/restore status callbacks remain
gated while disabled and are delivered after callbacks are enabled and
serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-save-restore-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The save/restore failure callback-control scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). The cases verify failed-save/restore status callbacks remain
gated while callbacks are disabled and are delivered after callbacks are
enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-save-restore-failures-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The restore-request-failure callback-control scenario and its standard-
contract twin passed against the installed package under both callback models
(4/4 executions). The cases verify a failed restore-request callback remains
gated while callbacks are disabled and is delivered after callbacks are
enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-restore-request-failure-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The timestamped attribute-update callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify timestamped reflections
remain gated while callbacks are disabled and are delivered after callbacks
are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-timestamped-attribute-update-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The timestamped regional-interaction callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify a queued timestamped
regional interaction and its callback metadata/retraction boundaries remain
gated while callbacks are disabled and are serviced after callbacks are
enabled. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-timestamped-regional-interaction-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The timestamped object-removal callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify timestamped deletion and
removal notification callbacks remain gated while callbacks are disabled and
are delivered after callbacks are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-timestamped-object-removal-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The timestamped-retraction callback-control scenario and its standard-
contract twin passed against the installed package under both callback models
(4/4 executions). The cases verify request-retraction callbacks remain gated
while disabled and are delivered after callbacks are enabled and serviced.
Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-timestamped-retraction-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The transportation callback-control scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). The cases verify standard transportation reports and
confirmations remain gated while callbacks are disabled and are delivered
after callbacks are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-transportation-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The federation-report callback-control scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). The cases verify federation execution/member report callbacks
remain gated while disabled and are delivered after callbacks are enabled and
serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-federation-reports-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The attribute-scope advisory callback-control scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The cases verify scope advisories and stale
scope callback behavior are gated while disabled and delivered after callbacks
are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-attribute-scope-advisories-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The Flush Queue grant callback-control scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). The cases verify Flush Queue grants and queued timestamped
interaction delivery remain gated while callbacks are disabled and are
serviced after callbacks are enabled. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-flush-queue-grant-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The available-time-advance callback-control scenario and its standard-
contract twin passed against the installed package under both callback models
(4/4 executions). The cases verify Time Advance Request Available and Next
Message Request Available callbacks remain gated while disabled and are
delivered after callbacks are enabled and serviced. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/callback-controls-available-time-advance-callbacks-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The federation listing-services scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). The cases verify federation-execution and member listing reports,
including absent-execution reporting across callback boundaries. Focused
evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-list-services-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The multiple-federation-executions lifecycle scenario and its standard-
contract twin passed against the installed package under both callback models
(4/4 executions). The cases verify one application can create and join
multiple federates across separate executions, resign, reuse the ambassador,
and tear down the executions. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-application-multiple-executions-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The timestamped interaction source-resignation fan-out scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-interaction-source-resignation-fanout-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The broad synchronization-point scenario and its contract ID passed against
the installed package under both callback models (4/4 executions). Focused
evidence is
`out/mgw/tck-dse-ro-regional-20261016/synchronization-point-contract-verified-20261016.json`
with matching JUnit output. The contract ID intentionally invokes the same
portable synchronization scenario, so this is evidence for both catalog IDs,
not an independent duplicate implementation. C++ catalog/result validation
and Java catalog/source-purity checks passed; Java parity is cataloged, but no
Java provider-runtime result is claimed.

The explicit synchronization-set late-join scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). The focused C++ source is in `src/portable_tck.cpp`; it verifies
registration and announcement metadata, rejects achievement by a late joiner
excluded from the set, and completes the barrier with the included member.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/synchronization-point-explicit-set-late-join-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity is cataloged, but no Java
provider-runtime result is claimed.

The timestamped-attribute sender-regulation transition scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-attribute-sender-regulation-transition-verified-20261016.json`
with matching JUnit output. This remains adapter-local behavior evidence; the
Java parity scenario compiles against the pinned official API, but no Java
provider-runtime result is claimed.

The queued timestamped attribute-update retraction scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-attribute-update-queued-passel-retraction-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation is green; the Java
parity scenario compiles against the pinned API, with no Java provider-runtime
result claimed.

The timestamped object-deletion no-fanout scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). The case verifies retraction when no recipient is eligible and
reconstitution of the object's active state. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-object-deletion-no-fanout-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation passed; the Java
parity source compiles against the pinned API, with no Java provider-runtime
result claimed.

The timestamped object-deletion tombstone reuse scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-object-deletion-tombstone-verified-20261016.json`
with matching JUnit output. The result is adapter-local behavior evidence;
Java parity compiles against the pinned official API, but Java provider runtime
remains unverified.

The joined-owner timestamped object-deletion retraction scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). The case exercises ownership handoff,
resignation with cancellation, and retraction/reconstitution for the remaining
joined owner. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-object-deletion-retraction-joined-owners-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; the Java parity source compiles against
the pinned API, with no Java provider-runtime result claimed.

The timestamped object-deletion mixed-advances scenario and its standard
contract twin passed against the installed package under both callback models
(4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-object-deletion-mixed-advances-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation passed; the Java
parity source compiles against the pinned official API, but no Java
provider-runtime result is claimed.

The timestamped object-deletion Time Regulation re-enable scenario and its
standard-contract twin passed against the installed package under both
callback models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-object-deletion-regulation-reenable-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity compiles against the pinned
API, but no Java provider-runtime result is claimed.

The timestamped object-deletion source-resignation fan-out scenario and its
standard-contract twin passed against the installed package under both callback
models (4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-object-deletion-source-resignation-fanout-verified-20261016.json`
with matching JUnit output. C++ catalog/result validation and Java
catalog/source-purity checks passed; Java parity compiles against the pinned
API, but no Java provider-runtime result is claimed.

The unnamed federation-join overload scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). They verify generated federate-name round-trip, federation member
reporting, named-join control membership, handle/name lookups, resignation,
and cleanup. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/unnamed-join-overload-verified-20261016.json`
with matching JUnit output. The Java parity scenario is
`java-tck.unnamed-join-overload`; C++ result validation and Java catalog
validation passed, but no Java provider-runtime result is claimed.

The federate lookup lifecycle scenario and its standard-contract twin passed
against the installed package under both callback models (4/4 executions).
They cover standard handle/name lookup boundaries across federate membership
and resignation. Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-lookup-lifecycle-verified-20261016.json`
with matching JUnit output. C++ result and Java catalog validation passed;
Java provider-runtime execution is not claimed.

The explicit-MIM federation-creation scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). They verify adapter-supplied standard MIM composition, shared
declaration handles, and preservation of ordinary FOM declarations. Focused
evidence is
`out/mgw/tck-dse-ro-regional-20261016/explicit-mim-creation-verified-20261016.json`
with matching JUnit output. The Java parity catalog entry is
`java-tck.explicit-mim-creation`; no Java provider-runtime result is claimed.

The federation MOM current-FDD scenario and its standard-contract twin passed
against the installed package under both callback models (4/4 executions).
Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-mom-current-fdd-verified-20261016.json`
with matching JUnit output. C++ result and Java catalog validation passed;
Java provider-runtime execution is not claimed.

The static federation MOM identity scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-mom-static-identity-verified-20261016.json`
with matching JUnit output. C++ result and Java catalog validation passed;
Java provider-runtime execution is not claimed.

The static federation MOM switches scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-mom-static-switches-verified-20261016.json`
with matching JUnit output. C++ result and Java catalog validation passed;
Java provider-runtime execution is not claimed.

The federation MOM federate-roster scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). They check roster updates on federate join and resignation.
Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-mom-federates-in-federation-verified-20261016.json`
with matching JUnit output. C++ result and Java catalog validation passed;
Java provider-runtime execution is not claimed.

The federation MOM FOM-module designator-list scenario and its standard-
contract twin passed against the installed package under both callback models
(4/4 executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-mom-fom-module-designator-list-verified-20261016.json`
with matching JUnit output. C++ result and Java catalog validation passed;
Java provider-runtime execution is not claimed.

The federation MOM content-report scenario and its standard-contract twin
passed against the installed package under both callback models (4/4
executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-mom-content-reports-verified-20261016.json`
with matching JUnit output. C++ result validation and Java catalog validation
passed; Java provider-runtime execution is not claimed.

The ordinary interaction service-report scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-interaction-verified-20261016.json`
with matching JUnit output. C++ result validation and Java catalog validation
passed; Java provider-runtime execution is not claimed.

The federation-resignation service-report scenario and its standard-contract
twin passed against the installed package under both callback models (4/4
executions). Focused evidence is
`out/mgw/tck-dse-ro-regional-20261016/service-report-resign-federation-execution-verified-20261016.json`
with matching JUnit output. C++ result validation and Java catalog validation
passed; Java provider-runtime execution is not claimed.

Two standalone Java-parity service-report scenarios passed under both callback
models (2/2 each): Query GALT, evidenced by
`out/mgw/tck-dse-ro-regional-20261016/service-report-query-galt-verified-20261016.json`,
and Next Message Request Available boundary reporting, evidenced by
`out/mgw/tck-dse-ro-regional-20261016/service-report-next-message-request-available-verified-20261016.json`.
Focused C++ validation and Java catalog validation passed; these are standalone
scenarios, not contract-twin pairs.

The adapter-managed federate-lost MOM report scenario and contract twin passed
under both callback models (4/4). The process-loss adapter and existing fixture
were used; the portable TCK itself remains independent of fixture code.
Evidence is split between
`out/mgw/tck-dse-ro-regional-20261016/federate-lost-mom-report-adapter-verified-20261016.json`
and
`out/mgw/tck-dse-ro-regional-20261016/federate-lost-mom-report-contract-adapter-verified-20261016.json`.
Both focused results and the Java catalog validated; Java provider-runtime
execution is not claimed.

The following five service-report scenario/contract pairs each passed under
both callback models (4/4 per pair), with matching JUnit evidence:
`service-report-receive-order-interaction-verified-20261016.json`,
`service-report-timestamped-directed-interaction-verified-20261016.json`,
`service-report-timestamped-attribute-update-verified-20261016.json`,
`service-report-timestamped-object-deletion-verified-20261016.json`, and
`service-report-interaction-failure-verified-20261016.json`, all under
`out/mgw/tck-dse-ro-regional-20261016/`.

Five more pairs passed under both callback models (4/4 each): successful
regional interaction, regional interaction subscription, object-attribute
declaration, and directed-interaction declaration/publication. Their result
files are
`service-report-regional-interaction-verified-20261016.json`,
`service-report-regional-interaction-subscription-verified-20261016.json`,
`service-report-object-attribute-declaration-verified-20261016.json`,
`service-report-directed-interaction-declaration-verified-20261016.json`,
and
`service-report-directed-interaction-publication-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`. Each focused C++ evidence
validation passed. Java catalog validation passed; no Java provider-runtime
result is claimed.

Twelve additional standard service-report scenario/contract pairs passed
under both callback models (48/48 executions). They cover automatic
delete-then-divest on connection loss (through the current-process adapter),
object registration, object-name reservation/release and multiple release,
local object deletion success/failure, timestamped deletion failure,
interaction publication, timestamped interaction success/failure, and
regional interaction failure. Evidence is in
`connection-loss-automatic-delete-then-divest-adapter-verified-20261016.json`,
`connection-loss-automatic-delete-then-divest-contract-adapter-verified-20261016.json`,
`service-report-register-object-instance-verified-20261016.json`,
`service-report-reserve-object-instance-name-verified-20261016.json`,
`service-report-release-object-instance-name-verified-20261016.json`,
`service-report-release-multiple-object-instance-names-verified-20261016.json`,
`service-report-local-delete-object-instance-verified-20261016.json`,
`service-report-local-delete-object-instance-failure-verified-20261016.json`,
`service-report-timestamped-delete-object-instance-failure-verified-20261016.json`,
`service-report-interaction-publication-verified-20261016.json`,
`service-report-timestamped-interaction-verified-20261016.json`,
`service-report-timestamped-interaction-failure-verified-20261016.json`,
and
`service-report-regional-interaction-failure-verified-20261016.json`, under
`out/mgw/tck-dse-ro-regional-20261016/`. Focused C++ validations and the
Java catalog validation passed.

The synchronization service-report pair and service-reporting interlock pair
also passed in both callback models (4/4 each), with focused C++ evidence
validation. Their results are
`service-report-synchronization-verified-20261016.json` and
`service-report-interlock-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`. The synchronization case covers
registration, confirmation, announcement, achievement, and completion reports;
the interlock case covers the standard MOM switch and active/passive
`HLAreportServiceInvocation` subscription behavior. No Java provider-runtime
result is implied by Java catalog validation.

The Service Reporting enablement-precondition pair was rerun against the
installed package and passed both callback models (4/4 executions), with
focused C++ evidence validation. The case confirms that enabling Service
Reporting while subscribed to `HLAreportServiceInvocation` produces one
reliable `HLAreportMOMexception` with `HLAparameterError` false, and that
removing the subscription allows the request. Evidence is
`federate-mom-exception-report-service-precondition-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`. The C++/Java scenario IDs are
explicitly linked in both catalogs, and Java catalog/source validation passes;
this does not claim Java provider-runtime execution.

The adapter-managed Confirm Divestiture service-report scenario and contract
twin passed against the installed package in both callback models (4/4 total
executions). The process fixture provided the owner/member federates while the
portable scenarios asserted standard service-report observations. Evidence is
`service-report-confirm-divestiture-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`; focused C++ validation passed, and
the Java catalog/source validation remains clean. The first unprivileged run
was blocked by Windows localhost socket error 10013; the permission-enabled
retry passed. No provider rebuild or Java provider-runtime execution is
claimed.

The standard service-exception-boundaries scenario and contract twin passed
against the installed package in both callback models (4/4 executions).
Focused C++ evidence validation and Java catalog/source validation passed.
Their evidence is
`standard-exception-boundaries-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`. The catalog maps only the asserted
pre-connect and simultaneous `NotConnected`/invalid-resign-action precedence
requirements to IEEE 1516.1-2025 clauses 4 and 1 respectively; other
exception-boundary assertions retain their existing scoped contract. No
provider rebuild or Java provider-runtime execution is claimed.

The standard handle-normalization membership-boundaries scenario and contract
twin passed against the installed package in both callback models (4/4
executions). Focused C++ evidence validation passed, and the Java catalog/source
check passed. The coverage is limited to public normalize-service-group and
handle-normalization call-state boundaries before connect, before join, and
after resignation; it does not assert provider-specific normalized values or
encodings. Evidence is
`handle-normalization-membership-boundaries-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`. No provider rebuild or Java
provider-runtime execution is claimed.

The standard dimension-lookup-valid-handles-after-resignation scenario and
contract twin also passed against the installed package in both callback
models (4/4 executions). The adapter-supplied dimensional FOM establishes
valid handles; after resignation while still connected, the scenario checks
the standard member-state outcomes for dimension name, upper bound, and
available object/interaction-class dimensions. Focused C++ evidence validation
and Java catalog/source validation passed. Evidence is
`dimension-lookup-valid-handles-after-resignation-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`; no provider rebuild or Java
provider-runtime execution is claimed.

The advisory-switch-value-round-trips scenario and contract twin passed
against the installed package in both callback models (4/4 executions). Each
of the four standard object-class relevance, attribute relevance, attribute
scope, and interaction relevance advisory switches is toggled from its
observed value, verified, and restored. Focused C++ evidence validation and
Java catalog/source validation passed. Evidence is
`advisory-switch-value-round-trips-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`; no provider rebuild or Java
provider-runtime execution is claimed.

The automatic-resign-directive-enum-values scenario and contract twin passed
against the installed package in both callback models (4/4 executions). All
six standard resign-action enumerators round-trip through the public getter and
setter, and the next invalid enum value is rejected with `InvalidResignAction`.
Focused C++ evidence validation and Java catalog/source validation passed.
Evidence is `automatic-resign-directive-enum-values-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`; the Java parity target is
`java-tck.automatic-resign-directive-standard-enumerator-values`. No provider
rebuild or Java provider-runtime execution is claimed.

The automatic-resign-directive-lifecycle-boundaries scenario and contract
twin passed against the installed package in both callback models (4/4
executions). The public getter and setter are exercised at the standard
federation lifecycle boundaries, without assuming an implementation-specific
directive default. Focused C++ evidence validation and Java catalog/source
validation passed. Evidence is
`automatic-resign-directive-lifecycle-boundaries-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`; no provider rebuild or Java
provider-runtime execution is claimed.

The support-switch-setter-lifecycle-boundaries scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
All eight writable setters are called with each switch's observed value while
joined, then checked for the standard member-state failures after resignation
and disconnect; no switch defaults are asserted or left modified. Focused C++
evidence validation and Java catalog/source validation passed. Evidence is
`support-switch-setter-lifecycle-boundaries-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`; no provider rebuild or Java
provider-runtime execution is claimed.

The support-switch-getter-lifecycle-boundaries scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
All 13 standard getters are checked while joined, after resignation while
connected, and after disconnect, without assuming implementation-specific
switch defaults. Focused C++ evidence validation and Java catalog/source
validation passed. Evidence is
`support-switch-getter-lifecycle-boundaries-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`; no provider rebuild or Java
provider-runtime execution is claimed.

The support-lookup-valid-inputs-after-resignation scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
Focused C++ evidence validation and Java catalog/source validation passed.
Using adapter-supplied valid FOM names and handles, the scenarios test
post-resignation membership boundaries for object and interaction classes,
attributes, and parameters in both handle-to-name and name-to-handle
directions. Evidence is
`support-lookup-valid-inputs-after-resignation-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`; no provider rebuild or Java
provider-runtime execution is claimed.

The update-rate lookup membership-boundaries scenario and contract twin passed
against the installed package in both callback models (4/4 executions).
Focused C++ evidence validation and Java catalog/source validation passed.
Using the adapter-supplied rate FOM and designator, the test checks the
standard post-resignation member-state result for both update-rate lookup
services with otherwise valid inputs. Evidence is
`update-rate-lookup-valid-inputs-after-resignation-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`; no provider rebuild or Java
provider-runtime execution is claimed.

The callback-reentrancy scenario and contract twin passed against the installed
package in both callback models (4/4 executions). The standard federation
listing callback attempts callback-service re-entry, and the portable case
checks the required rejection through the public API. Focused C++ evidence
validation and Java catalog/source validation passed. Evidence is
`callback-reentrancy-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`; the Java parity target is
`java-tck.callback-reentrancy`. No provider rebuild or Java provider-runtime
execution is claimed.

The public handle-decoding scenario and contract twin passed against the
installed package in both callback models (4/4 executions) using the
adapter-supplied two-dimension DDM FOM and configured logical-time
implementation. The test exercised all official federation-scoped decoders,
valid encode/decode round trips, and malformed-input boundaries. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
`java-tck.public-handle-decoding`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/public-handle-decoding-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The joined-federate `HLAdirectedInteractionsSent` MOM-attribute scenario and
contract twin passed against the installed package in both callback models
(4/4 executions) using the adapter-supplied standard MIM. Direct and periodic
counters matched ordinary and directed send contributions through the
standard API, with delivery/target behavior asserted separately. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
`java-tck.federate-mom-directed-interactions-sent-mim-attribute`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-directed-interactions-sent-mim-attribute-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The joined-federate `HLAdirectedInteractionsReceived` MOM-attribute scenario
and contract twin passed against the installed package in both callback
models (4/4 executions) using the adapter-supplied standard MIM. Direct and
periodic counters reflected only directed-interaction callbacks actually
delivered to the federate, including filtering of undelivered targets.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is
`java-tck.federate-mom-directed-interactions-received-mim-attribute`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-directed-interactions-received-mim-attribute-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The joined-federate `HLAinteractionsSent` MOM-attribute scenario and contract
twin passed against the installed package in both callback models (4/4
executions) using the adapter-supplied IEEE 1516.2-2025 standard MIM. Direct
and periodic reports tracked ordinary Send Interaction contributions through
the standard service and MOM reporting path. Focused C++ evidence validation
and Java catalog/source validation passed. Java parity is
`java-tck.federate-mom-interactions-sent-mim-attribute`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-interactions-sent-mim-attribute-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The joined-federate `HLAinteractionsReceived` MOM-attribute scenario and
contract twin passed against the installed package in both callback models
(4/4 executions) using the adapter-supplied IEEE 1516.2-2025 standard MIM.
Direct and periodic reports tracked delivered application interactions
through the standard receive callback and MOM reporting path. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
`java-tck.federate-mom-interactions-received-mim-attribute`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-interactions-received-mim-attribute-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The federation-restore-abort scenario and contract twin passed against the
installed package in both callback models (4/4 executions). The standard
restore lifecycle reached an active restore, `abortFederationRestore`
produced terminal failure callbacks, and restore-status queries reported the
expected terminal state. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is
`java-tck.federation-restore-abort`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-restore-abort-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The attribute/interaction order-type-change scenario and contract twin passed
against the installed package in both callback models (4/4 executions) using
the adapter-configured logical-time implementation. The case verified
prospective default and per-object attribute order controls, receive-order
interaction control, and timestamped delivery through the standard callbacks.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is `java-tck.order-type-controls`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/order-type-change-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The Query Lookahead/Modify Lookahead scenario and contract twin passed against
the installed package in both callback models (4/4 executions) using the
adapter-configured logical-time implementation. The test covers the
deferred-decrease boundary, lookahead query results, and grant progression
through the standard time-management API. Focused C++ evidence validation and
Java catalog/source validation passed. Java parity is
`java-tck.modify-lookahead-contract`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/modify-lookahead-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The periodic `HLAlogicalTime` MOM-attribute scenario and contract twin passed
against the installed package in both callback models (4/4 executions) using
the adapter-supplied IEEE 1516.2-2025 standard MIM and configured
logical-time implementation. Periodic reports tracked the standard time
advance grants and the public logical-time state. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is
`java-tck.federate-logical-time-mim-periodic`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-logical-time-mim-periodic-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The periodic `HLAlookahead` MOM-attribute scenario and contract twin passed
against the installed package in both callback models (4/4 executions) using
the adapter-supplied IEEE 1516.2-2025 standard MIM and configured logical-time
implementation. The periodic report reflected standard time-regulation and
Modify Lookahead changes, alongside the public lookahead query. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
`java-tck.federate-lookahead-mim-periodic`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-lookahead-mim-periodic-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The conditional `HLAtimeManagerState` MOM-attribute scenario and contract
twin passed against the installed package in both callback models (4/4
executions) using the adapter-supplied IEEE 1516.2-2025 standard MIM. The
reported time-manager state followed the tested standard time-advance service
transitions through public reflection. Focused C++ evidence validation and
Java catalog/source validation passed. Java parity is
`java-tck.federate-time-manager-state-mim-attribute`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-time-manager-state-mim-attribute-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The conditional `HLAtimeRegulating` MOM-attribute scenario and contract twin
passed against the installed package in both callback models (4/4 executions)
using the adapter-supplied IEEE 1516.2-2025 standard MIM. The reported value
tracked the standard time-regulation enable/disable transitions through
public attribute reflection. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is
`java-tck.federate-time-regulating-mim-attribute`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-time-regulating-mim-attribute-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The conditional `HLAtimeConstrained` MOM-attribute scenario and contract twin
passed against the installed package in both callback models (4/4 executions)
using the adapter-supplied IEEE 1516.2-2025 standard MIM. The reported value
tracked the standard time-constrained enable/disable transitions through the
public reflection path. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is
`java-tck.federate-time-constrained-mim-attribute`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-time-constrained-mim-attribute-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The federate asynchronous-delivery MIM-attribute scenario and contract twin
passed against the installed package in both callback models (4/4 executions)
using the adapter-supplied IEEE 1516.2-2025 standard MIM. The conditional
`HLAasynchronousDelivery` value tracked the standard enable/disable service
transitions through public attribute reflection. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is
`java-tck.federate-asynchronous-delivery-mim-attribute`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federate-asynchronous-delivery-mim-attribute-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The federation-wide Auto Provide MOM switch scenario and contract twin passed
against the installed package in both callback models (4/4 executions) using
the adapter-supplied Auto Provide FOM and IEEE 1516.2-2025 standard MIM. The
standard federation interaction changed Auto Provide behavior as expected
for subsequent object registration and value-update requests. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
`java-tck.federation-auto-provide-mom-switch`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-auto-provide-mom-switch-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The ordinary transportation-type change scenario and contract twin passed
against the installed package in both callback models (4/4 executions) using
adapter-declared `TckBestEffort` and `TckAdditionalTransport`. Attribute and
interaction transportation changes were confirmed at the standard callback
boundaries, and subsequent queries/delivery reflected the new types.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is `java-tck.transport-order`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/transportation-type-change-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The Auto Provide disabled/explicit-request scenario and contract twin passed
against the installed package in both callback models (4/4 executions) with
the adapter-supplied Auto Provide FOM and names. Explicit Request Attribute
Value Update remained serviceable while automatic response was disabled; the
provider returned the requested value through the standard callback/update
path. Focused C++ evidence validation and Java catalog/source validation
passed. Java parity is `java-tck.auto-provide-disabled-explicit-request`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/auto-provide-disabled-explicit-request-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The Auto Provide disabled/discovery-only scenario and contract twin passed
against the installed package in both callback models (4/4 executions) with
the adapter-supplied Auto Provide FOM and object/attribute names. Object
discovery remained observable while the provider-initiated
`provideAttributeValueUpdate` callback was suppressed. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is
`java-tck.auto-provide-disabled-discovery-only`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/auto-provide-disabled-discovery-only-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The custom-transportation timestamped-directed-interaction alternate-advances
scenario and contract twin passed against the installed package in both
callback models (4/4 executions), with adapter-declared `TckBestEffort` and
adapter-supplied directed FOM names. Timestamped directed delivery was
verified through Flush Queue, Time Advance Request Available, and Next Message
Request Available with target and transportation metadata intact. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
`java-tck.custom-transportation-timestamped-directed-interaction-alternate-advances`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-timestamped-directed-interaction-alternate-advances-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The custom-transportation timestamped-attribute alternate-advances scenario
and contract twin passed against the installed package in both callback
models (4/4 executions) using adapter-declared `TckBestEffort`. The timestamped
attribute update was verified through Flush Queue, Time Advance Request
Available, and Next Message Request Available, including retraction and
transportation metadata. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is
`java-tck.custom-transportation-timestamped-attribute-alternate-advances`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-timestamped-attribute-alternate-advances-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The custom-transportation timestamped regional-interaction scenario and
contract twin passed against the installed package in both callback models
(4/4 executions), using adapter-declared `TckBestEffort` and the two
adapter-supplied DDM dimensions. The test verified regional TSO delivery,
retraction and conveyed region metadata through the standard callbacks.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is
`java-tck.custom-transportation-timestamped-regional-interaction-delivery`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-timestamped-regional-interaction-delivery-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The custom-transportation timestamped directed-interaction scenario and
contract twin passed against the installed package in both callback models
(4/4 executions) with adapter-declared `TckBestEffort` and adapter-supplied
directed FOM names. Timestamped directed delivery reached the intended target
with the expected parameter and transportation metadata. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is
`java-tck.custom-transportation-timestamped-directed-delivery`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-timestamped-directed-delivery-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The custom-transportation timestamped-interaction alternate-advances scenario
and contract twin passed against the installed package in both callback
models (4/4 executions) using adapter-declared `TckBestEffort`. The test
verified timestamped interaction delivery through Flush Queue, Time Advance
Request Available, and Next Message Request Available, including callback
metadata and transportation identity. Focused C++ evidence validation and
Java catalog/source validation passed. Java parity is
`java-tck.custom-transportation-timestamped-interaction-alternate-advances`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-timestamped-interaction-alternate-advances-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The custom-transportation timestamped attribute-delivery scenario and
contract twin passed against the installed package in both callback models
(4/4 executions) using adapter-declared `TckBestEffort`. The test verified
timestamped Update/Reflect, time-managed delivery, retraction notification,
and transportation identity. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is
`java-tck.custom-transportation-timestamped-attribute-delivery`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-timestamped-attribute-delivery-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The custom-transportation timestamped-interaction scenario and contract twin
passed against the installed package in both callback models (4/4 executions)
using adapter-declared `TckBestEffort`. The timestamped interaction was
delivered under time-managed service with the expected transportation
identity and timestamp/order metadata. Focused C++ evidence validation and
Java catalog/source validation passed. Java parity is
`java-tck.custom-transportation-timestamped-interaction-delivery`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-timestamped-delivery-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The custom-transportation directed-interaction scenario and contract twin
passed against the installed package in both callback models (4/4 executions)
using the adapter-declared `TckBestEffort` type and adapter-supplied directed
object/interaction names. The test verified target routing, parameter/tag
delivery, and received transportation identity through the standard API.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is `java-tck.custom-transportation-directed-interaction-delivery`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-directed-interaction-delivery-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The custom-transportation attribute-delivery scenario and contract twin
passed against the installed package in both callback models (4/4 executions)
using the adapter-declared `TckAdditionalTransport` type from the adapter FOM.
The ordinary attribute update was reflected with the expected value and
transportation identity. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is
`java-tck.custom-transportation-attribute-delivery`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-attribute-delivery-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The custom-transportation interaction-delivery scenario and contract twin
passed against the installed package in both callback models (4/4 executions)
using the adapter-declared `TckBestEffort` transportation type from the
adapter FOM. The test verified handle/name lookup, ordinary interaction
delivery, received transportation identity, and the standard transportation
query report. Focused C++ evidence validation and Java catalog/source
validation passed. Java parity is
`java-tck.custom-transportation-interaction-delivery`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-interaction-delivery-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The interaction-publication send-transition scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
published send was delivered, the send while unpublished was rejected, and
republishing restored successful delivery. Focused C++ evidence validation
and Java catalog/source validation passed. Java parity is
`java-tck.interaction-publication-send-transition`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/interaction-publication-send-transition-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The active/passive interaction-subscription scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
active subscriber received the ordinary interaction with the expected
parameter payload, while passive subscription did not cause active delivery.
Focused C++ evidence validation and Java catalog/source validation passed.
Scenario parity is `java-tck.attribute-interaction`; the contract catalog
also links `java-tck.interaction-subscription-lifecycle`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/interaction-active-and-passive-subscription-modes-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The attribute-value request service-boundaries scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
Both object-instance and object-class Request Attribute Value Update paths
were exercised, with the provider callback followed by the expected standard
attribute update/reflect response. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is
`java-tck.attribute-value-request-service-boundaries`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/attribute-value-request-service-boundaries-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The ordinary interaction service-boundaries scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
The standard interaction was delivered with its parameter payload through
active and passive subscription paths, with the expected callback behavior.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is `java-tck.interaction-service-boundaries`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/interaction-service-boundaries-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The ordinary attribute Update/Reflect service-boundaries scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). The standard update was observed through active and passive
subscription paths with the expected reflected values and callback behavior.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is `java-tck.attribute-update-service-boundaries`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/attribute-update-service-boundaries-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The object-deletion service-boundaries scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
case checks standard delete and local-delete behavior, removal metadata,
negative deletion boundaries, name-lookup cleanup, and resignation cleanup.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is `java-tck.object-deletion-service-boundaries`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/object-deletion-service-boundaries-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The object-registration service-boundaries scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
portable case covers standard named reservation/release, registration and
discovery identity, invalid registration boundaries, and lookup cleanup after
local deletion. Focused C++ evidence validation and Java catalog/source
validation passed. Java parity is
`java-tck.object-registration-service-boundaries`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/object-registration-service-boundaries-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The federation-restore ownership-assumption scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
portable case verifies pending ownership-assumption work across the standard
federation save and restore lifecycle, including the post-restore callback
and ownership state. Focused C++ evidence validation and Java catalog/source
validation passed. Java parity is
`java-tck.federation-restore-work-item-ownership-assumption`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/federation-restore-work-item-ownership-assumption-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The portable ownership-service-boundaries scenario and contract twin passed
against the installed package in both callback models (4/4 executions). This
slice exercises the standard ownership query, acquisition, divestiture,
negotiation, denial, cancellation, and resignation boundaries through the
public API and callbacks. Focused C++ evidence validation and Java
catalog/source validation passed. Java parity is `java-tck.ownership`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/ownership-service-boundaries-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The unconditional attribute-ownership divestiture scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
The case covers a regular acquisition plus a post-divestiture
`attributeOwnershipAcquisitionIfAvailable` retry, with the standard
unconditional divestiture resolving the outstanding ownership requests and
the expected notifications and ownership state. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is
`java-tck.unconditional-attribute-ownership-divestiture`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/unconditional-attribute-ownership-divestiture-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The ordinary negotiated-divestiture confirmation scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
The acquiring federate's request triggered the owner's confirmation callback;
confirming divestiture delivered the expected ownership-acquisition
notification and transferred ownership. Focused C++ evidence validation and
Java catalog/source validation passed. Java parity is `java-tck.ownership`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/negotiated-divestiture-confirmation-flow-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The distinct RTI-owned ownership-query result scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
Using the standard MIM's joined-federate object, the query delivered the
expected `attributeIsOwnedByRTI` callback and the queried attribute was not
reported as owned by the querying federate. Focused C++ evidence validation
and Java catalog/source validation passed. Java parity is
`java-tck.callback-controls-ownership-query`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/attribute-ownership-query-rti-owned-result-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The mixed ownership-query result scenario and contract twin passed against
the installed package in both callback models (4/4 executions). With the
adapter-supplied two-attribute FOM, the query returned exact owned and
not-owned partitions, did not misclassify the ordinary unowned attribute as
RTI-owned, and left ownership unchanged. Focused C++ evidence validation and
Java catalog/source validation passed. Java parity is
`java-tck.ownership-query-partition-cleanup`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/attribute-ownership-query-unowned-result-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The attribute-ownership-query-owner-report scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
standard query for an owned attribute produced the expected Inform Attribute
Ownership report through the public callback. Focused C++ evidence validation
and Java catalog/source validation passed. Java parity is
`java-tck.attribute-ownership-query-owner-report`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/attribute-ownership-query-owner-report-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The standard connection-service-boundaries scenario and contract twin passed
against the installed package in both callback models (4/4 executions).
Focused C++ evidence validation and Java catalog/source validation passed.
The adapter owns provider, endpoint, FOM, logical-time, and callback settings;
the portable assertions exercise standard connect overloads, lifecycle
boundaries, callback controls, disconnect, and reconnect. Evidence is
`connection-service-boundaries-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`. The Java parity link is to
`java-tck.overloads-and-exceptions`; this is catalog parity, not a Java runtime
claim. No provider rebuild was performed.

The resign-cancel-pending-ownership-acquisitions-action scenario and contract
twin passed against the installed package in both callback models (4/4
executions). Resignation cancels the federate's pending ordinary ownership
request; after the owner divests, another member acquires the attribute without
a stale requester reservation. Focused C++ evidence validation and Java
catalog/source validation passed. Evidence is
`resign-cancel-pending-ownership-acquisitions-action-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.resign-cancel-pending-ownership-acquisitions-action`. No provider
rebuild or Java provider-runtime execution is claimed.

The resign-delete-objects-then-divest-cross-object-effects scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). `DELETE_OBJECTS_THEN_DIVEST` removes the departing
federate's registered object, releases its attribute on another member's
object, and leaves that second object registered. Focused C++ evidence
validation passed. Evidence is
`resign-delete-objects-then-divest-cross-object-effects-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.resign-delete-objects-then-divest-cross-object-effects`. No provider
rebuild or Java provider-runtime execution is claimed.

The resign-unconditionally-divest-attributes-preserves-objects scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). `UNCONDITIONALLY_DIVEST_ATTRIBUTES` leaves another member's
registered object known, while releasing the departing member's attribute so
the remaining federate can acquire it. Focused C++ evidence validation and
Java catalog/source validation passed. Evidence is
`resign-unconditionally-divest-attributes-preserves-objects-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.resign-unconditionally-divest-preserves-objects`. No provider rebuild
or Java provider-runtime execution is claimed.

The resign-delete-objects-then-divest-cross-object-effects scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). `DELETE_OBJECTS_THEN_DIVEST` removes the departing
federate's registered object, releases its attribute on another member's
object, and leaves that second object registered. Focused C++ evidence
validation and Java catalog/source validation passed. Evidence is
`resign-delete-objects-then-divest-cross-object-effects-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.resign-delete-objects-then-divest-cross-object-effects`. No provider
rebuild or Java provider-runtime execution is claimed.

The standard-order-and-transportation-lookups scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
The slice covers standard order and transportation handle/name round trips,
cross-federate stability, invalid-input boundaries, and execution lifecycle
cleanup. Focused C++ evidence validation passed. Evidence is
`standard-order-and-transportation-lookups-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.standard-order-transportation-lookups`. No provider rebuild or Java
provider-runtime execution is claimed.

The final-federate-resignation-cleanup scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
last member resigns, which cleans up the old object name so it can be reserved
and used for a subsequent named registration. Focused C++ and Java
catalog/source validation passed. Evidence is
`final-federate-resignation-cleanup-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.final-federate-resignation-cleanup`. No provider rebuild or Java
provider-runtime execution is claimed.

The resign-delete-objects scenario and contract twin passed against the
installed package in both callback models (4/4 executions). A federate owning
the published privilege-to-delete attribute must resign with
`DELETE_OBJECTS`; the surviving member receives ordinary removal notification
and observes the object as deleted. Focused C++ evidence validation passed.
Evidence is `resign-delete-objects-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.resign-delete-objects`. No provider rebuild or Java provider-runtime
execution is claimed.

The resign-unconditional-divestiture scenario and contract twin passed against
the installed package in both callback models (4/4 executions). The departing
owner resigns with `UNCONDITIONALLY_DIVEST_ATTRIBUTES`; a surviving federate
assumes and acquires the released attribute, with ownership callbacks and
cleanup verified. Focused C++ evidence validation passed. Evidence is
`resign-unconditional-divestiture-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.resign-unconditional-divestiture`. No provider rebuild or Java
provider-runtime execution is claimed.

The resign-cancel-then-delete-then-divest-cross-object-effects scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). The combined resignation route cancels pending acquisition,
deletes one object, and releases ownership on another object, checking the
resulting object and attribute state for the surviving member. Focused C++
evidence validation passed. Evidence is
`resign-cancel-then-delete-then-divest-cross-object-effects-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.resign-cancel-then-delete-then-divest-cross-object-effects`. No
provider rebuild or Java provider-runtime execution is claimed.

The standard-order-transport-lookups-after-resignation scenario and contract
twin passed against the installed package in both callback models (4/4
executions). The four standard order and transportation name/handle lookups
reject post-resignation calls with the proper membership boundary, then the
federation is destroyed and the ambassador disconnected. Focused C++ evidence
validation passed. Evidence is
`standard-order-transport-lookups-after-resignation-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.standard-order-transport-lookups-after-resignation`. No provider
rebuild or Java provider-runtime execution is claimed.

The object-attribute-declarations-valid-inputs-after-resignation scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). With valid FOM handles and attributes, each object/attribute
publication, withdrawal, subscription, and unsubscription service rejects
post-resignation use at the federate-membership boundary. Focused C++ evidence
validation passed. Evidence is
`object-attribute-declarations-valid-inputs-after-resignation-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.object-attribute-declarations-valid-inputs-after-resignation`. No
provider rebuild or Java provider-runtime execution is claimed.

The interaction-declarations-valid-inputs-after-resignation scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). With a valid interaction-class handle, publication,
unpublication, subscription, and unsubscription reject post-resignation calls
with the federate-membership boundary. Focused C++ evidence validation passed.
Evidence is
`interaction-declarations-valid-inputs-after-resignation-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.interaction-declarations-valid-inputs-after-resignation`. No provider
rebuild or Java provider-runtime execution is claimed.

The directed-interaction-declarations-valid-inputs-after-resignation scenario
and contract twin passed against the installed package in both callback models
(4/4 executions). With valid associated object and interaction classes, the
class-scoped directed-interaction publication/subscription services reject
post-resignation use with the federate-membership boundary. Focused C++ evidence
validation passed. Evidence is
`directed-interaction-declarations-valid-inputs-after-resignation-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.directed-interaction-declarations-valid-inputs-after-resignation`.
No provider rebuild or Java provider-runtime execution is claimed.

The interaction-transportation-query-valid-inputs-after-resignation scenario
and contract twin passed against the installed package in both callback models
(4/4 executions). A valid active-peer/FOM query after resignation is rejected
at the federate-membership boundary; the in-membership route covers the
standard transportation-type report callback. Focused C++ evidence validation
passed. Evidence is
`interaction-transportation-query-valid-inputs-after-resignation-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.interaction-transportation-query-valid-inputs-after-resignation`. No
provider rebuild or Java provider-runtime execution is claimed.

The portable `transport-order` scenario and contract twin passed against the
installed package in both callback models (4/4 executions). It exercises the
standard ordinary order and transportation controls and invalid-handle
boundaries; the adapter supplies FOM, package, endpoint, and callback setup.
Focused C++ evidence validation passed. Evidence is
`transport-order-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.transport-order`. No provider rebuild or Java provider-runtime
execution is claimed.

The attribute-value-update-request-baseline scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
requester solicits current owners of a registered object instance; the provider
receives the standard attribute-value-update callback with the requested
attributes/tag, while requester-owned and unowned attributes are suppressed.
Focused C++ evidence validation passed. Evidence is
`attribute-value-update-request-baseline-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.attribute-value-update-request-baseline`. No provider rebuild or
Java provider-runtime execution is claimed.

The object-class-attribute-value-update-request-baseline scenario and contract
twin passed against the installed package in both callback models (4/4
executions). The object-class overload solicits provider callbacks for
registered concrete subclass instances and respects the requested attribute
set. Focused C++ evidence validation passed. Evidence is
`object-class-attribute-value-update-request-baseline-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.object-class-attribute-value-update-request-baseline`. No provider
rebuild or Java provider-runtime execution is claimed.

The attribute-value-update-response scenario and contract twin passed against
the installed package in both callback models (4/4 executions). The standard
request/provider-response route returns the current attribute value and
ordinary reflection metadata, including receive order, transportation, and
tag; focused C++ evidence validation passed. Evidence is
`attribute-value-update-response-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.attribute-value-update-response`. No provider rebuild or Java
provider-runtime execution is claimed.

The attribute-value-update-request-multi-requester scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
Two active requesters independently solicit the same published object, and the
owner's single response is reflected to both with correct requester identity
and ordinary metadata. Focused C++ evidence validation passed. Evidence is
`attribute-value-update-request-multi-requester-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.attribute-value-update-request-multi-requester`. No provider rebuild
or Java provider-runtime execution is claimed.

The object-name-reservation-lifecycle scenario and contract twin passed against
the installed package in both callback models (4/4 executions). Single and
multiple name reservation, release, contention outcomes, asynchronous
reservation callbacks, and resignation cleanup are covered through standard
ambassador/federate-ambassador interfaces. Focused C++ evidence validation
passed. Evidence is `object-name-reservation-lifecycle-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.object-name-reservation-lifecycle`. No provider rebuild or Java
provider-runtime execution is claimed.

The object-registration-discovery-lifecycle scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
slice checks hierarchy-aware known-object-class state and callback-time
subscription eligibility across registration/discovery, including declaration
withdrawal and cleanup through the standard API. Focused C++ evidence
validation passed. Evidence is
`object-registration-discovery-lifecycle-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.object-registration-discovery-lifecycle`. No provider rebuild or
Java provider-runtime execution is claimed.

The object-registration-discovery-multi-recipient scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
Two registered objects are discovered by two active subscribers with object
identity preserved independently for each recipient. Focused C++ evidence
validation passed. Evidence is
`object-registration-discovery-multi-recipient-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.object-registration-discovery-multi-recipient`. No provider rebuild
or Java provider-runtime execution is claimed.

The named-registration scenario and contract twin passed against the installed
package in both callback models (4/4 executions). The standard route covers
reservation, named registration, identity round trips, contention/failure and
reuse, including multiple-name callbacks and resign-time cleanup. Focused C++
evidence validation passed. Evidence is
`named-registration-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.named-registration`. No provider rebuild or Java provider-runtime
execution is claimed.

The named-registration-multi-recipient scenario and contract twin passed
against the installed package in both callback models (4/4 executions). Two
named objects are delivered to two active subscribers, preserving per-object
identity and name/handle round trips. Focused C++ evidence validation passed.
Evidence is `named-registration-multi-recipient-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.named-registration-multi-recipient`. No provider rebuild or Java
provider-runtime execution is claimed.

The object-attribute-subscription-lifecycle scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
standard lifecycle covers invalid attribute sets, passive versus active
subscription discovery for pre-existing and later registrations, initial and
subsequent value filtering for a two-value publisher update, active-to-passive
downgrade, and withdrawal. Direct mappings cover declaration-management
page-096-l57-16, l84-25, and l87-26 (active discovery); l63-18 and l66-19
(subscribed-set filtering); and l72-21 and l75-22 (empty active set), all to
§5.8. Focused C++ evidence validation passed. Evidence is
`empty-attribute-subscription-matrix.json` under
`out/mgw/ninja-tck-inherited-class-projection-20261016/`, parity-linked to
`java-tck.object-attribute-subscription-lifecycle`. No provider rebuild or
Java provider-runtime execution is claimed.

The local-delete-object-instance scenario and contract twin passed against the
installed package in both callback models (4/4 executions). The standard
`localDeleteObjectInstance` route covers lifecycle boundaries, ownership
protection, local removal/rediscovery, and continued ordinary attribute
updates; focused C++ evidence validation passed. Evidence is
`local-delete-object-instance-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.local-delete-object-instance`. No provider rebuild or Java
provider-runtime execution is claimed.

The object-publication-registration-fence scenario and contract twin passed
against the installed package in both callback models (4/4 executions). Whole-
class unpublication prevents a subsequent registration, and republication
reopens the standard registration path. Focused C++ evidence validation
passed. Evidence is
`object-publication-registration-fence-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.object-publication-registration-fence`. No provider rebuild or Java
provider-runtime execution is claimed.

The order-type-controls scenario and contract twin passed against the installed
package in both callback models (4/4 executions). The slice covers prospective
default attribute order, per-instance overrides, and receive-order interaction
delivery alongside time-managed attribute updates. Focused C++ evidence
validation passed. Evidence is `order-type-controls-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.order-type-controls`. No provider rebuild or Java provider-runtime
execution is claimed.

The receive-order-attribute-update-callback-cancellation scenario and contract
twin passed against the installed package in both callback models (4/4
executions). Removing the active subscription cancels a queued receive-order
attribute reflection, and the callbacks/status remain consistent across the
subscription transition. Focused C++ evidence validation passed. Evidence is
`receive-order-attribute-update-callback-cancellation-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.receive-order-attribute-update-callback-cancellation`. No provider
rebuild or Java provider-runtime execution is claimed.

The receive-order-attribute-update scenario and contract twin passed against
the installed package in both callback models (4/4 executions). Consecutive
ordinary attribute updates are reflected in producer order with the expected
values and receive-order metadata. Focused C++ evidence validation passed.
Evidence is `receive-order-attribute-update-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.receive-order-attribute-update`. No provider rebuild or Java
provider-runtime execution is claimed.

The attribute-update-order-classification scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
same receiver distinguishes ordinary receive-order reflection from
timestamp-order reflection and grant sequencing. Focused C++ evidence
validation passed. Evidence is
`attribute-update-order-classification-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.attribute-update-order-classification`. No provider rebuild or Java
provider-runtime execution is claimed.

The receive-order-interaction scenario and contract twin passed against the
installed package in both callback models (4/4 executions). Consecutive
ordinary interactions are delivered in producer order with the expected
parameter values and receive-order semantics. Focused C++ evidence validation
passed. Evidence is `receive-order-interaction-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.receive-order-interaction`. No provider rebuild or Java
provider-runtime execution is claimed.

The interaction-order-classification scenario and contract twin passed against
the installed package in both callback models (4/4 executions). The same
receiver distinguishes receive-order interaction delivery from timestamp-order
delivery and its grant sequencing. Focused C++ evidence validation passed.
Evidence is `interaction-order-classification-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.interaction-order-classification`. No provider rebuild or Java
provider-runtime execution is claimed.

The receive-order-object-removal scenario and contract twin passed against the
installed package in both callback models (4/4 executions). Ordinary removal
is delivered through the standard callback with its tag and receive-order
metadata, and the resulting object lifecycle is checked. Focused C++ evidence
validation passed. Evidence is
`receive-order-object-removal-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.receive-order-object-removal`. No provider rebuild or Java
provider-runtime execution is claimed.

The object-removal-order-classification scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
same receiver distinguishes receive-order removal from timestamp-order removal
and grant sequencing, with asynchronous-delivery controls exercised through
the standard API. Focused C++ evidence validation passed. Evidence is
`object-removal-order-classification-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-object-removal`. No provider rebuild or Java
provider-runtime execution is claimed.

The receive-order-interaction-callback-cancellation scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
Removing the active interaction subscription cancels its queued receive-order
delivery, with callback servicing and subscription transition checked through
the standard interfaces. Focused C++ evidence validation passed. Evidence is
`receive-order-interaction-callback-cancellation-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.receive-order-interaction-callback-cancellation`. No provider rebuild
or Java provider-runtime execution is claimed.

The interaction-subscription-lifecycle scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
standard interaction subscription route covers passive/active receipt,
active-to-passive downgrade, and unsubscribe suppression. Focused C++ evidence
validation passed. Evidence is
`interaction-subscription-lifecycle-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.interaction-subscription-lifecycle`. No provider rebuild or Java
provider-runtime execution is claimed.

The interaction-publication-send-fence scenario and contract twin passed
against the installed package in both callback models (4/4 executions).
Unpublishing an interaction class prevents subsequent sends, while
republishing restores the standard send route and delivery. Focused C++
evidence validation passed. Evidence is
`interaction-publication-send-fence-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.interaction-publication-send-fence`. No provider rebuild or Java
provider-runtime execution is claimed.

The interaction-multi-recipient-fifo scenario and contract twin passed against
the installed package in both callback models (4/4 executions). Two active
subscribers receive consecutive ordinary interactions in producer order, with
recipient identity and parameter values preserved. Focused C++ evidence
validation passed. Evidence is
`interaction-multi-recipient-fifo-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.interaction-multi-recipient-fifo`. No provider rebuild or Java
provider-runtime execution is claimed.

The attribute-multi-recipient-fifo scenario and contract twin passed against
the installed package in both callback models (4/4 executions). Two active
subscribers receive consecutive ordinary attribute updates in producer order,
with object identity and reflected values preserved per recipient. Focused C++
evidence validation passed. Evidence is
`attribute-multi-recipient-fifo-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.attribute-multi-recipient-fifo`. No provider rebuild or Java
provider-runtime execution is claimed.

The ordinary-multi-attribute-subscription-projection scenario and contract
twin passed against the installed package in both callback models (4/4
executions). Each subscriber receives only the attributes in its own declared
set from the same ordinary multi-attribute update. Focused C++ evidence
validation passed. Evidence is
`ordinary-multi-attribute-subscription-projection-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.ordinary-multi-attribute-subscription-projection`. No provider
rebuild or Java provider-runtime execution is claimed.

The ordinary-multi-attribute-value-update-request-response scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). The owner responds to full and selective ordinary value
requests; reflected attribute sets and values are checked independently.
Focused C++ evidence validation passed. Evidence is
`ordinary-multi-attribute-value-update-request-response-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.ordinary-multi-attribute-value-update-request-response`. No provider
rebuild or Java provider-runtime execution is claimed.

The object-removal-multi-recipient-fifo scenario and contract twin passed
against the installed package in both callback models (4/4 executions). An
owner's ordinary object removals reach two active subscribers with identity
preserved and no owner loopback. Focused C++ evidence validation passed.
Evidence is `object-removal-multi-recipient-fifo-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.object-removal-multi-recipient-fifo`. No provider rebuild or Java
provider-runtime execution is claimed.

The resign-delete-objects-multi-recipient-fifo scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
`DELETE_OBJECTS` resignation delivers object removals to two active subscribers
in producer order while excluding owner loopback. Focused C++ evidence
validation passed. Evidence is
`resign-delete-objects-multi-recipient-fifo-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.resign-delete-objects-multi-recipient-fifo`. No provider rebuild or
Java provider-runtime execution is claimed.

The timestamped-interactions scenario and contract twin passed against the
installed package in both callback models (4/4 executions). The standard
timestamped send/receive and retraction paths, invalid class/retraction-handle
boundaries, and time-advance delivery are covered. Focused C++ evidence
validation passed. Evidence is
`timestamped-interactions-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-interaction-retraction`. No provider rebuild or Java
provider-runtime execution is claimed.

The timestamped-interaction-mixed-advances scenario and contract twin passed
against the installed package in both callback models (4/4 executions). A
timestamped interaction is delivered before each applicable Flush Queue,
Time Advance Request Available, and Next Message Request Available grant.
Focused C++ evidence validation passed. Evidence is
`timestamped-interaction-mixed-advances-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-interaction-mixed-advances`. No provider rebuild or Java
provider-runtime execution is claimed.

The timestamped-interaction-regulation-reenable scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
A queued timestamped interaction remains deliverable across Time Regulation
disable/re-enable with changed lookahead, while query and grant behavior follow
the standard API. Focused C++ evidence validation passed. Evidence is
`timestamped-interaction-regulation-reenable-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-interaction-regulation-reenable`. No provider rebuild or
Java provider-runtime execution is claimed.

The timestamped-interaction-reenable scenario and contract twin passed against
the installed package in both callback models (4/4 executions). A queued TSO
remains deliverable across Time Constrained disable/re-enable, with subsequent
grant/delivery behavior checked through standard callbacks. Focused C++ evidence
validation passed. Evidence is
`timestamped-interaction-reenable-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-interaction-reenable`. No provider rebuild or Java
provider-runtime execution is claimed.

The timestamped-attribute-update-ownership-transfer scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
An accepted TSO is reflected after ownership transfers before the constrained
grant, with ownership and grant callbacks checked through the standard API.
Focused C++ evidence validation passed. Evidence is
`timestamped-attribute-update-ownership-transfer-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-attribute-ownership-transfer`. No provider rebuild or
Java provider-runtime execution is claimed.

The timestamped-attribute-source-resignation scenario and contract twin passed
against the installed package in both callback models (4/4 executions). A
queued timestamped attribute update remains deliverable after the source
federate resigns, with constrained grant and reflection callbacks verified.
Focused C++ evidence validation passed. Evidence is
`timestamped-attribute-source-resignation-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-attribute-source-resignation`. No provider rebuild or
Java provider-runtime execution is claimed.

The timestamped-attribute-order-cohort scenario and contract twin passed
against the installed package in both callback models (4/4 executions). Each
constrained recipient observes timestamp ordering and equal-timestamp cohorts
for attribute reflection, with grant sequencing verified. Focused C++ evidence
validation passed. Evidence is
`timestamped-attribute-order-cohort-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-attribute-order-cohort`. No provider rebuild or Java
provider-runtime execution is claimed.

The timestamped-attribute-update-no-fanout scenario and contract twin passed
against the installed package in both callback models (4/4 executions). With
no eligible recipient, the timestamped update still returns a retraction
handle and terminalizes through the standard time-advance lifecycle. Focused
C++ evidence validation passed. Evidence is
`timestamped-attribute-update-no-fanout-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-attribute-update-no-fanout`. No provider rebuild or Java
provider-runtime execution is claimed.

The timestamped-attribute-update-flush-queue-future-input scenario and contract
twin passed against the installed package in both callback models (4/4
executions). Future timestamped attribute updates are delivered before the
Flush Queue grant, and the optimistic frontier/logical-time query behavior is
checked. Focused C++ evidence validation passed. Evidence is
`timestamped-attribute-update-flush-queue-future-input-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-attribute-update-flush-queue-future-input`. No provider
rebuild or Java provider-runtime execution is claimed.

The timestamped-attribute-update-reenable scenario and contract twin passed
against the installed package in both callback models (4/4 executions). A
queued timestamped attribute update remains eligible across Time Constrained
disable/re-enable and is delivered under the standard grant/callback sequence.
Focused C++ evidence validation passed. Evidence is
`timestamped-attribute-update-reenable-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.timestamped-attribute-update-reenable`. No provider rebuild or Java
provider-runtime execution is claimed.

The receive-order-object-removal-subscription-withdrawal scenario and contract
twin passed against the installed package in both callback models (4/4
executions). Withdrawing an active subscription does not suppress an already
queued terminal object removal; the removal is delivered under the standard
callback contract. Focused C++ evidence validation passed. Evidence is
`receive-order-object-removal-subscription-withdrawal-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.receive-order-object-removal-subscription-withdrawal`. No provider
rebuild or Java provider-runtime execution is claimed.

The receive-order-multi-attribute-update-callback-cancellation scenario and
contract twin are promoted only as internal API-contract evidence. No direct
IEEE 1516.1-2025 requirement guaranteeing retraction of a receive-order
callback already queued for service was identified; these cases have empty
requirement/subsection mappings and do not count as normative coverage or
conformance evidence. The installed-package MinGW verified-set CTests passed
4/4 and direct executions passed 4/4 across HLA_EVOKED and HLA_IMMEDIATE.
Focused source-boundary and evidence validation passed. Evidence is
`out/mgw/cpp-tck-time-constrained-retains-queued-tso-20261020/receive-order-multi-attribute-cancellation-promoted.json`
and `.xml`, parity-linked to
`java-tck.receive-order-multi-attribute-update-callback-cancellation` for
source tracking only. No Java provider-runtime execution is claimed.

The resign-no-action-owned-attributes-rejection-boundary scenario and contract
twin passed against the installed package in both callback models (4/4
executions). While the federate owns an object attribute,
`resignFederationExecution(NO_ACTION)` returns `FederateOwnsAttributes`; the
federate remains joined and can subsequently resign with `DELETE_OBJECTS`.
Focused C++ evidence validation and Java catalog/source validation passed.
Evidence is
`resign-no-action-owned-attributes-rejection-boundary-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.resign-no-action-owned-attributes-rejection-boundary`. No provider
rebuild or Java provider-runtime execution is claimed.

The resign-delete-object-lookup-boundary scenario and contract twin passed
against the installed package in both callback models (4/4 executions). After
resign-time `DELETE_OBJECTS` and the standard removal callback, the surviving
federate receives `ObjectInstanceNotKnown` from name-to-handle,
handle-to-name, and known-object-class lookups. Focused C++ evidence validation
and Java catalog/source validation passed. Evidence is
`resign-delete-object-lookup-boundary-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.resign-delete-object-lookup-boundary`. No provider rebuild or Java
provider-runtime execution is claimed.

The remote-delete-object-instance-name-lookup-boundary scenario and contract
twin passed against the installed package in both callback models (4/4
executions). Following remote deletion, the deleting federate's name-to-handle
lookup and the subscriber's handle-to-name lookup both return
`ObjectInstanceNotKnown`. Focused C++ evidence validation and Java
catalog/source validation passed. Evidence is
`remote-delete-object-instance-name-lookup-boundary-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.remote-delete-object-instance-name-lookup-boundary`. No provider
rebuild or Java provider-runtime execution is claimed.

The remote-delete-known-object-class-lookup-boundary scenario and contract
twin passed against the installed package in both callback models (4/4
executions). The deleting federate and, after the standard
`removeObjectInstance` callback, the subscriber both receive
`ObjectInstanceNotKnown` from known-object-class lookup. Focused C++ evidence
validation and Java catalog/source validation passed. Evidence is
`remote-delete-known-object-class-lookup-boundary-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.remote-delete-known-object-class-lookup-boundary`. No provider
rebuild or Java provider-runtime execution is claimed.

The local-delete-object-instance-name-lookup-boundary scenario and contract
twin passed against the installed package in both callback models (4/4
executions). After a subscriber locally forgets a discovered object, its
handle-to-name lookup returns `ObjectInstanceNotKnown`, while the publisher
continues to resolve the object. Focused C++ evidence validation and Java
catalog/source validation passed. Evidence is
`local-delete-object-instance-name-lookup-boundary-verified-20261016.json`
under `out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.local-delete-object-instance-name-lookup-boundary`. No provider
rebuild or Java provider-runtime execution is claimed.

The foreign-object-instance-handle-lookup-boundary scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
An object handle established in another execution is rejected by the public
`getObjectInstanceName` service with `ObjectInstanceNotKnown`; the fixture uses
unequal opaque handle values to avoid assuming cross-execution alias behavior.
Focused C++ evidence validation and Java catalog/source validation passed.
Evidence is
`foreign-object-instance-handle-lookup-boundary-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.foreign-object-instance-handle-lookup-boundary`. No provider rebuild
or Java provider-runtime execution is claimed.

The foreign-object-instance-name-lookup-boundary scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
Each named object resolves in its own federation execution; looking up the
other execution's object name returns `ObjectInstanceNotKnown`. Focused C++
evidence validation and Java catalog/source validation passed. Evidence is
`foreign-object-instance-name-lookup-boundary-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`, parity-linked to
`java-tck.foreign-object-instance-name-lookup-boundary`. No provider rebuild
or Java provider-runtime execution is claimed.

The foreign-federate-name-lookup-boundary scenario and contract twin passed
against the installed package in both callback models (4/4 executions). Each
federate name resolves in its own federation execution; lookup of a name from a
different execution returns `NameNotFound`. Focused C++ evidence validation
and Java catalog/source validation passed. Evidence is
`foreign-federate-name-lookup-boundary-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`; Java parity is explicitly linked to
`java-tck.foreign-federate-name-lookup-boundary`. No provider rebuild or Java
provider-runtime execution is claimed.

The repeated-join-by-member-boundary scenario and contract twin passed against
the installed package in both callback models (4/4 executions). Repeating the
named join through the already joined ambassador returns
`FederateAlreadyExecutionMember`, while the original membership remains
resignable. Focused C++ evidence validation and Java catalog/source validation
passed. Evidence is
`repeated-join-by-member-boundary-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`; the explicit Java parity link is
`java-tck.repeated-join-by-member-boundary`. No provider rebuild or Java
provider-runtime execution is claimed.

The duplicate-federate-name-join-boundary scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
active duplicate name is rejected, then a distinct-name retry succeeds. Focused
C++ evidence validation and Java catalog/source validation passed. Evidence is
`duplicate-federate-name-join-boundary-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`; the catalog parity link is
`java-tck.duplicate-federate-name-join-boundary`. No provider rebuild or Java
provider-runtime execution is claimed.

The adapter-managed automatic pending-acquisition-cancellation scenario and
its contract twin were also exercised, but failed in both callback models.
The fixture reported stale owner-release work / lost post-loss ownership
cleanup and separately lost the pending ownership setup. The failed results
are preserved in
`connection-loss-automatic-cancel-pending-acquisition-adapter-verified-20261016.json`
and
`connection-loss-automatic-cancel-pending-acquisition-contract-adapter-diagnostic-20261016.json`;
focused validators correctly reject them. This pair is not counted as green.

Thirteen additional adapter-backed standard service-report pairs passed under
both callback models (52/52 executions): order/transportation lookup success
and failure; dimension upper-bound and dimension-handle-set queries; range
bounds query and update; region modification commit, creation, and deletion;
dimension name and handle lookup; and object/interaction available-dimensions
queries. Evidence is recorded in
`service-report-order-transportation-lookups-verified-20261016.json`,
`service-report-order-transportation-lookup-failures-verified-20261016.json`,
`service-report-dimension-upper-bound-verified-20261016.json`,
`service-report-dimension-handle-set-verified-20261016.json`,
`service-report-range-bounds-verified-20261016.json`,
`service-report-set-range-bounds-verified-20261016.json`,
`service-report-commit-region-modifications-verified-20261016.json`,
`service-report-create-region-verified-20261016.json`,
`service-report-delete-region-verified-20261016.json`,
`service-report-dimension-name-verified-20261016.json`,
`service-report-dimension-handle-verified-20261016.json`,
`service-report-interaction-dimensions-verified-20261016.json`, and
`service-report-object-dimensions-verified-20261016.json` under
`out/mgw/tck-dse-ro-regional-20261016/`. Every focused C++ result
validation passed; the Java catalog validator remains green.

The timestamped-attribute-update-alternate-advances scenario and contract
twin passed against the installed package in both callback models (4/4
executions). The slice checks the standard alternate time-advance paths for a
queued timestamped attribute update. Focused C++ evidence validation passed;
the Java scenario-ID parity is
`java-tck.timestamped-attribute-update-alternate-advances`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-attribute-update-alternate-advances-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-attribute-update-regulation-reenable scenario and contract
twin also passed against the installed package in both callback models (4/4
executions). This covers queued timestamped attribute delivery across Time
Regulation disable/re-enable with changed lookahead, grant ordering, Query
Lookahead, reflection metadata, and terminal retraction. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is
`java-tck.timestamped-attribute-update-regulation-reenable`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-attribute-update-regulation-reenable-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-attribute-source-resignation-fanout scenario and contract
twin passed against the installed package in both callback models (4/4
executions). One queued timestamped attribute update was delivered to each
constrained recipient after the source resigned, with per-recipient grant,
reflection metadata, and retraction checks. Focused C++ evidence validation
and Java catalog/source validation passed. Java parity is
`java-tck.timestamped-attribute-source-resignation-fanout`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-attribute-source-resignation-fanout-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-attribute-update scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
slice verifies queued regional timestamped attribute delivery, source-region
preservation, retraction, and Time Constrained re-enable behavior. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
`java-tck.timestamped-regional-attribute-update`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-attribute-update-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-attribute-alternate-advances scenario and contract
twin passed against the installed package in both callback models (4/4
executions). The slice exercises Flush Queue Request, Time Advance Request
Available, and Next Message Request Available with grant/query bounds and
backward-time failure checks. Focused C++ evidence validation passed; the Java
scenario-ID parity is
`java-tck.timestamped-regional-attribute-alternate-advances`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-attribute-alternate-advances-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-attribute-association-replacement scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). The standard API slice verifies queued timestamped regional
attribute associations remain correctly targeted across replacement. Focused
C++ evidence validation and Java catalog/source validation passed. Java
scenario-ID parity is
`java-tck.timestamped-regional-attribute-association-replacement`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-attribute-association-replacement-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-attribute-regulation-reenable scenario and contract
twin passed against the installed package in both callback models (4/4
executions). The queued update remained deliverable across Time Regulation
disable/re-enable with changed lookahead while preserving its source-region
snapshot and grant/retraction behavior. Focused C++ evidence validation and
Java catalog/source validation passed. Java scenario-ID parity is
`java-tck.timestamped-regional-attribute-regulation-reenable`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-attribute-regulation-reenable-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-attribute-source-resignation scenario and contract
twin passed against the installed package in both callback models (4/4
executions). The queued regional timestamped attribute update was delivered
after producer resignation with source-region, reflection, ordering, and
retraction assertions. Focused C++ evidence validation and Java catalog/source
validation passed. Java scenario-ID parity is
`java-tck.timestamped-regional-attribute-source-resignation`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-attribute-source-resignation-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-interaction scenario and contract twin passed against
the installed package in both callback models (4/4 executions). The slice
checks timestamped regional interaction delivery, region metadata, and
retraction through the standard API. Focused C++ evidence validation and Java
catalog/source validation passed. Java scenario-ID parity is
`java-tck.timestamped-regional-interaction`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-interaction-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-interaction-regulation-reenable scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). This covers queued timestamped regional interaction
delivery across Time Regulation disable/re-enable with changed lookahead,
including grant and delivery boundaries. Focused C++ evidence validation and
Java catalog/source validation passed. Java scenario-ID parity is
`java-tck.timestamped-regional-interaction-regulation-reenable`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-interaction-regulation-reenable-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-interaction-alternate-advances scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). This covers Flush Queue Request, Time Advance Request
Available, and Next Message Request Available delivery with grant/query
bounds and invalid backward-time checks. Focused C++ evidence validation and
Java catalog/source validation passed. Java scenario-ID parity is
`java-tck.timestamped-regional-interaction-alternate-advances`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-interaction-alternate-advances-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-interaction-no-overlap scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
With no overlapping subscribers, the standard API-visible timestamped send
still returns and terminalizes its retraction handle as specified. Focused C++
evidence validation and Java catalog/source validation passed. Java
scenario-ID parity is
`java-tck.timestamped-regional-interaction-no-overlap`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-interaction-no-overlap-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-interaction-subscription-replacement scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). The case verifies that replacing a regional interaction
subscription suppresses delivery for the prior subscription and permits the
replacement source according to the standard API. Focused C++ evidence
validation and Java catalog/source validation passed. Java scenario-ID parity
is `java-tck.timestamped-regional-interaction-subscription-replacement`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-interaction-subscription-replacement-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-interaction-source-resignation scenario and contract
twin passed against the installed package in both callback models (4/4
executions). A queued timestamped regional interaction was delivered after
producer resignation with the standard delivery and retraction metadata
assertions. Focused C++ evidence validation and Java catalog/source validation
passed. Java scenario-ID parity is
`java-tck.timestamped-regional-interaction-source-resignation`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-interaction-source-resignation-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-regional-interaction-tar-nmr scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
Timestamped regional interactions were delivered before ordinary Time Advance
Request and Next Message Request grants, with the standard grant/delivery
ordering assertions. Focused C++ evidence validation and Java catalog/source
validation passed. Java scenario-ID parity is
`java-tck.timestamped-regional-interaction-tar-nmr`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-interaction-tar-nmr-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-default-region-attribute-alternate-advances scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). The case exercises timestamped default-region attribute
delivery through Flush Queue Request, Time Advance Request Available, and
Next Message Request Available, including the supplied-empty source metadata
boundary. Focused C++ evidence validation and Java catalog/source validation
passed. Java scenario-ID parity is
`java-tck.timestamped-default-region-attribute-alternate-advances`. Evidence
is `out/mgw/tck-dse-ro-regional-20261016/timestamped-default-region-attribute-alternate-advances-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-default-region-attribute-reenable scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
The queued default-region timestamped attribute update remained deliverable
across Time Constrained disable/re-enable with its delivery and grant boundary
assertions. Focused C++ evidence validation and Java catalog/source validation
passed. Java scenario-ID parity is
`java-tck.timestamped-default-region-attribute-reenable`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-default-region-attribute-reenable-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-default-region-attribute-regulation-reenable scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). The queued default-region update survived Time Regulation
disable/re-enable with changed lookahead and retained its delivery boundary.
Focused C++ evidence validation and Java catalog/source validation passed.
Java scenario-ID parity is
`java-tck.timestamped-default-region-attribute-regulation-reenable`. Evidence
is `out/mgw/tck-dse-ro-regional-20261016/timestamped-default-region-attribute-regulation-reenable-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-default-region-attribute-mixed-fanout scenario and contract
twin passed against the installed package in both callback models (4/4
executions). The case verifies fan-out of one timestamped default-region
attribute update to immediate and time-constrained recipients, including their
distinct delivery/grant observations. Focused C++ evidence validation and
Java catalog/source validation passed. Java scenario-ID parity is
`java-tck.timestamped-default-region-attribute-mixed-fanout`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-default-region-attribute-mixed-fanout-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-default-region-interaction scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
case verifies timestamped interaction delivery with the supplied-empty
default-region metadata representation. Focused C++ evidence validation and
Java catalog/source validation passed. Java scenario-ID parity is
`java-tck.timestamped-default-region-interaction`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-default-region-interaction-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-default-region-interaction-alternate-advances scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). The case covers default-region timestamped interaction
delivery through Flush Queue Request, Time Advance Request Available, and
Next Message Request Available with the associated grant/query boundaries.
Focused C++ evidence validation and Java catalog/source validation passed.
Java scenario-ID parity is
`java-tck.timestamped-default-region-interaction-alternate-advances`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-default-region-interaction-alternate-advances-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-default-region-interaction-mixed-fanout scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). The case verifies one timestamped default-region interaction
reaches immediate and time-constrained recipients with their distinct
delivery/grant observations. Focused C++ evidence validation and Java
catalog/source validation passed. Java scenario-ID parity is
`java-tck.timestamped-default-region-interaction-mixed-fanout`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-default-region-interaction-mixed-fanout-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-default-region-interaction-source-resignation scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). A queued timestamped default-region interaction remained
deliverable after producer resignation, with the scenario's standard delivery
and retraction checks. Focused C++ evidence validation and Java catalog/source
validation passed. Java scenario-ID parity is
`java-tck.timestamped-default-region-interaction-source-resignation`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-default-region-interaction-source-resignation-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-default-region-interaction-reenable scenario and contract
twin passed against the installed package in both callback models (4/4
executions). A queued timestamped default-region interaction remained
deliverable across Time Constrained disable/re-enable with its standard grant
and callback-boundary assertions. Focused C++ evidence validation and Java
catalog/source validation passed. Java scenario-ID parity is
`java-tck.timestamped-default-region-interaction-reenable`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-default-region-interaction-reenable-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-default-region-interaction-regulation-reenable scenario and
contract twin passed against the installed package in both callback models
(4/4 executions). A queued timestamped default-region interaction remained
deliverable across Time Regulation disable/re-enable with changed lookahead
and the standard delivery/grant assertions. Focused C++ evidence validation
and Java catalog/source validation passed. Java scenario-ID parity is
`java-tck.timestamped-default-region-interaction-regulation-reenable`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-default-region-interaction-regulation-reenable-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-local-delete-object scenario and contract twin passed against
the installed package in both callback models (4/4 executions). The local
recipient's deletion suppresses its queued timestamped object-removal callback
without affecting the independent delivery path. Focused C++ evidence
validation and Java catalog/source validation passed. Java scenario-ID parity
is `java-tck.timestamped-local-delete-object`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-local-delete-object-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-local-delete-attribute scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
local recipient's deletion suppresses its queued timestamped attribute
reflection while preserving the independent recipient path. Focused C++
evidence validation and Java catalog/source validation passed. Java
scenario-ID parity is `java-tck.timestamped-local-delete-attribute`. Evidence
is `out/mgw/tck-dse-ro-regional-20261016/timestamped-local-delete-attribute-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The alternate-time-advances scenario and contract twin passed against the
installed package in both callback models (4/4 executions). The scenario
exercises alternate time-advance services and rejects backward-time requests.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is `java-tck.timestamped-attribute-update-alternate-advances`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/alternate-time-advances-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The pending-alternate-time-advance-state scenario and contract twin passed
against the installed package in both callback models (4/4 executions). Each
alternate advance request is rejected while another time advance is pending,
as observed through the standard API. Focused C++ evidence validation and
Java catalog/source validation passed. Java parity is
`java-tck.pending-alternate-time-advance-state`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/pending-alternate-time-advance-state-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The timestamped-directed-alternate-advances scenario and contract twin passed
against the installed package in both callback models (4/4 executions).
Timestamped directed interactions were delivered before strict Flush Queue,
Time Advance Request Available, and Next Message Request Available boundaries.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is `java-tck.timestamped-directed-alternate-advances`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-directed-alternate-advances-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The next-message-request scenario and contract twin passed against the
installed package in both callback models (4/4 executions). The next queued
timestamped interaction was delivered before the standard grant callback.
Focused C++ evidence validation and Java catalog/source validation passed.
Java parity is `java-tck.next-message-request`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/next-message-request-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The time-bounds-queries scenario and contract twin passed against the
installed package in both callback models (4/4 executions). The case checks
undefined and minimum no-TSO GALT/LITS results through the standard time-query
API. Focused C++ evidence validation and Java catalog/source validation
passed. Java parity is `java-tck.time-bounds-queries`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/time-bounds-queries-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The available-time-advances-inclusive-galt scenario and contract twin passed
against the installed package in both callback models (4/4 executions).
Timestamped interactions at the inclusive GALT boundary were delivered via
available time advances as asserted through the standard API. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
`java-tck.timestamped-interaction-mixed-advances`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/available-time-advances-inclusive-galt-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The query-lits-source-resignation scenario and contract twin passed against
the installed package in both callback models (4/4 executions). Query LITS
remained defined for a queued timestamped interaction after its source
federate resigned, as observed through the standard query API. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
`java-tck.query-lits-source-resignation`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/query-lits-source-resignation-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The partial-attribute-ownership-transfer scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
case cancels one attribute from a multi-attribute acquisition while allowing
the remaining attribute to transfer, using only standard ownership services
and callbacks. Focused C++ evidence validation and Java catalog/source
validation passed. Java parity is
`java-tck.partial-attribute-ownership-transfer`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/partial-attribute-ownership-transfer-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The ownership-acquisition-if-available scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
case covers the standard If Available acquisition's unavailable and
successful-transfer boundaries through public ownership callbacks and
services. Focused C++ evidence validation and Java catalog/source validation
passed. Java parity is `java-tck.ownership-acquisition-if-available`.
Evidence is
`out/mgw/tck-dse-ro-regional-20261016/ownership-acquisition-if-available-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The attribute-ownership-acquisition-cancellation scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
The standard acquisition request was cancelled while pending, without an
ownership transfer. Focused C++ evidence validation and Java catalog/source
validation passed. Java parity is
`java-tck.attribute-ownership-acquisition-cancellation`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/attribute-ownership-acquisition-cancellation-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The attribute-ownership-release-denied scenario and contract twin passed
against the installed package in both callback models (4/4 executions). The
ordinary acquisition request was denied and current attribute ownership was
preserved, using only standard callbacks and ownership services. Focused C++
evidence validation and Java catalog/source validation passed. Java parity is
`java-tck.attribute-ownership-release-denied`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/attribute-ownership-release-denied-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

The attribute-ownership-divestiture-if-wanted scenario and contract twin
passed against the installed package in both callback models (4/4 executions).
A pending ordinary acquisition was transferred through the standard
Divestiture If Wanted service and callback path. Focused C++ evidence
validation and Java catalog/source validation passed. Java parity is
`java-tck.ownership`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/attribute-ownership-divestiture-if-wanted-verified-20261016.json`
with matching JUnit output. No provider rebuild or Java provider-runtime
execution is claimed.

Four additional scenario/contract pairs passed against the installed package
in both callback models (16 executions): mixed-order attribute passel
retraction, timestamped attribute sender-regulation transition, Send Message
while Time Granted, and timestamped interaction preferred-RECEIVE conversion.
Focused C++ catalog/result validation and Java catalog/source validation
passed; all four Java parity IDs are linked. The mixed-order passel and sender-
regulation contract records remain explicitly experimental public-API test
shapes, while the other two retain candidate requirement traceability; this
runtime evidence is not itself interoperability or conformance evidence. The
result artifact is
`out/mgw/tck-dse-ro-regional-20261016/timestamped-state-boundaries-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The ownership-acquisition-cancellation-transfer-race scenario and contract
twin also passed the installed-package gate in both callback models (4
executions). CTest passed 4/4 after refreshing the focused scenario selection;
the first attempt correctly reported no registered tests because the reused
build tree still held the previous slice's filter. The contract explicitly
classifies this public-API test shape as experimental and not conformance
evidence. Focused C++ source/result validation and Java catalog/source
validation passed, with parity ID
`java-tck.ownership-acquisition-cancellation-transfer-race`. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/ownership-acquisition-cancellation-transfer-race-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The update-rate-queries scenario and contract twin passed against the installed
package in both callback models (4 executions). The adapter supplied the rate
FOM, object/attribute names, and `TckSlow` designator. The scenarios verified
named-rate lookup, active/passive/default subscription results, unsubscribe
reset, and invalid designator/object/attribute boundaries. Focused C++
catalog/source/result validation and Java catalog/source validation passed;
Java parity is `java-tck.update-rate-queries`. Its contract remains explicitly
experimental public-API traceability, not conformance evidence. Evidence is
`out/mgw/tck-dse-ro-regional-20261016/update-rate-queries-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

After the update-rate query and ordinary mixed-rate gates, the
timestamped-attribute-update-rate-reduction scenario and contract twin passed
both callback models (4 executions). With the adapter's rich FOM, rate
designator, logical-time implementation, and standard MIM, the pair verified
reliable timestamped delivery, best-effort passel suppression, grant
progression, and the standard retraction terminal boundary. Focused C++
catalog/source/result validation and Java catalog/source validation passed;
parity is `java-tck.timestamped-attribute-update-rate-reduction`. The contract
remains experimental public-API evidence, not conformance evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/timestamped-attribute-update-rate-reduction-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The directed-interaction-subscription-kind scenario and contract twin passed
against the installed package in both callback models (4 executions). The
standard by-ownership mode delivered only for a target owned by the recipient;
the universal mode delivered for the registered target independently of
ownership. Target identity, parameters, tag, producer, and transportation were
checked. Focused C++ source/result validation and Java catalog/source
validation passed; parity is
`java-tck.directed-interaction-subscription-kind`. Its contract is explicitly
experimental public-API evidence, not a conformance claim. Result:
`out/mgw/tck-dse-ro-regional-20261016/directed-interaction-subscription-kind-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The directed-interaction-publication-send-fence scenario and contract twin
also passed against the installed package in both callback models (4
executions). The case verified initial target delivery, the standard
`InteractionClassNotPublished` boundary after whole-class unpublication, no
callback for the rejected send, and delivery after republication with the
parameter, tag, producer, and transportation metadata intact. Focused C++
source/result validation and Java catalog/source validation passed; Java parity
is `java-tck.directed-interaction-publication-send-fence`. The linked contract
remains experimental public-API evidence, not conformance evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/directed-interaction-publication-send-fence-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The baseline `directed-interaction-contract` scenario passed under both
callback models (2 executions). The standard-API case covers directed
publication, by-ownership and universal subscriptions, target routing,
delivery, invalid-handle errors, and pre-connect/pre-join service boundaries.
Focused C++ source/result validation and Java catalog/source validation passed;
parity is `java-tck.directed-interactions`. The contract remains experimental
public-API evidence, not conformance evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/directed-interaction-contract-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The standalone `attribute-interaction-contract` scenario also passed against
the installed package under both callback models (2 executions). It combines
ordinary attribute Update/Reflect and interaction Send/Receive behavior,
including values, parameters, tags, producer identity, transportation, and
pre-connect/pre-join service boundaries. Focused C++ source/result validation
and Java catalog/source validation passed; parity is
`java-tck.attribute-interaction`. Its linked contract is experimental
public-API evidence, not conformance evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/attribute-interaction-contract-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The pair `federate-mom-multiple-interaction-class-full-unpublication-query`
and its contract twin passed against the installed package under both callback
models (4 executions). After both adapter-selected ordinary interaction
classes were unpublished, the standard MIM returned the exact NULL response
for the publication report. The test and adapter use only official HLA APIs,
the standard MIM/FOM inputs, and standard-library source; Java parity is
`java-tck.federate-mom-multiple-interaction-class-full-unpublication-query`.
Focused C++ source/result validation and Java catalog/source validation passed.
The linked contract is experimental public-API evidence, not conformance
evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-full-interaction-unpublication-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The pair `federate-mom-multiple-interaction-subscription-full-unsubscribe-query`
and its contract twin passed against the installed package under both callback
models (4 executions). It verifies that removing the last interaction
subscription produces the standard MIM NULL response, after the intermediate
state retains the remaining application subscription. The adapter supplies
the IEEE 1516.2-2025 MIM, FOM, endpoint, and callback configuration; the
portable source uses only official HLA APIs and the C++ standard library.
Java parity is
`java-tck.federate-mom-multiple-interaction-subscription-full-unsubscribe-query`.
Focused C++ source/result validation and Java catalog/source validation passed.
The contract remains experimental public-API evidence, not conformance
evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-full-interaction-subscription-unsubscribe-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The partial-unsubscribe pair `federate-mom-multiple-interaction-subscription-unsubscribe-query`
and its contract twin passed against the installed package under both callback
models (4 executions). It verifies that a fresh HLArequestSubscriptions MIM
report retains the active application interaction after the passive
HLAreportServiceInvocation subscription is removed. Java parity is
`java-tck.federate-mom-multiple-interaction-subscription-unsubscribe-query`.
The adapter supplies the 2025 MIM/FOM, endpoint, and callback configuration;
the portable source uses only official HLA APIs and the C++ standard library.
Focused C++ source/result validation and Java catalog/source validation passed.
The contract is experimental public-API evidence, not conformance evidence.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-partial-interaction-subscription-unsubscribe-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The mixed interaction-subscription query pair
`federate-mom-multiple-interaction-subscription-query` and its contract twin
passed against the installed package under both callback models (4
executions). The MIM report contains exactly the active application and
passive HLAreportServiceInvocation subscriptions with their distinct states,
and the directed-interaction list has the expected shaped NULL response.
Java parity is `java-tck.federate-mom-multiple-interaction-subscription-query`.
Adapter inputs remain the standard MIM/FOM, endpoint, class names, and callback
configuration; the portable source uses only official HLA APIs and the C++
standard library. Focused C++ source/result and Java catalog/source validation
passed. The contract is experimental public-API evidence, not conformance
evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-mixed-interaction-subscriptions-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The passive-interaction subscription report pair
`federate-mom-passive-interaction-subscription-query` and its contract twin
passed against the installed package under both callback models (4
executions). It verifies an active object-attribute subscription alongside a
passive interaction subscription, including the adapter-selected update-rate
name and the standard empty directed-interaction response. Java parity is
`java-tck.federate-mom-passive-interaction-subscription-query`. Adapter inputs
include application and rate FOMs, the IEEE 1516.2-2025 MIM, endpoint, names,
and callback configuration; portable source is official HLA API plus standard
library only. Focused C++ source/result and Java catalog/source validation
passed. The contract is experimental public-API evidence, not conformance
evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-passive-interaction-subscription-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The passive-to-active interaction-subscription transition pair
`federate-mom-passive-interaction-subscription-activation-query` and its
contract twin passed against the installed package under both callback models
(4 executions). The standard MIM report reflects activation of the interaction
subscription while preserving the adapter-selected object-subscription state
and the empty directed-interaction response. Java parity is
`java-tck.federate-mom-passive-interaction-subscription-activation-query`.
Adapter inputs include the 2025 MIM/FOM, endpoint, class names, and callback
configuration; portable source is official HLA API plus standard library
only. Focused C++ source/result and Java catalog/source validation passed. The
contract remains experimental public-API evidence, not conformance evidence.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-passive-interaction-subscription-activation-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The object-attribute partial-unsubscribe pair
`federate-mom-object-attribute-partial-unsubscribe-query` and its contract
twin passed against the installed package under both callback models (4
executions). After removing one of two adapter-selected attributes, the
standard MIM report retained the class and exactly the remaining attribute.
Java parity is
`java-tck.federate-mom-object-attribute-partial-unsubscribe-query`. The P0
dimensionless FOM, standard MIM, endpoint, names, and callback configuration
remain adapter supplied; portable source uses only official HLA APIs and the
C++ standard library. Focused C++ source/result and Java catalog/source
validation passed. The contract is experimental public-API evidence, not
conformance evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-attribute-partial-unsubscribe-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The full object-attribute unsubscribe pair
`federate-mom-object-attribute-full-unsubscribe-query` and its contract twin
passed against the installed package under both callback models (4
executions). Removing the complete two-attribute subscription yields the
standard MIM zero-class NULL response, while the other subscription reports
retain their specified empty shapes. Java parity is
`java-tck.federate-mom-object-attribute-full-unsubscribe-query`. The P0 FOM,
standard MIM, endpoint, names, and callback configuration remain adapter
supplied; portable source uses only official HLA APIs and the C++ standard
library. Focused C++ source/result and Java catalog/source validation passed.
The contract is experimental public-API evidence, not conformance evidence.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-attribute-full-unsubscribe-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The whole-class object unsubscribe pair
`federate-mom-object-class-full-unsubscribe-query` and its contract twin
passed against the installed package under both callback models (4
executions). The standard MIM query returns the NULL object-subscription
response after the distinct whole-class unsubscribe service removes the
class. Java parity is
`java-tck.federate-mom-object-class-full-unsubscribe-query`. Adapter-supplied
P0 FOM, MIM, endpoint, class/attribute names, and callback configuration keep
the portable source on official HLA APIs and the C++ standard library.
Focused C++ source/result and Java catalog/source validation passed. The
contract is experimental public-API evidence, not conformance evidence.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-class-full-unsubscribe-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The complete object-class attribute subscription query pair
`federate-mom-object-class-complete-attribute-subscription-query` and its
contract twin passed against the installed package under both callback models
(4 executions). The MIM report contains the exact adapter-configured complete
application-attribute set and inherited `HLAprivilegeToDeleteObject`.
Java parity is
`java-tck.federate-mom-object-class-complete-attribute-subscription-query`.
The adapter supplies the P0 FOM, standard MIM, names, endpoint, and callback
configuration; the portable source uses official HLA APIs and standard
library only. Focused C++ source/result and Java catalog/source validation
passed. The contract is experimental public-API evidence, not conformance
evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-complete-object-attribute-subscription-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The passive complete object-class attribute subscription pair
`federate-mom-object-class-passive-complete-attribute-subscription-query` and
its contract twin passed against the installed package under both callback
models (4 executions). It verifies the complete adapter-configured attribute
set is reported with passive state and preserves the expected MIM companion
reports. Java parity is
`java-tck.federate-mom-object-class-passive-complete-attribute-subscription-query`.
Adapter-supplied P0 FOM, MIM, endpoint, names, and callback configuration keep
the portable source to official HLA APIs and the C++ standard library.
Focused C++ source/result and Java catalog/source validation passed. The
contract is experimental public-API evidence, not conformance evidence.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-passive-complete-object-attribute-subscription-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The complete object-class attribute subscription activation pair
`federate-mom-object-class-complete-attribute-subscription-activation-query`
and its contract twin passed against the installed package under both callback
models (4 executions). After transitioning the full adapter-configured set
from passive to active, the standard MIM report reflected the active state and
exact attribute set. Java parity is
`java-tck.federate-mom-object-class-complete-attribute-subscription-activation-query`.
The provider, FOM/MIM, endpoint, attribute names, and callback configuration
are adapter supplied; portable source uses only official HLA APIs and the C++
standard library. Focused C++ source/result and Java catalog/source validation
passed. The contract is experimental public-API evidence, not conformance
evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-complete-object-attribute-subscription-activation-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The full object-attribute unpublication pair
`federate-mom-object-class-full-attribute-unpublication-query` and its
contract twin passed against the installed package under both callback models
(4 executions). Unpublishing the complete adapter-configured application
attribute set yields the standard MIM zero-class NULL publication report with
no class or attribute-list parameters. Java parity is
`java-tck.federate-mom-object-class-full-attribute-unpublication-query`.
Adapter inputs include the P0 FOM, standard MIM, endpoint, names, and callback
configuration; portable source uses official HLA APIs and standard library
only. Focused C++ source/result and Java catalog/source validation passed. The
contract is experimental public-API evidence, not conformance evidence.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-class-full-attribute-unpublication-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The partial object-attribute unpublication pair
`federate-mom-object-class-attribute-unpublication-query` and its contract
twin passed against the installed package under both callback models (4
executions). After one published application attribute was withdrawn, the
standard MIM reported exactly the remaining application attribute. Java parity
is `java-tck.federate-mom-object-class-attribute-unpublication-query`.
Adapter-supplied P0 FOM, MIM, endpoint, names, and callback configuration keep
portable source to official HLA APIs and the C++ standard library. Focused C++
source/result and Java catalog/source validation passed. The contract is
experimental public-API evidence, not conformance evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-class-partial-attribute-unpublication-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The baseline publication query pair `federate-mom-publication-query` and its
contract twin passed against the installed package under both callback models
(4 executions). The standard MIM reports the published object class/attribute
and interaction class, and the required directed-interaction publication
report is the expected NULL response. Java parity is
`java-tck.federate-mom-publication-query`. Provider/FOM/MIM, endpoint, names,
and callback configuration remain adapter supplied; portable source uses
only official HLA APIs and the C++ standard library. Focused C++ source/result
and Java catalog/source validation passed. The contract is experimental
public-API evidence, not conformance evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-publication-query-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The complete object-class publication pair
`federate-mom-complete-object-class-publication-query` and its contract twin
passed against the installed package under both callback models (4
executions). The standard MIM report contains exactly the adapter-configured
application attribute set plus inherited `HLAprivilegeToDeleteObject`. Java
parity is `java-tck.federate-mom-complete-object-class-publication-query`.
The adapter supplies the P0 FOM, standard MIM, endpoint, names, and callback
configuration; portable source uses official HLA APIs and the C++ standard
library only. Focused C++ source/result and Java catalog/source validation
passed. The contract is experimental public-API evidence, not conformance
evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-complete-object-class-publication-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The partial interaction-class unpublication pair
`federate-mom-interaction-class-partial-unpublication-query` and its contract
twin passed against the installed package under both callback models (4
executions). After one of two adapter-selected ordinary interaction classes
was unpublished, the standard MIM publication report retained the remaining
class. Java parity is
`java-tck.federate-mom-interaction-class-partial-unpublication-query`.
Adapter-supplied FOM/MIM, endpoint, class names, and callback configuration
keep portable source on official HLA APIs and the C++ standard library.
Focused C++ source/result and Java catalog/source validation passed. The
contract is experimental public-API evidence, not conformance evidence.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-interaction-class-partial-unpublication-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The whole interaction-class unpublication pair
`federate-mom-interaction-class-whole-unpublication-query` and its contract
twin passed against the installed package under both callback models (4
executions). The standard MIM returned the exact NULL interaction-publication
report after whole-class unpublication; the companion directed-publication
report was checked according to its defined shape without asserting unrelated
cross-service effects. Java parity is
`java-tck.federate-mom-interaction-class-whole-unpublication-query`.
Adapter-supplied FOM/MIM, endpoint, names, and callback configuration keep
portable source to official HLA APIs and the C++ standard library. Focused C++
source/result and Java catalog/source validation passed. The contract is
experimental public-API evidence, not conformance evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-interaction-class-whole-unpublication-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The multiple directed-publication query pair
`federate-mom-multiple-directed-publication-query` and its contract twin
passed against the installed package under both callback models (4
executions). The standard MIM reported one directed-publication record for
each of two adapter-selected object classes, matched each interaction class,
and reported the aggregate class count. The test uses the standard directed
publication service but no DDM regions. Java parity is
`java-tck.federate-mom-multiple-directed-publication-query`. Adapter inputs
include provider package, FOM/MIM, endpoint, class names, and callback
configuration; portable source uses only official HLA APIs and standard
library. Focused C++ source/result and Java catalog/source validation passed.
The contract is experimental public-API evidence, not conformance evidence.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-multiple-directed-publication-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The partial directed-publication unpublish pair
`federate-mom-multiple-directed-publication-partial-unpublish-query` and its
contract twin passed against the installed package under both callback models
(4 executions). After removing the inherited directed interaction from the
derived object class, the MIM report retained that class's other directed
interaction and the separate base-class publication. Java parity is
`java-tck.federate-mom-multiple-directed-publication-partial-unpublish-query`.
The adapter supplies provider, FOM/MIM, endpoint, names, and callback
configuration; the portable scenario uses only standard HLA APIs and no DDM
regions. Focused C++ source/result and Java catalog/source validation passed.
The contract remains experimental public-API evidence, not conformance
evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-multiple-directed-publication-partial-unpublish-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The full directed-publication unpublish pair
`federate-mom-multiple-directed-publication-full-unpublish-query` and its
contract twin passed against the installed package under both callback models
(4 executions). After all adapter-selected directed publications were
removed, the standard MIM returned the defined NULL directed-publication
report while ordinary object-attribute and interaction publications remained.
Java parity is
`java-tck.federate-mom-multiple-directed-publication-full-unpublish-query`.
Adapter-supplied provider/FOM/MIM, endpoint, class names, and callback
configuration keep portable source to official HLA APIs and standard library.
Focused C++ source/result and Java catalog/source validation passed. The
contract is experimental public-API evidence, not conformance evidence.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-multiple-directed-publication-full-unpublish-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The multiple directed-subscription query pair
`federate-mom-multiple-directed-subscription-query` and its contract twin
passed against the installed package under both callback models (4
executions). The standard MIM reports included directed subscriptions under
both adapter-selected object classes; after set-based unsubscribe of the
primary class group, the second query retained only the secondary group.
Java parity is
`java-tck.federate-mom-multiple-directed-subscription-query`. Adapter-supplied
FOM/MIM, provider, endpoint, class names, and callback configuration keep
portable source to official HLA APIs and standard library; no DDM regions are
used. Focused C++ source/result and Java catalog/source validation passed.
The contract is experimental public-API evidence, not conformance evidence.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-multiple-directed-subscription-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The full directed-subscription unsubscribe pair
`federate-mom-multiple-directed-subscription-full-unsubscribe-query` and its
contract twin passed against the installed package under both callback models
(4 executions). After set-based removal of the primary class group and
class-scoped removal of the remaining group, the standard MIM returned the
defined NULL directed-subscription response. Java parity is
`java-tck.federate-mom-multiple-directed-subscription-full-unsubscribe-query`.
Provider/FOM/MIM, endpoint, class names, and callback configuration are
adapter supplied; portable source uses only official HLA APIs and the C++
standard library, with no DDM regions. Focused C++ source/result and Java
catalog/source validation passed. The contract is experimental public-API
evidence, not conformance evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-multiple-directed-subscription-full-unsubscribe-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

The object-instance information pair
`federate-mom-object-instance-information` and its contract twin passed
against the installed package under both callback models (4 executions). Its
MIM requests cover an object owned by the subject, a known object without
requester-owned attributes, and the NULL response after Local Delete Object
Instance. Java parity is
`java-tck.federate-mom-object-instance-information`. Provider/FOM/MIM,
endpoint, object names, and callback configuration remain adapter supplied;
the portable source uses official HLA APIs and standard library, including
public handle decoding. Focused C++ source/result and Java catalog/source
validation passed. The contract is experimental public-API evidence, not
conformance evidence. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-instance-information-verified-20261016.json`.
No provider rebuild or Java provider-runtime execution is claimed.

Fresh installed-package verification of
`joined-federate-mom-object-instances-updated-report` and its contract twin
passed all four focused CTest cases and both direct callback-model runs. The
scenario confirms that repeated ordinary updates to one instance do not
inflate the MIM's class-based count of distinct updated instances. C++ source,
catalog, and result validation and Java catalog/source validation passed.
Java parity is `java-tck.federate-mom-updated-object-report`; the contract is
experimental public-API evidence, not conformance evidence. Provider rebuild
and Java provider-runtime execution were not performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-object-instances-updated-report-verified-20261016.json`.

Fresh installed-package verification of
`joined-federate-mom-object-instances-updated-multi-class-report` and its
contract twin passed all four focused CTest cases and both direct callback
models. With adapter-supplied ordinary and multi-attribute FOM modules, the
scenario confirms independent counts for two object classes despite repeated
updates to individual instances, and checks standard reflection metadata.
Focused C++ source/result and Java catalog/source validation passed. Java
parity is `java-tck.federate-mom-updated-multi-class-object-report`; the
contract is experimental public-API evidence, not conformance evidence. No
provider rebuild or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-object-instances-updated-multi-class-report-verified-20261016.json`.

Fresh installed-package verification of
`joined-federate-mom-object-instances-updated-null-report` and its contract
twin passed all four focused CTest cases and direct runs under both callback
models. With no successful object updates, the requester received exactly one
reliable standard report whose `HLAobjectInstanceCounts` value was undefined
or an empty standard variable array. C++ source/result and Java catalog/source
validation passed. Java parity is
`java-tck.federate-mom-updated-null-object-report`; the contract remains
experimental public-API evidence, not conformance evidence. No provider rebuild
or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-object-instances-updated-null-report-verified-20261016.json`.

Fresh installed-package verification of
`joined-federate-mom-object-instances-reflected-null-report` and its contract
twin passed all four focused CTest cases and direct runs under both callback
models. With no Reflect Attribute Values invocations for the subject, the
requester received exactly one reliable standard report with an undefined or
empty `HLAobjectInstanceCounts` value. C++ source/result and Java catalog/source
validation passed. Java parity is
`java-tck.federate-mom-reflected-null-object-report`; the contract remains
experimental public-API evidence, not conformance evidence. No provider rebuild
or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-object-instances-reflected-null-report-verified-20261016.json`.

Fresh installed-package verification of
`joined-federate-mom-object-instances-reflected-report` and its contract twin
passed all four focused CTest cases and direct runs under both callback
models. A subject's two registered instances generated three receive-order
reflections; the distinct requester queried the subscribed target and decoded
one reliable class-count record for two distinct reflected instances. The
adapter-selected attribute is standard `HLAbyte`, and no DDM region APIs are
used. C++ source/result and Java catalog/source validation passed. Java parity
is `java-tck.federate-mom-reflected-object-report`; the contract remains
experimental public-API evidence, not conformance evidence. No provider rebuild
or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-object-instances-reflected-report-verified-20261016.json`.

Fresh installed-package verification of
`joined-federate-mom-object-instances-reflected-timestamped-report` and its
contract twin passed all four focused CTest cases and direct runs under both
callback models. The constrained target received three timestamped Reflect
Attribute Values callbacks before its grant, with logical time and retraction
metadata verified; the standard MIM report counted two distinct instances
despite a repeated update. C++ source/result and Java catalog/source validation
passed. Java parity is
`java-tck.federate-mom-reflected-timestamped-object-report`; the contract
remains experimental public-API evidence, not conformance evidence. No provider
rebuild or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-object-instances-reflected-timestamped-report-verified-20261016.json`.

Fresh installed-package verification of
`joined-federate-mom-object-instances-updated-timestamped-report` and its
contract twin passed all four focused CTest cases and direct runs under both
callback models. The time-constrained observer verified both timestamped
reflections, including value, tag, logical time, producer, sent/received order,
transport, and retraction handle; both distinct updated instances were
reported through the standard MIM class-count records. C++ source/result and
Java catalog/source validation passed. Java parity is
`java-tck.federate-mom-updated-timestamped-object-report`; the contract remains
experimental public-API evidence, not conformance evidence. No provider rebuild
or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-object-instances-updated-timestamped-report-verified-20261016.json`.

Fresh installed-package verification of
`joined-federate-mom-object-instances-reflected-multi-class-report` and its
contract twin passed all four focused CTest cases and direct runs under both
callback models. The subscribed target received six receive-order reflection
callbacks across two classes, including repeated updates to one instance per
class; the distinct requester decoded separate standard MIM counts of two for
each class. Adapter-supplied FOM modules and names select both classes and
attributes. C++ source/result and Java catalog/source validation passed. Java
parity is `java-tck.federate-mom-reflected-multi-class-object-report`; the
contract remains experimental public-API evidence, not conformance evidence.
No provider rebuild or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-object-instances-reflected-multi-class-report-verified-20261016.json`.

Fresh installed-package verification of
`joined-federate-mom-object-instances-that-can-be-deleted-report` and its
contract twin passed all four focused CTest cases and direct runs under both
callback models. The standard joined-federate MOM request reported deletable
object counts of two, one, and zero as the owner registered two instances and
deleted them in turn. The test also checks the reliable one-parameter report
metadata and decodes class counts using public standard data elements. C++
source/result and Java catalog/source validation passed. Java parity is
`java-tck.federate-mom-deletable-object-report`; the contract remains
experimental public-API evidence, not conformance evidence. No provider rebuild
or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/joined-federate-mom-object-instances-that-can-be-deleted-report-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-object-class-complete-attribute-subscription-query` and its
contract twin passed all four focused CTest cases and direct runs under both
callback models. The standard MOM report contained the exact adapter-selected
complete application-attribute set plus inherited
`HLAprivilegeToDeleteObject`. C++ source/result and Java catalog/source
validation passed. Java parity is
`java-tck.federate-mom-object-class-complete-attribute-subscription-query`;
the contract remains experimental public-API evidence, not conformance
evidence. No provider rebuild or Java provider-runtime execution was performed.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-class-complete-attribute-subscription-query-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-object-class-passive-complete-attribute-subscription-query` and
its contract twin passed all four focused CTest cases and direct runs under
both callback models. The report preserved the full adapter-configured
attribute set while marking the subscription passive and retained the expected
MIM companion reports. C++ source/result and Java catalog/source validation
passed. Java parity is
`java-tck.federate-mom-object-class-passive-complete-attribute-subscription-query`;
the contract remains experimental public-API evidence, not conformance
evidence. No provider rebuild or Java provider-runtime execution was performed.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-class-passive-complete-attribute-subscription-query-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-object-class-complete-attribute-subscription-activation-query`
and its contract twin passed all four focused CTest cases and direct runs
under both callback models. Activating the full adapter-configured object
class subscription changed the standard MIM state to active while preserving
the exact attribute set. C++ source/result and Java catalog/source validation
passed. Java parity is
`java-tck.federate-mom-object-class-complete-attribute-subscription-activation-query`;
the contract remains experimental public-API evidence, not conformance
evidence. No provider rebuild or Java provider-runtime execution was performed.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-class-complete-attribute-subscription-activation-query-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-object-class-full-attribute-unpublication-query` and its
contract twin passed all four focused CTest cases and direct runs under both
callback models. Removing the entire adapter-configured application attribute
set produced the standard MIM NULL publication response with no class or
attribute-list parameters. C++ source/result and Java catalog/source
validation passed. Java parity is
`java-tck.federate-mom-object-class-full-attribute-unpublication-query`; the
contract remains experimental public-API evidence, not conformance evidence.
No provider rebuild or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-class-full-attribute-unpublication-query-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-object-class-whole-unpublication-query` and its contract twin
passed all four focused CTest cases and direct runs under both callback
models. Whole-class unpublication returned the standard MIM NULL publication
response, distinct from unpublishing the complete attribute set. C++
source/result and Java catalog/source validation passed. Java parity is
`java-tck.federate-mom-object-class-whole-unpublication-query`; the contract
remains experimental public-API evidence, not conformance evidence. No
provider rebuild or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-class-whole-unpublication-query-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-interaction-class-whole-unpublication-query` and its contract
twin passed all four focused CTest cases and direct runs under both callback
models. Whole-class interaction unpublication returned the standard MIM NULL
interaction-publication response and checked the companion report's defined
shape. C++ source/result and Java catalog/source validation passed. Java parity
is `java-tck.federate-mom-interaction-class-whole-unpublication-query`; the
contract remains experimental public-API evidence, not conformance evidence.
No provider rebuild or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-interaction-class-whole-unpublication-query-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-interaction-class-partial-unpublication-query` and its contract
twin passed all four focused CTest cases and direct runs under both callback
models. After one published interaction class was removed, the standard MIM
publication report retained the remaining class and its expected parameter
structure. C++ source/result and Java catalog/source validation passed. Java
parity is `java-tck.federate-mom-interaction-class-partial-unpublication-query`;
the contract remains experimental public-API evidence, not conformance
evidence. No provider rebuild or Java provider-runtime execution was performed.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-interaction-class-partial-unpublication-query-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-multiple-interaction-class-full-unpublication-query` and its
contract twin passed all four focused CTest cases and direct runs under both
callback models. After both ordinary interaction classes were unpublished,
the standard MIM returned the exact NULL interaction-publication response;
the companion report retained its required shape. C++ source/result and Java
catalog/source validation passed. Java parity is
`java-tck.federate-mom-multiple-interaction-class-full-unpublication-query`;
the contract remains experimental public-API evidence, not conformance
evidence. No provider rebuild or Java provider-runtime execution was performed.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-multiple-interaction-class-full-unpublication-query-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-complete-object-class-publication-query` and its contract twin
passed all four focused CTest cases and direct runs under both callback
models. The standard MIM report matched the complete adapter-configured
application attribute publication and included inherited
`HLAprivilegeToDeleteObject`. C++ source/result and Java catalog/source
validation passed. Java parity is
`java-tck.federate-mom-complete-object-class-publication-query`; the contract
remains experimental public-API evidence, not conformance evidence. No
provider rebuild or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-complete-object-class-publication-query-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-object-class-attribute-unpublication-query` and its contract
twin passed all four focused CTest cases and direct runs under both callback
models. Ordinary attribute unpublication left exactly the expected remaining
application attributes in the standard MIM report, with inherited
`HLAprivilegeToDeleteObject` handled separately. C++ source/result and Java
catalog/source validation passed. Java parity is
`java-tck.federate-mom-object-class-attribute-unpublication-query`; the
contract remains experimental public-API evidence, not conformance evidence.
No provider rebuild or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-object-class-attribute-unpublication-query-verified-20261016.json`.

Fresh installed-package verification of `federate-mom-publication-query` and
its contract twin passed all four focused CTest cases and direct runs under
both callback models. The standard MIM reported the adapter-configured object
class/attribute and interaction class, while the directed-interaction
publication response was the required NULL. C++ source/result and Java
catalog/source validation passed. Java parity is
`java-tck.federate-mom-publication-query`; the contract remains experimental
public-API evidence, not conformance evidence. No provider rebuild or Java
provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-publication-query-verified-20261016.json`.

Fresh installed-package verification of
`federate-mom-multiple-interaction-class-full-unpublication-query` and its
contract twin passed all four focused CTest cases and direct runs under both
callback models. The populated report contained the two adapter-selected
ordinary interaction classes; after both were unpublished, the standard MIM
reported the exact zero-class NULL response while the object-class report
remained independent. C++ source/result and Java catalog/source validation
passed. Java parity is
`java-tck.federate-mom-multiple-interaction-class-full-unpublication-query`;
the contract is experimental public-API evidence, not conformance evidence.
No provider rebuild or Java provider-runtime execution was performed. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-multiple-interaction-class-full-unpublication-verified-20261016.json`.

Fresh installed-package verification of the baseline active object-and-
interaction subscription query/contract pair passed all four focused CTest
cases and direct runs under both callback models. The standard MIM reported
the adapter-selected active application subscriptions and the expected empty
directed-interaction subscription response. Java parity is
`java-tck.federate-mom-subscription-query`. The portable source uses official
HLA APIs and standard-library types only; provider/FOM/MIM/endpoint/callback
configuration is adapter supplied. C++ source/result and Java catalog/source
validation passed. Contract status is experimental public-API evidence, not
conformance evidence. No provider rebuild or Java provider-runtime execution.
Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-subscription-query-verified-20261016.json`.

The empty-subscription and directed-subscription MOM query pairs were then
verified against the installed package, each passing four focused CTest cases
and direct runs across both callback models. The empty state returned the
standard shaped NULL reports; the directed state reported the adapter-selected
directed subscription while ordinary subscription reports remained in their
defined empty shape. Java parities are
`java-tck.federate-mom-empty-subscription-query` and
`java-tck.federate-mom-directed-subscription-query`. C++ source/result and
Java catalog/source validation passed. These contracts are experimental
public-API evidence, not conformance claims; no provider rebuild or Java
provider-runtime execution was performed. Results:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-empty-subscription-query-verified-20261016.json` and
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-directed-subscription-query-verified-20261016.json`.

The passive-object/active-interaction subscription MOM query and contract
passed fresh installed-package verification: four focused CTest cases and
direct runs under HLA_EVOKED and HLA_IMMEDIATE. The standard MIM preserved the
passive object subscription state, active interaction subscription, and
defined empty directed-subscription report. Java parity is
`java-tck.federate-mom-passive-subscription-query`. C++ source/result and Java
catalog/source validation passed. Adapter configuration supplies provider,
FOM/MIM, endpoint, names, and callback model; portable source remains official
HLA API plus standard library. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-passive-subscription-query-verified-20261016.json`.

The federate-scoped FOM-module content report and its contract passed the
installed-package gate under both callback models: all four focused CTest
cases and direct runs were green. A distinct joined federate requested the
adapter-supplied module and the standard MIM report preserved the requested
module indicator, XML content, and reliable delivery. Java parity is
`java-tck.federate-mom-fom-module-content-report`. Provider/FOM/MIM/endpoint
and callback settings remain adapter supplied; portable code is official HLA
API plus the C++ standard library. C++ source/result and Java catalog/source
validation passed. This is experimental public-API evidence, not conformance;
no provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-fom-module-content-report-verified-20261016.json`.

The standard federate MOM exception-report delivery pair and the missing-
parameter pair both passed fresh installed-package verification: four focused
CTest cases and direct runs under each callback model. Malformed parameter
values and omission of `HLAsyncPointName` produced the expected reliable
`HLAreportMOMexception` payload with `HLAparameterError` true. Java parity is
linked for both scenarios. The provider and standard MIM remain adapter
inputs; portable source uses official HLA APIs and standard-library types.
C++ source/result and Java catalog/source validation passed. These contracts
are experimental public-API evidence, not conformance claims; no provider
rebuild or Java provider-runtime execution. Results:
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-exception-report-delivery-verified-20261016.json` and
`out/mgw/tck-dse-ro-regional-20261016/federate-mom-exception-missing-parameter-verified-20261016.json`.

The exact `ownership-query-partition-cleanup` scenario/contract pair was
re-verified against the installed package, passing all four focused CTest
cases and direct runs under both callback models. It checks mixed owned and
unowned query results, invalid handles, and suppresses stale pending results
after object removal. The adapter supplies the multi-attribute FOM, provider,
endpoint, and callback model. Java parity is
`java-tck.ownership-query-partition-cleanup`; C++ source/result and Java
catalog/source validation passed. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/ownership-query-partition-cleanup-verified-20261016.json`.

The `ownership-query-save-restore-results` pair also passed all four focused
CTest cases and direct runs under both callback models against the installed
package. After save, live ownership transfer, and restore, the standard query
callbacks distinguished federate-owned, unowned, and RTI-owned attributes.
The adapter supplied the multi-attribute FOM and standard MIM. Java parity is
`java-tck.ownership-query-save-restore-results`; C++ source/result and Java
catalog/source validation passed. This remains experimental public-API
evidence, not conformance evidence; no provider rebuild or Java provider-
runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/ownership-query-save-restore-results-verified-20261016.json`.

The `federation-teardown-isolation` scenario and contract passed four focused
CTest cases and direct runs across both callback models against the installed
package. Two similarly named executions had independent active named-rate
histories; after resigning and destroying only one, an in-interval update in
the surviving execution remained suppressed. The rich FOM, rate designator,
provider, endpoint, and callback model are adapter inputs. Portable code uses
only the official HLA API and standard library. Java parity is
`java-tck.federation-teardown-isolation`; C++ source/result and Java
catalog/source validation passed. This is experimental public-API evidence,
not conformance evidence; no provider rebuild or Java provider-runtime
execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/federation-teardown-isolation-verified-20261016.json`.

The `handle-wire-formats` scenario and contract passed all four focused CTest
cases and direct runs under both callback models against the installed
package. Dimension, region, and timestamped-message-retraction handles
round-tripped through the standard decoders with consistent encoded lengths;
malformed empty encodings were rejected through the specified public error
path. The DDM FOM and dimension names, provider, endpoint, and callback model
are adapter inputs. Portable source uses only the official HLA API and C++
standard library. Java parity is `java-tck.handle-wire-formats`; C++
source/result and Java catalog/source validation passed. Experimental
public-API evidence only, not conformance; no provider rebuild or Java
provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/handle-wire-formats-verified-20261016.json`.

The `attribute-relevance-rate-reissue` scenario and contract passed all four
focused CTest cases and direct runs under both callback models. With the
adapter-supplied fast and slow rate designators, the standard advisory reports
tracked maximum-rate changes, ignored a newly added slower peer, refreshed
when the fast peer changed or left, and turned updates off after final
unsubscribe. The rate FOM and designators remain adapter inputs; portable
source uses only official HLA API and standard library. Java parity is
`java-tck.attribute-relevance-rate-reissue`; C++ result and Java
catalog/source validation passed. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/attribute-relevance-rate-reissue-verified-20261016.json`.

The `privilege-to-delete-publication-eligibility` and
`privilege-to-delete-transfer` scenario/contract pairs passed fresh installed-
package verification, four focused CTest cases and direct runs across both
callback models per pair. The first confirmed an unpublished delete-privilege
acquisition reports `AttributeNotPublished` without changing ownership; the
second transferred the privilege through regular acquisition and Divestiture
If Wanted, then checked that only the new owner could delete. The adapter
supplies the provider, FOM, endpoint, and callback model; portable source uses
official HLA APIs and the standard library. Java parity is linked for both;
C++ result/source and Java catalog/source validation passed. Experimental
public-API evidence only; no provider rebuild or Java provider-runtime
execution. Results:
`out/mgw/tck-dse-ro-regional-20261016/privilege-to-delete-publication-eligibility-verified-20261016.json` and
`out/mgw/tck-dse-ro-regional-20261016/privilege-to-delete-transfer-verified-20261016.json`.

The If Available ownership restore/unavailable-callback pair passed the
installed-package gate: four focused CTest cases and direct runs under both
callback models. A pending If Available request crossed the standard
save/restore boundary and delivered the unavailable callback without
transferring ownership. Adapter-supplied FOM, provider, endpoint, and callback
model remain outside portable source. Java parity is
`java-tck.if-available-ownership-restore-unavailable-callback`; C++
source/result and Java catalog/source validation passed. Experimental
public-API evidence only; no provider rebuild or Java provider-runtime
execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/if-available-ownership-restore-unavailable-callback-verified-20261016.json`.

The `region-lifecycle` scenario and contract passed all four focused CTest
cases and direct runs under both callback models. Adapter-configured
two-dimensional regions exercised dimension metadata/ranges, commit/query,
region-qualified timestamped services, and invalid/in-use/deleted region
boundaries. The DDM FOM and dimension names remain adapter inputs; portable
source uses only official HLA APIs and standard library. Java parity is
`java-tck.region-lifecycle`; C++ source/result and Java catalog/source
validation passed. Experimental public-API evidence only; no provider rebuild
or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/region-lifecycle-verified-20261016.json`.

The `default-region-object-routing` pair passed all four focused CTest cases
and direct runs under both callback models against the installed package.
It covered ordinary and explicit regional subscriptions, default-source
discovery/reflection, association replacement and restoration, and the
supplied-empty default-region metadata shape. Adapter FOM/dimensions, provider,
endpoint, and callback configuration remain external to portable source,
which uses official HLA APIs and standard library. Java parity is
`java-tck.default-region-object-routing`; C++ result/source and Java
catalog/source validation passed. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/default-region-object-routing-verified-20261016.json`.

The `default-region-registration-names` pair passed all four focused CTest
cases and direct runs under both callback models against the installed
package. It verifies default-region registration and the standard name/handle
lookup path using adapter-supplied DDM FOM and dimensions. Portable source
remains official-API/standard-library only; provider, endpoint, FOM, and
callback configuration are adapter inputs. Java parity is
`java-tck.default-region-registration-names`. Experimental public-API evidence
only; no provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/default-region-registration-names-verified-20261016.json`.

The `passive-regional-subscription` pair passed all four focused CTest cases
and direct runs under both callback models against the installed package. It
checks passive regional subscription behavior and its standard callback
effects with adapter-configured DDM inputs. Java parity is
`java-tck.passive-regional-subscription`. Experimental public-API evidence
only; no provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/passive-regional-subscription-verified-20261016.json`.

The `passive-regional-interaction-transition` pair passed all four focused
CTest cases and direct runs under both callback models against the installed
package. It exercises the passive regional interaction subscription
transition using adapter-supplied DDM fixtures. Java parity is
`java-tck.passive-regional-interaction-transition`. Experimental public-API
evidence only; no provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/passive-regional-interaction-transition-verified-20261016.json`.

The `regional-unpublish-region-release` pair passed all four focused CTest
cases and direct runs under both callback models against the installed
package. It checks region release after regional publication is withdrawn,
with DDM FOM and dimensions supplied by the adapter. Java parity is
`java-tck.regional-unpublish-region-release`. Experimental public-API evidence
only; no provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-unpublish-region-release-verified-20261016.json`.

The `regional-object-update` pair passed all four focused CTest cases and
direct runs under both callback models against the installed package. It
covers named regional registration/discovery, regional value requests and
updates, reassociation, and filtering with adapter-supplied DDM FOM and
dimensions. Portable source uses only official HLA APIs and the standard
library; Java parity is `java-tck.regional-object-update`. C++ evidence and
Java catalog/source validation passed. Experimental public-API evidence only;
no provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-object-update-verified-20261016.json`.

The `regional-attribute-update-callback-ddm-recheck` pair passed all four
focused CTest cases and direct runs under both callback models against the
installed package. In evoked mode it confirms that a queued reflection is
suppressed when the receiving region becomes disjoint before callback
servicing, then delivered with the correct source-region designator after
overlap is restored. Adapter-supplied DDM FOM/dimensions remain external to
portable source; Java parity is
`java-tck.regional-attribute-update-callback-ddm-recheck`. C++ evidence and
Java catalog/source validation passed. Experimental public-API evidence only;
no provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-attribute-update-callback-ddm-recheck-verified-20261016.json`.

The `regional-attribute-value-request-filtering` pair passed all four focused
CTest cases and direct runs under both callback models against the installed
package. It checks invalid foreign, incompatible, and uncommitted request
regions, empty requests, filtering between explicit and default-region
objects, and callback-time re-evaluation in evoked mode. Adapter-supplied DDM
FOM/dimensions remain outside portable source; Java parity is
`java-tck.regional-attribute-value-request-filtering`. C++ evidence and Java
catalog/source validation passed. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-attribute-value-request-filtering-verified-20261016.json`.

The `regional-interaction-routing` pair passed all four focused CTest cases
and direct runs under both callback models against the installed package. It
checks ordinary regional publication, overlap delivery with parameter/tag/
producer/transport/source-region metadata, disjoint filtering, unsubscribe
suppression, and resubscription delivery. Adapter-supplied DDM FOM/dimensions
remain outside portable source; Java parity is
`java-tck.regional-interaction-routing`. C++ evidence and Java catalog/source
validation passed. Experimental public-API evidence only; no provider rebuild
or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-interaction-routing-verified-20261016.json`.

The `regional-interaction-source-region-snapshot` pair passed all four
focused CTest cases and direct runs under both callback models against the
installed package. It verifies send-time source-region metadata survives a
queued evoked callback after the source region mutates, suppresses a later
disjoint send, and resumes delivery after overlap is restored. DDM fixtures
are adapter inputs; Java parity is
`java-tck.regional-interaction-source-region-snapshot`. C++ evidence and Java
catalog/source validation passed. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-interaction-source-region-snapshot-verified-20261016.json`.

The `regional-interaction-empty-subscription-sets` pair passed all four
focused CTest cases and direct runs under both callback models against the
installed package. It verifies empty regional subscribe/unsubscribe sets act
as no-ops while normal regional delivery and source-region metadata remain
intact. DDM fixtures are adapter inputs; Java parity is
`java-tck.regional-interaction-empty-subscription-sets`. C++ evidence and Java
catalog/source validation passed. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-interaction-empty-subscription-sets-verified-20261016.json`.

The `regional-interaction-subscription-filtering` pair passed all four
focused CTest cases and direct runs under both callback models against the
installed package. It covers ordinary and regional subscriptions, empty,
overlapping, and disjoint scopes, invalid region declarations, delivery
filtering, and subscription changes. DDM fixtures are adapter inputs; Java
parity is `java-tck.regional-interaction-subscription-filtering`. C++ evidence
and Java catalog/source validation passed; portable source has no private
implementation references. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-interaction-subscription-filtering-verified-20261016.json`.

The `regional-interaction-region-validation` pair passed all four focused
CTest cases and direct runs under both callback models against the installed
package. It checks rejection of regional interaction declarations containing
dimensions unavailable to the interaction class and verifies atomicity and
subsequent delivery behavior. DDM fixtures are adapter inputs; Java parity is
`java-tck.regional-interaction-region-validation`. C++ result validation and
Java catalog/source validation passed; portable source has no private
implementation references. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-interaction-region-validation-verified-20261016.json`.

The `regional-attribute-value-update-response-recheck` pair passed all four
focused CTest cases and direct runs under both callback models against the
installed package. It checks regional value-request response reflection after
the request/receiver region changes, including callback-time eligibility and
restored overlap. Adapter-supplied DDM FOM/dimensions remain outside portable
source; Java parity is
`java-tck.regional-attribute-value-update-response-recheck`. C++ evidence and
Java catalog/source validation passed; no private implementation references
were found. Experimental public-API evidence only; no provider rebuild or
Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-attribute-value-update-response-recheck-verified-20261016.json`.

The `regional-auto-provide-response` and `regional-auto-provide-overlap`
pairs passed all eight focused CTest cases and direct runs under both callback
models against the installed package. Adapter-supplied Auto Provide FOM,
object class/attribute names, and dimension remain outside portable source.
The response case checks a scoped standard Auto Provide solicitation and
regional response/reflection; the overlap case suppresses a stale solicitation
when discovery moves the subscription out of scope. Java parity IDs are
`java-tck.regional-auto-provide-response` and
`java-tck.regional-auto-provide-overlap`. C++ evidence and Java catalog/source
validation passed; no private implementation references were found.
Experimental public-API evidence only; no provider rebuild or Java
provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-auto-provide-response-overlap-verified-20261016.json`.

The `regional-auto-provide-multi-source` pair passed all four focused CTest
cases and direct runs under both callback models against the installed
package. It verifies separately scoped source attributes solicit and reflect
to their corresponding regional subscribers. Auto Provide FOM, class,
attributes, and dimensions are adapter inputs; Java parity is
`java-tck.regional-auto-provide-multi-source`. C++ evidence and Java
catalog/source validation passed, and the portable scenario has no private
implementation references. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-auto-provide-multi-source-verified-20261016.json`.

The `regional-auto-provide-callback-control` pair passed all four focused
CTest cases and direct runs under both callback models against the installed
package. It verifies regional discovery and Auto Provide solicitation remain
gated while callbacks are disabled and resume when callback servicing is
enabled. Auto Provide FOM, class, attribute, and dimensions are adapter
inputs; Java parity is
`java-tck.regional-auto-provide-callback-control`. C++ evidence and Java
catalog/source validation passed, and the portable scenario has no private
implementation references. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-auto-provide-callback-control-verified-20261016.json`.

The `regional-auto-provide-multi-provider` pair passed all four focused CTest
cases and direct runs under both callback models against the installed
package. It exercises standard attribute ownership transfer followed by
regional Auto Provide fan-out and scoped responses from multiple providers.
Auto Provide FOM, class, attributes, and dimensions are adapter inputs; Java
parity is `java-tck.regional-auto-provide-multi-provider`. C++ evidence and
Java catalog/source validation passed, and portable source has no private
implementation references. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-auto-provide-multi-provider-verified-20261016.json`.

The `default-region-interaction-routing` and `regional-boundaries` pairs
passed all eight focused CTest cases and direct runs under both callback
models against the installed package. Default-region interaction checks
explicit and implicit default sources, delivery/filtering, and region metadata.
Regional boundaries cover zero-dimensional regions, incomplete ranges,
incompatible/foreign contexts, and in-use region deletion dependencies. DDM
FOM/dimensions are adapter inputs; Java parity IDs are
`java-tck.default-region-interaction-routing` and `java-tck.regional-boundaries`.
C++ evidence and Java catalog/source validation passed, and both portable
scenario bodies have no private implementation references. Experimental
public-API evidence only; no provider rebuild or Java provider-runtime
execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/default-region-interaction-and-regional-boundaries-verified-20261016.json`.

The `timestamped-regional-attribute-association-replacement` pair has a
current installed-package evidence artifact and passes the focused C++
result validator for both callback models. It preserves queued timestamped
updates against their original source association while later updates use the
replacement association. Java parity is
`java-tck.timestamped-regional-attribute-association-replacement`; adapter
FOM, dimensions, and logical-time configuration remain external. Result:
`out/mgw/tck-dse-ro-regional-20261016/timestamped-regional-attribute-association-replacement-verified-20261016.json`.

The `custom-transportation-regional-attribute-delivery` pair passed all four
focused CTest cases and direct runs under both callback models against the
installed package. It reuses the regional object-update contract with adapter
rich-FOM object/attribute/dimension names and verifies the custom declared
transportation delivery. Java parity is
`java-tck.custom-transportation-regional-attribute-delivery`. C++ result and
Java catalog/source validators passed; portable source has no private
implementation references. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-regional-attribute-delivery-verified-20261016.json`.

The `custom-transportation-regional-interaction-delivery` and
`custom-transportation-timestamped-regional-interaction-delivery` pairs each
passed all four focused CTest cases and direct runs under both callback
models against the installed package. They verify adapter-declared custom
transportation for ordinary and timestamped regional interaction delivery.
The adapter supplies rich FOM, transportation name, interaction/parameter
names, dimensions, and logical-time configuration. Java parity IDs are
`java-tck.custom-transportation-regional-interaction-delivery` and
`java-tck.custom-transportation-timestamped-regional-interaction-delivery`.
C++ evidence and Java catalog/source validation passed; both portable source
bodies have no private implementation references. Experimental public-API
evidence only; no provider rebuild or Java provider-runtime execution.
Results:
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-regional-interaction-delivery-verified-20261016.json` and
`out/mgw/tck-dse-ro-regional-20261016/custom-transportation-timestamped-regional-interaction-delivery-verified-20261016.json`.

The `multi-region-interaction-routing` pair passed all four focused CTest
cases and direct runs under both callback models against the installed
package. It verifies each overlapping realization of a multi-region
interaction is delivered exactly once. Adapter DDM FOM/dimensions remain
external; Java parity is `java-tck.multi-region-interaction-routing`. C++
result and Java catalog/source validators passed; portable source has no
private implementation references. Experimental public-API evidence only;
no provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/multi-region-interaction-routing-verified-20261016.json`.

The `timed-default-region-interaction-save-restore` pair passed all four
focused CTest cases and direct runs under both callback models against the
installed package. It restores a queued timestamped default-region
interaction together with its retraction state, then verifies subsequent
delivery through the standard time-advance services. Adapter DDM FOM,
dimensions, and logical-time implementation remain external; Java parity is
`java-tck.timed-default-region-interaction-save-restore`. C++ result and Java
catalog/source validation passed. Experimental public-API evidence only; no
provider rebuild or Java provider-runtime execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/timed-default-region-interaction-save-restore-verified-20261016.json`.

The `regional-multi-attribute-update` pair passed all four focused CTest
cases and direct runs under both callback models against the installed
package. It verifies independent source-region associations for two
attributes, X-only/Y-only filtering, restored delivery, and conveyed source
region metadata. The adapter supplies its FOM, object class, attribute names,
and dimensions; Java parity is `java-tck.regional-multi-attribute-update`.
C++ evidence and Java catalog/source validation passed, and the portable C++
source boundary has no private implementation references. Experimental
public-API evidence only; no provider rebuild or Java provider-runtime
execution. Result:
`out/mgw/tck-dse-ro-regional-20261016/regional-multi-attribute-update-verified-20261016.json`.

The `cpp-tck.receive-order-attribute-update-receiver-resignation-fence-contract`
scenario is limited to the standard API path: it waits for the pre-resignation
tagged reflection to complete, resigns and rejoins the receiver, then checks
discovery and one subsequent tagged update. The recorder is cleared after
post-rejoin discovery, so this case does not assert stale-tag suppression,
initial-value reflection, or pending callback cancellation across memberships.
Its direct mappings cover only discovery, resignation, update, and reflection;
keep any stale-tag lifecycle supplement separate and explicitly unmapped until
there is a justified internal contract. Java parity is
`java-tck.receive-order-attribute-update-receiver-resignation-fence`; its source
uses the same standard path, but no Java provider-runtime execution is claimed.
The historical result
`out/mgw/tck-dse-ro-regional-20261016/receiver-resignation-fence-verified-20261016.json`
does not substantiate stale-tag suppression because that outcome is not asserted
by the current source.

The `fqr-timed-federation-save-callback` scenario and contract twin passed
their installed-package direct runs under both callback models (4 direct runs
total). In the current focused CTest registration, the contract twin is
registered under both callback models and passed (2/2); the primary scenario
is represented in the direct-run evidence, not this CTest registration. The
save request is submitted at logical time
6 while the regulator is at 4, before FQR produces actual time 5 and optimistic
time 7; advancing to 7 then yields the time-6 save-initiation callback before
the later grant. Submitting the same request after the FQR grant was rejected
at the lookahead boundary, so the test now preserves the intended boundary by
ordering the standard request correctly. Java parity is
`java-tck.fqr-timed-federation-save-callback`. Focused C++ promoted-evidence
validation and Java catalog/source validation passed; no provider rebuild or
Java provider-runtime execution is claimed. Artifacts:
`out/mgw/tck-dse-ro-regional-20261016/fqr-timed-save-callback-pair-verified-20261016.json`
and
`out/mgw/tck-dse-ro-regional-20261016/fqr-timed-save-callback-contract-verified-20261016.json`.
