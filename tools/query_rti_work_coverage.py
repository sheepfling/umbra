"""Small, explicit projections for standards traceability queries."""

from __future__ import annotations

from collections.abc import Mapping
from typing import Any


CPP_TCK_2025_DOCUMENTS = (
    "hla-1516.1-2025",
    "hla-1516.2-2025",
)


def cpp_tck_2025_coverage_projection_data(
    document_results: Mapping[str, Mapping[str, Any]],
    plan_counts: Mapping[str, Any],
    deferred_work_note: str | None,
) -> dict[str, Any]:
    """Combine direct TCK mappings without conflating cases or dispositions.

    The document rows count requirement records. Catch2 counts and the
    narrative handoff are kept in separate fields because neither is a
    requirement-coverage numerator.
    """

    documents: dict[str, dict[str, int | float]] = {}
    for document_id in CPP_TCK_2025_DOCUMENTS:
        result = document_results.get(document_id, {})
        total = _count(result, "total_requirement_count")
        mapped = _count(result, "mapped_requirement_count")
        documents[document_id] = {
            "requirement_records": total,
            "directly_mapped_requirement_records": mapped,
            "direct_mapping_percent": _percent(mapped, total),
            "without_direct_mapping": _count(result, "uncovered_requirement_count"),
            "with_catalog_disposition": _count(
                result, "dispositioned_requirement_count"
            ),
            "actionable_without_mapping_or_disposition": _count(
                result, "actionable_uncovered_requirement_count"
            ),
            "invalid_dispositions": _count(result, "invalid_disposition_count"),
        }

    combined_total = sum(
        row["requirement_records"] for row in documents.values()
    )
    combined_mapped = sum(
        row["directly_mapped_requirement_records"]
        for row in documents.values()
    )
    combined = {
        "requirement_records": combined_total,
        "directly_mapped_requirement_records": combined_mapped,
        "direct_mapping_percent": _percent(combined_mapped, combined_total),
        "without_direct_mapping": sum(
            row["without_direct_mapping"] for row in documents.values()
        ),
        "with_catalog_disposition": sum(
            row["with_catalog_disposition"] for row in documents.values()
        ),
        "actionable_without_mapping_or_disposition": sum(
            row["actionable_without_mapping_or_disposition"]
            for row in documents.values()
        ),
        "invalid_dispositions": sum(
            row["invalid_dispositions"] for row in documents.values()
        ),
    }

    return {
        "schema_version": 1,
        "scope": "portable-cpp-tck-2025",
        "evidence_kind": "catalog-mapping-only-not-test-execution",
        "documents": documents,
        "combined": combined,
        "catch2_plan": {
            "cases": _count(plan_counts, "catch2_plan_cases"),
            "requirement_mapped_cases": _count(plan_counts, "mapped_cases"),
            "cases_without_requirement_mapping": _count(
                plan_counts, "unmapped_cases"
            ),
            "explicitly_dispositioned_cases": _count(
                plan_counts, "explicit_unmapped_dispositions"
            ),
            "unclassified_cases": _count(
                plan_counts, "unclassified_unmapped_cases"
            ),
        },
        "deferred_work": {
            "source": "portable-cpp-tck-2025 roadmap next_action",
            "count_in_requirement_coverage": False,
            "note": deferred_work_note,
        },
        "interpretation": [
            "A direct mapping is traceability evidence, not a test execution "
            "or pass result.",
            "A catalog disposition is not direct test coverage.",
            "Deferred work is reported separately and is not added to "
            "requirement coverage.",
        ],
    }


def _count(values: Mapping[str, Any], key: str) -> int:
    value = values.get(key, 0)
    return value if isinstance(value, int) and not isinstance(value, bool) else 0


def _percent(numerator: int, denominator: int) -> float:
    return round((numerator / denominator) * 100, 2) if denominator else 0.0
