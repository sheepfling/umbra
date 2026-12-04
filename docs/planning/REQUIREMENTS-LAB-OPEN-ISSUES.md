# Requirements Lab issue queue and acceptance history

As of 2026-11-23, the authoritative register has **207 records**: **57 open**, **0 deferred**, **87 resolved-in-lab**, **61 resolved-in-umbra**, and **2 resolved**. The current unresolved backflow queue below includes every open record; no deferred records exist. The 2026-10-24 tables remain historical. `known-issues.json` remains authoritative.

## The split-statement issue from the original queue

**RL-381** is the page-216 §9.1.1 range-definition complaint: four candidate records split one continuous definition. They break across the interval definition, its conjunction, the minimum-span clause, and the final upper-bound condition. Taken separately, none is a complete test oracle. The nearby **RL-380** is a separate page-level Clause 8/Clause 9 crosswalk defect affecting overlapping candidates.

Other prominent multi-record splits include **RL-250** (Receive Interaction, p.224), **RL-309/RL-311** (ownership rules, p.148), **RL-315** (Federation Saved, p.69), **RL-318** (regional discovery, p.233), **RL-332** (Delete Object Instance ordering, p.180), **RL-335/RL-337** (time grant and Flush Queue rules, pp.197/200), **RL-374** (order types, p.213), **RL-376/RL-377** (ownership, pp.148/161), and **RL-378** (OLT guarantee, p.178).

## How to use the queue

- Rows in the **Original 2026-10-24 complaints** tables were marked `open` on that date; this includes four Umbra-local plan/traceability follow-ups, shown separately from Lab-content issues. The current unresolved queue above is generated from the latest ledger statuses.
- Use the exact issue query for the full affected candidate IDs, symptom, impact, workaround, reproduction command, and any verification: `python tools/query_rti_work.py lab-issues RL-381 --summary --compact` (replace the ID).
- The reviewed Lab revision in the lock is the current source of truth. Resynchronize only after a reviewed Lab revision change.
- “Candidate records: 0” means the issue is a missing-candidate/service-flow report, not a record with a candidate ID.

## Current unresolved backflow complaints (2026-11-23)

The table is the complete open-status set from the machine-readable ledger. Use `python tools/query_rti_work.py lab-issues RL-392 --summary --compact` with any issue ID for its full symptom, impact, workaround, affected requirement IDs, source evidence, reproduction, and verification. A candidate count of 0 denotes a missing-candidate/service-flow complaint. No Requirements Lab resynchronization or upstream submission is implied by this collation.

| ID | Source | Complaint | Candidate records |
|---|---|---|---:|
| `RL-392` | p.194-195 | TAR backward-time precondition and exception remain absent after NMRA counterpart repair | 0 |
| `RL-394` | p.297 | Table 5 FederationAttributes record is split and column-shifted | 6 |
| `RL-395` | p.297 | Table 5 FederationExecutionInformation record is split | 3 |
| `RL-396` | p.298 | Table 5 FederationExecutionMemberInformation record and array rows are split | 5 |
| `RL-397` | p.298 | Table 5 FomDesignatorSet example is truncated in its structured candidate | 1 |
| `RL-398` | p.298 | Table 5 HLAargument candidate truncates the record and omits its example | 3 |
| `RL-399` | p.298 | Table 5 argument examples conflict with 2025 HLAargumentType values | 3 |
| `RL-400` | p.298 | Table 5 HLAreturnedArgument candidate is truncated and split | 2 |
| `RL-401` | p.298 | Table 5 MessageRetractionReturn candidate drops a field and example | 2 |
| `RL-403` | p.299 | Table 5 ParameterHandleValueMap examples conflict with the Binary Data definition | 1 |
| `RL-404` | p.300 | Page-300 Table 5 enum rows are truncated and continuation values become pseudo-requirements | 15 |
| `RL-405` | p.300 | Page-300 ServiceReportInitialRecord type and example are split into pseudo-rows | 3 |
| `RL-406` | p.301 | Page-301/302 ServiceReportRecord type and example are fragmented into pseudo-rows | 7 |
| `RL-407` | p.301 | Page-301 ServiceReportRecord type spelling conflicts with its example | 1 |
| `RL-408` | p.304 | Page-304 SuppliedArgumentList continuation is counted separately from its parent row | 2 |
| `RL-409` | p.304 | Page-304 SynchronizationPointFailureReason enum values become pseudo-requirements | 3 |
| `RL-410` | p.304 | Page-304 time-query return records are split across pseudo-requirements | 4 |
| `RL-415` | p.185 | Page-185 TSO continuation uses a §8.1.6 bookmark after §8.1.7 begins | 5 |
| `RL-416` | p.125 | Page-125 Receive Interaction tag-relay requirement loses its subject | 1 |
| `RL-417` | p.195 | §8.9 post-TARA equal-time send permission is absent from Lab requirements | 1 |
| `RL-418` | p.378 | Page-378 RTI Libraries requirement retains a Clause 11 Management Object Model source path | 1 |
| `RL-419` | p.402 | Pages 402-404 protocol tables lose or misorder cells in generated semantic TeX | 1 |
| `RL-420` | p.381 | Page-381 variant-record requirement names addMapping while the pinned 2025 header declares addVariant | 1 |
| `RL-421` | p.259 | Page-259 Get Dimension Handle candidate again has a conflicting clause and API binding | 1 |
| `RL-422` | p.284 | Page-284 Evoke Multiple Callbacks requirements again misattribute clause and API | 4 |
| `RL-423` | pp.258; 259; 260; 261 | Available-dimension and dimension-name candidates map to preceding reference-chart clauses | 6 |
| `RL-424` | p.261 | Get Dimension Handle Set return requirement is incorrectly grouped with the preceding upper-bound reference charts | 1 |
| `RL-425` | p.262 | Get Range Bounds return requirement is mapped to the preceding region-service reference charts | 1 |
| `RL-426` | p.263 | Set Range Bounds return requirement maps to the preceding Get Range Bounds reference charts | 1 |
| `RL-427` | p.264 | Normalize Service Group requirement maps to the preceding Set Range Bounds reference charts | 1 |
| `RL-428` | p.265 | Normalize Federate Handle requirement maps to the preceding service-group reference charts | 1 |
| `RL-429` | p.265 | Normalize Object Class Handle requirement maps to the preceding Federate Handle reference charts | 1 |
| `RL-430` | p.266 | Normalize Interaction Class Handle requirement maps to the preceding Object Class reference charts | 1 |
| `RL-431` | p.267 | Normalize Object Instance Handle requirement maps to the preceding Interaction Class reference charts | 1 |
| `RL-432` | p.284 | Evoke Callback requirements map to preceding grant-switch reference charts | 6 |
| `RL-433` | p.285 | Evoke Multiple Callbacks indicator requirements map to preceding Evoke Callback reference charts | 4 |
| `RL-434` | pp.276; 277; 278; 279; 280; 281 | Support-switch service requirements map to preceding reference-state-chart subsections | 15 |
| `RL-435` | p.282 | Known-class switch Boolean requirement maps to preceding reference-state charts | 3 |
| `RL-436` | p.283 | Non-regulated grant getter requirements map to preceding reference-state charts | 2 |
| `RL-437` | p.267 | Object-class relevance switch getter requirements map to preceding reference-state charts | 2 |
| `RL-438` | p.113 | Page-113 update-rate criteria lose the Annex C.7 parent heading | 2 |
| `RL-439` | p.40 | Page-40 object-class table candidates merge authoring rules and truncate capability entries | 2 |
| `RL-440` | pp.52; 53 | Interaction parameter-table requirement is truncated across pages 52–53 | 2 |
| `RL-441` | pp.91; 32 | Model Identification Name rule conflicts with official Restaurant FOM module example | 1 |
| `RL-442` | p.261 | Get Dimension Upper Bound return requirement is assigned to the preceding service reference charts | 1 |
| `RL-443` | p.113 | Page-113 switch-conflict rule conflates warning and failed-merge outcome | 1 |
| `RL-444` | p.114 | Annex D.2 note-prefix wording conflicts with official 2025 OMT examples and schema types | 1 |
| `RL-445` | p.405 | Page 405 Tables 37 and 39 misplace cells in generated semantic TeX | 2 |
| `RL-446` | p.80–81 | Pages 80–81 fixed-record requirements export only under Clause 4 | 3 |
| `RL-447` | p.267–274 | Support-switch service requirements on pages 267–274 export under preceding reference-state-chart subsections | 14 |
| `RL-448` | p.277 | Set Service Reporting Switch requirements map to preceding reference-state charts | 2 |
| `RL-449` | pp.77; 77–78 | Variant-record Encoding requirement truncates across pages 77–78 | 1 |
| `RL-452` | pp.77; 76–77 | Page-77 variant-record table-format candidate starts with a page-tail fragment | 1 |
| `RL-453` | pp.225; 187 | Page-225 switch-immutability candidate has a wrong content-block link and orphan statement prefix | 1 |
| `RL-454` | p.396 | Page-396 §12.13.3.3 candidate omits its Federate Protocol applicability condition | 3 |
| `RL-455` | p.411 | Page-411 transport-layer lead-in is extracted as a standalone requirement | 1 |
| `RL-456` | pp.62; 93 | FOM synchronization-capability rule conflicts with the official Restaurant example | 2 |

**Open-only scope:** 57 complaints; 0 deferred.

## Reviewed source conflict

RL-369 is dispositioned for mapping: supplied Table 5 prints `FederateHandleRestoreStatusSet`, while the official MIM uses `FederateRestoreStatusSet` for type 20. Umbra uses the MIM value for its service report and keeps the literal Table 5 candidate r007 unmapped. This bounded source conflict does not block other RTI work.

The additional source-page ownership and TCK section corrections are recorded as resolved RL-388, RL-389, and RL-390.

## Original 2026-10-24 complaints

### Umbra-local plan and traceability follow-ups (4)

| ID | Source | Complaint | Candidate records |
|---|---|---|---:|
| `RL-261` | `catch2-test-plan.json`, lines 35514–35521 | Catch2 plan JSON syntax and row identity corruption recurred after RL-260 repair | 0 |
| `RL-268` | `catch2-test-plan.json`, validator-reported rows: timestamped attribute update, negotiated/confirmed divestiture, timestamped directed interaction, and process restore status | Global Catch2 plan audit reports stale mappings and missing next actions in unrelated rows | 4 |
| `RL-354` | `available_time_advance_inclusive_galt_catch2.cpp`, case `umbra-cpp-time-advance-grant-requested-logical-time` | Time Advance Grant case claimed a Time Constrained Enabled argument rule | 1 |
| `RL-371` | p.51, id=umbra-cpp-connect-requirement-traceability, requirements_lab_api_surface_status | Connect API traceability row cites unresolvable RL-045 | 2 |

### Cross-source name discrepancy (1)

| ID | Source | Complaint | Candidate records |
|---|---|---|---:|
| `RL-369` | p.297, content-15161-page-297 layout_body, Table 5 restore-status collection row; semantic/requirements.json candidate r007 | Table 5 restore-status set name conflicts with the MIM; prior RL-083 citation | 1 |

### Missing requirement or service-flow candidates (3)

| ID | Source | Complaint | Candidate records |
|---|---|---|---:|
| `RL-253` | p.259, 144-146 | Get Dimension Handle NameNotFound is declared by the 2025 C++ API but not extracted as a separate requirement | 1 |
| `RL-321` | p.199, 145-150 | Next Message Request Available backward-time precondition and exception lack candidates | 0 |
| `RL-322` | p.200, 11, 23 | Next Message Request Available Time Advancing precondition and exception lack candidates | 0 |

### Table and structured-record extraction (10)

| ID | Source | Complaint | Candidate records |
|---|---|---|---:|
| `RL-256` | p.296, 32-35 | Table 5 candidates may contain spelling and markup defects in ConfigurationResult fields | 2 |
| `RL-257` | p.296, 56 | Table 5 Credentials candidate omits its full local encoding and example | 1 |
| `RL-312` | p.178, 45-54 | Page 178 TAR timestamp-boundary candidate contains TeX artifacts and mixes adjacent table columns | 1 |
| `RL-358` | p.295, content-15161-page-295 layout_body, Table 5 AdditionalSettingsResultCode row | Table 5 AdditionalSettingsResultCode encoding candidate omits two enumerants | 3 |
| `RL-364` | p.296, content-15161-page-296 layout_body, Table 5 ConfigurationResult row | Table 5 ConfigurationResult candidate omits its record shape | 1 |
| `RL-365` | p.296, content-15161-page-296 layout_body, Table 5 FactoryClass row; structured candidate source lines 98-155 | Table 5 FactoryClass enumeration is fragmented across candidates | 18 |
| `RL-366` | p.296, content-15161-page-296 layout_body, Table 5 FederateAttributes row; structured candidate source lines 167-182 | Table 5 FederateAttributes record is split and column-shifted | 5 |
| `RL-367` | p.296, content-15161-page-296 layout_body, Table 5 FederateHandleSaveStatusPair row; semantic/requirements.json candidates r036-r037 | Table 5 FederateHandleSaveStatusPair record is split and column-shifted | 2 |
| `RL-368` | p.297, content-15161-page-297 layout_body, Table 5 FederateRestoreStatus row; semantic/requirements.json candidates r003-r006 | Table 5 FederateRestoreStatus record is split and column-shifted | 4 |
| `RL-387` | p.180-181, page-180 candidate l156-161; page-181 candidate l115-117; page-181 Table 2 caption and matrix | Page-181 §8.1.4 Table 2 caption is exported as a normative requirement | 2 |

### Clause, subsection, and source-boundary attribution (35)

| ID | Source | Complaint | Candidate records |
|---|---|---|---:|
| `RL-177` | p.132, 107-118 | Page-132 object-management postconditions inherit the following 6.18.1 heading | 2 |
| `RL-248` | p.236, 32-37 | Page-236 regional-registration invalid-region precondition is exported as clause 9.10 | 1 |
| `RL-259` | p.187, 16-22 | Page 187 Delay Subscription Evaluation candidate fragments repeat the §8.1.10 crosswalk error | 2 |
| `RL-265` | p.288, 9 | Page 288 HLAfederate MOM candidate is assigned to 11.3 instead of 11.2 | 1 |
| `RL-267` | p.67, 22 | Page-67 Initiate Federate Save label candidate recurs under Federate Save Begun | 1 |
| `RL-317` | p.122, 73-80 | Page 122 Reflect Attribute Values preamble candidates are labeled 6.11.1 instead of 6.11 | 2 |
| `RL-323` | p.286, 18-36 | Evoke Callback postcondition candidate has Disable Callbacks clause label | 1 |
| `RL-324` | p.139, 2920-2925 | Attribute transportation default-on-reacquisition candidate has supplied-arguments clause label | 1 |
| `RL-325` | p.141, 2963-2968 | Attribute transportation one-request/one-confirmation candidate has change-default clause label | 1 |
| `RL-328` | pp.84, 124, 191–192, 194, 206–207, 286 | Queued-TSO save anchors recur across later-heading clause boundaries | 11 |
| `RL-329` | p.165, 14-19 | Page-165 Attribute Ownership Unavailable introduction inherits later 7.10.6 heading | 1 |
| `RL-330` | p.180, 9-68 | Page-180 mixed-passel message rule inherits later 8.1.4 heading | 5 |
| `RL-331` | p.153, 15-111 | Page-153 acquisition and privilege rules inherit later 7.1.4 heading | 12 |
| `RL-339` | p.203, 13-50 | Page-203 time-management candidates inherit §8.14.3 across service boundaries | 5 |
| `RL-340` | p.229 and 231, page-229 preconditions j; page-231 preconditions j | Pages 229 and 231 DDM invalid-region requirements are assigned to postconditions/reference-state subsections | 2 |
| `RL-341` | p.229 and 230, page-229 candidate l20; page-230 Associate Regions For Updates text | Update-region ownership-loss postcondition is attributed to Register Object Instance | 1 |
| `RL-342` | p.43-44, page-043 heading clause:4.1.2; page-044 lines 57-64 | Page-44 saved-message restore requirement is exported only under Clause 4 | 1 |
| `RL-343` | p.204, content-15161-page-204: §8.14.4(d) and (e) precede the §8.15 service heading; §8.15.3 is Preconditions | Page-204 TSO delivery cutoffs are exported under asynchronous-delivery preconditions | 2 |
| `RL-344` | p.62, content-15161-page-062: failed Register Federation Synchronization Point indication and no-effect rule precede the 4.16 Announce Synchronization Point heading | Page-62 failed synchronization-registration no-effect rule is assigned to the following service | 1 |
| `RL-345` | p.225, content-15161-page-225: region-copy lifetime guarantee follows the §9.1.7 Convey Region Designator Sets Switch material and precedes the §9.1.8 Allow Relaxed DDM heading | Page-225 region-designator copy-lifetime guarantee is assigned to §9.1.8 instead of §9.1.7 | 1 |
| `RL-346` | p.193, page 193 semantic flow: the first two statements are under §8.6.4 Postconditions; the Disable Time Constrained description is under §8.7 before its numbered subsections | Page-193 time-constrained requirements are assigned to Disable Time Constrained exceptions | 3 |
| `RL-347` | p.43-44, page-043 heading clause:4.1.2 Federation execution save and restore; page-044 per-federate-type count and same-type interchangeability statements precede the next §4.1.3 heading | Page-44 federate-type restore requirements continue to export only under Clause 4 | 2 |
| `RL-348` | p.57, page-057 §4.11 Join Federation Execution service description: the federate-type argument distinguishes categories for save and restore, before §4.11.1–§4.11.4 | Page-57 federate-type join requirement is exported only under Clause 4 | 1 |
| `RL-349` | p.202, content-15161-page-202 layout_body: Flush Queue Grant result paragraph after the §8.13 heading and before §8.13.1 through §8.13.3 | Page-202 Flush Queue Grant result is assigned to §8.13.3 preconditions | 2 |
| `RL-350` | p.182, content-15161-page-182 layout_body: FQG optimistic-lookahead restriction under §8.1.5 before the §8.1.6 heading | Page-182 optimistic Flush Queue lookahead rule is exported only under Clause 8 | 1 |
| `RL-351` | p.182, content-15161-page-182 layout_body: time-regulating TSO sender rule and timestamped-order statement within §8.1.5, before the §8.1.6 heading | Page-182 §8.1.5 time-management rules are exported only under Clause 8 | 2 |
| `RL-352` | p.182, content-15161-page-182 layout_body: Enable Time Constrained request/callback statement within §8.1.6, following its heading | Page-182 Enable Time Constrained transition is exported only under Clause 8 | 1 |
| `RL-356` | p.175, logical-time paragraph continuing beyond the truncated candidate | Page-175 logical-time requirement is truncated and clause-only | 1 |
| `RL-357` | p.57-58, page 57 §4.8 heading and page 58 required-representations paragraph | Page-58 time-representation requirement loses §4.8 attribution | 1 |
| `RL-360` | p.220, content-15161-page-220 layout_body, object-attribute update/subscription relationship paragraphs before the visible §9.1.3.3 heading | Page-220 object-attribute continuation is assigned to the interaction subsection | 16 |
| `RL-362` | p.192, TCE service narrative after §8.6 heading and before §8.6.1 supplied-arguments heading | Page-192 TCE service narrative is attributed to §8.6.3 | 5 |
| `RL-370` | p.181, content-15161-page-181 layout_body: TSO ordering statement under §8.1.4 Message order type | Page-181 TSO-order rule is exported only under Clause 8 | 1 |
| `RL-380` | p.216, content-element-content-15161-page-216-paragraph-001 | Page-216 DDM content element is classified as Clause 8 | 6 |
| `RL-384` | p.143, page-143 service paragraph 42-46; next heading at 47 | Page-143 Report Attribute Transportation Type candidate truncates its unowned rule and inherits §6.29.1 | 2 |
| `RL-385` | p.191, page 191 service description before the 8.5.1 heading; candidate lines 76-81 | Page-191 Enable Time Constrained result is assigned to §8.5.5 | 1 |

### Incomplete, fragmented, or corrupted candidate text (36)

| ID | Source | Complaint | Candidate records |
|---|---|---|---:|
| `RL-249` | p.109, 10 | Page-109 interaction-receipt requirement loses federate/subscription notation and is incomplete | 1 |
| `RL-250` | p.224, 89-100 | Page-224 Receive Interaction requirement is split across adjacent records | 2 |
| `RL-251` | p.224, 137-147 | Page-224 DDM reinterpretation requirement omits its service list | 1 |
| `RL-258` | p.187, 16-22 | Page 187 Delay Subscription Evaluation candidate fragments clip intact local source context | 2 |
| `RL-263` | p.290, 12-14 | Page 290 §11.4.1 candidate contains only a trailing new-parameters fragment | 1 |
| `RL-264` | p.290, 75-78 | Adjacent page 290 §11.4.1 candidates split the ignored-interaction statement | 2 |
| `RL-309` | p.148, 94-111 | Page 148 ownership paragraph is split between l94 and l100 requirement candidates | 4 |
| `RL-310` | p.148, 124-132 | Page 148 RTI ownership-control exception requirement omits its MOM interaction list | 1 |
| `RL-311` | p.148, 112-123 | Page 148 ownership-transfer rule is truncated across l112 and l121 | 2 |
| `RL-313` | p.178, 51-52 | Page 178 pre-grant delivery rule is truncated before its limiting clause | 1 |
| `RL-314` | p.294, 14-16 | Page 294 service-report log-format candidate truncates the record subject | 1 |
| `RL-315` | p.69, 64-75 | Page-069 Federation Saved success condition is split across three incomplete candidates | 3 |
| `RL-316` | p.195, 137-161 | Section 8.9 message-set candidate omits the enumerated delivery rules | 1 |
| `RL-318` | p.233, 30-41 | Page 233 regional-subscription discovery obligation is split across three candidate rows | 3 |
| `RL-319` | p.110, 90-91 | Annex C.3 extendable-variant candidate stops mid-conflict rule | 1 |
| `RL-320` | p.115, 104-115 | Page-115 Reserve Multiple Names candidates split illegal-name abort from callback result | 3 |
| `RL-326` | p.67, 37-44 | Timed Initiate Federate Save candidate on page 67 ends mid-sentence | 1 |
| `RL-327` | p.65, 109-113 | Timed Request Federation Save candidate on page 65 stops at page boundary | 1 |
| `RL-332` | p.180, 87-93 | Page-180 Delete Object Instance order rule is split mid-sentence | 2 |
| `RL-333` | p.192, 69-71 | Page-192 Time Constrained Enabled precondition ends mid-sentence | 1 |
| `RL-334` | p.192, 72-77 | Page-192 smallest-feasible-time requirement ends mid-sentence | 1 |
| `RL-335` | p.197, 98-110 | Page-197 Time Advance Grant result statement is split mid-sentence | 2 |
| `RL-337` | p.200, 33-44 | Page-200 Flush Queue Request delivery and grant rule is split across fragments | 5 |
| `RL-359` | p.219, page-219 layout_body, incomplete Set Range Bounds / Commit Region Modifications paragraph before the visible §9.1.3.2 heading | Commit Region candidate truncates its rule and misattributes the subsection | 1 |
| `RL-361` | p.220, content-15161-page-220 layout_body, interaction send-region dimension-subset sentence and following default-region sentence | Interaction dimension-subset rule is split and conflated with default-region behavior | 2 |
| `RL-373` | p.40, 33-53 | Page-40 federation-lifecycle candidate is truncated and combines distinct obligations | 1 |
| `RL-374` | p.213, 76-102 | Page-213 order-type paragraph is split into incomplete mixed candidates | 4 |
| `RL-375` | p.150, 153-160 | Page-150 unconditional-divestiture candidate omits its service invocation | 1 |
| `RL-376` | p.161, 152-172 | Page-161 §7.8 acquisition requirements are split and truncated | 3 |
| `RL-377` | p.148, 16-93 | Page-148 §7 overview and ownership-state candidates are split | 8 |
| `RL-378` | p.178, 93-110 | Page 178 OLT delivery-guarantee sentence is split across candidates | 2 |
| `RL-379` | p.216, 87-89 | Page 216 region-dimension candidate drops its subject and merges the next rule | 1 |
| `RL-381` | p.216, page-216 lines 66-80 | Page-216 §9.1.1 range definition is fragmented across four candidates | 4 |
| `RL-382` | p.44, page-44 source lines 10-17; candidate source range 15-26 | Page-44 save-state identity candidate starts mid-sentence and omits §4.1.3 | 1 |
| `RL-383` | p.40, page-40 source paragraph; candidate source range 54-59 | Page-40 Disconnect candidate omits its condition and §4.1.1 mapping | 1 |
| `RL-386` | p.198-199, page-198 candidate l192-57; page-199 continuation and zero-lookahead statement | Page-198 §8.11.3 equal-time grant rule is clipped before its zero-lookahead continuation | 1 |

## Full evidence and status source

- [Machine-readable issue register](../../compliance/requirements-lab/known-issues.json)
- [Detailed issue ledger](REQUIREMENTS-LAB-ISSUES.md)
- [Requirements Lab observations and historical notes](../testing/REQUIREMENTS-LAB-OBSERVATIONS.md)

The queue is a navigation and triage view, not a new requirements source. Keep issue status and evidence in sync with the machine-readable register when complaints are resolved or new ones are confirmed.
