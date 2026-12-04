# RTI query card

Run from the repository root; use the pinned baseline, not a Lab sync. Pick one row.

## Fast path

Use `resume` once, then query only the returned `ready`, `case <handle>`, or `matrix <handle>` pointer. If it repeats work already in the plan/source, repair the stale handoff in `ROADMAP-INDEX.json`.

| Question | Command |
| --- | --- |
| What do I implement next? | `python tools/query_rti_work.py resume` |
| Which independent 2025 files are claimed for parallel work? | `python tools/query_parallel_rti_lanes.py` |
| Is work runnable or awaiting shaping/review? | `python tools/query_rti_work.py queue --summary --compact` |
| What are the acceptance criteria? | `python tools/query_rti_work.py ready --summary --compact` |
| Where is one test, and what does it prove? | `python tools/query_rti_work.py case <plan-id> --summary --compact` |
| Which tests cover a requirement or subsection? | `python tools/query_rti_work.py requirement <id> --summary --compact --limit 5`; `python tools/query_rti_work.py section hla-1516.1-2025:clause-11.4.1 --summary --compact --limit 5` |
| Which cases exercise an API/service, tag, or topic? | `python tools/query_rti_work.py search <API-name-or-tag> --summary --compact --limit 5`; `python tools/query_rti_work.py plan <topic> --summary --compact` |
| Which plan rows are in a C++ file? | `python tools/query_rti_work.py source <path-substring> --summary --compact --limit 5` |
| Which C++ tests lack plan rows or mappings? | `python tools/query_rti_work.py unplanned --summary --compact --limit 5`; `python tools/query_rti_work.py unmapped --summary --compact --limit 5` |
| What is the direct requirement or subsection crosswalk? | `python tools/query_rti_work.py matrix <case-or-lane> --group-by requirement --summary --compact --limit 5`; use `--group-by section` for clauses |
| What are 2025 C++ and Java requirement-mapping totals? | `python tools/export_2025_requirement_coverage.py` |
| What is the quick 2025 C++ TCK requirement/disposition and Catch2 traceability projection? | `python tools/query_rti_work.py coverage-projection`; add `--json` for machine-readable output |
| Which C++ TCK cases lack saved evidence for a subsection? | `python tools/query_cpp_tck_evidence.py --results <results-dir> --section hla-1516.1-2025:clause-8.6` |
| What is the smallest remaining C++ TCK evidence slice? | `python tools/query_cpp_tck_evidence.py --results <current-results-dir> --next-sections --limit 10` |
| What is the next uncovered TCK requirement in standard order? | `python tools/query_rti_work.py tck-gaps --source-order --summary --compact --limit 1`; add `--document hla-1516.1-2025` to scope it |
| Did one lane's mappings drift? | `python tools/query_rti_work.py check --lane <tag> --summary --compact` |
| Is the saved roadmap/traceability snapshot current? | `python tools/query_rti_work.py dashboard --summary --compact` |

Replace placeholders and quote multi-word titles. Case cards show source, direct 2025 clauses, APIs, and focused CTest selectors. `ready --include-source-only` includes unmapped source tests; internal tests need an explicit no-normative-mapping disposition. Never invent requirements or validation.

The 2025 export reads the pinned corpus, Catch2 plan, and C++/Java TCK catalogs/contracts without syncing the Lab; CSVs go under `out/reports/`. The C++ projection keeps requirement-record counts separate from Catch2 case counts and deferred handoff notes. Mapping/catalog status is traceability metadata, not execution or conformance evidence.

The C++ TCK evidence query compares saved results with declared callback models. Evidence is local execution only, not independent-provider interoperability or conformance; pass each relevant saved-results directory with another `--results`. Explicit adapter blockers are listed separately, not as runnable gaps.

Use source-ordered gaps to move by standard page/line; dispositions are not direct tests. Finish the IEEE 1516.1-2025 sequence before `--document hla-1516.2-2025`. For verified Lab attribution defects, preserve the requirement ID, record both clauses in `known-issues.json`, and cite that issue in the mapping override.

## Work loop

1. Read `resume` once; use its concrete case. Search only if the pointer is stale.
2. Open the selected case/matrix detail, then its source; implement one bounded C++ behavior.
3. Build the named target, run focused tests, update mappings/evidence, and leave one concrete handoff.

`check` audits the live plan; `check --historical` audits history. `gaps --family` is family-local. Use exact case/matrix handles; reserve `--verbose` for detail. Do not rewrite pinned Lab mappings silently.

Sources: [roadmap index](ROADMAP-INDEX.json) for tasks; [Catch2 plan](../../compliance/requirements-lab/catch2-test-plan.json) for mappings. [Query guide](QUERY-GUIDE.md) and [history](QUERY-CARD-HISTORY.md) are optional; search for a heading instead of loading them whole.
