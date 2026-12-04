"""Focused tests for the 2025 C++ TCK quick-status projection."""

from __future__ import annotations

from tools.query_rti_work_coverage import cpp_tck_2025_coverage_projection_data


def test_projection_separates_requirement_case_and_deferred_counts() -> None:
    report = cpp_tck_2025_coverage_projection_data(
        {
            "hla-1516.1-2025": {
                "total_requirement_count": 10,
                "mapped_requirement_count": 7,
                "uncovered_requirement_count": 3,
                "dispositioned_requirement_count": 2,
                "actionable_uncovered_requirement_count": 1,
                "invalid_disposition_count": 0,
            },
            "hla-1516.2-2025": {
                "total_requirement_count": 5,
                "mapped_requirement_count": 4,
                "uncovered_requirement_count": 1,
                "dispositioned_requirement_count": 1,
                "actionable_uncovered_requirement_count": 0,
                "invalid_disposition_count": 0,
            },
        },
        {
            "catch2_plan_cases": 8,
            "mapped_cases": 5,
            "unmapped_cases": 3,
            "explicit_unmapped_dispositions": 2,
            "unclassified_unmapped_cases": 1,
        },
        "Two bounded work slices remain deferred.",
    )

    assert report["combined"] == {
        "requirement_records": 15,
        "directly_mapped_requirement_records": 11,
        "direct_mapping_percent": 73.33,
        "without_direct_mapping": 4,
        "with_catalog_disposition": 3,
        "actionable_without_mapping_or_disposition": 1,
        "invalid_dispositions": 0,
    }
    assert report["catch2_plan"] == {
        "cases": 8,
        "requirement_mapped_cases": 5,
        "cases_without_requirement_mapping": 3,
        "explicitly_dispositioned_cases": 2,
        "unclassified_cases": 1,
    }
    assert report["deferred_work"] == {
        "source": "portable-cpp-tck-2025 roadmap next_action",
        "count_in_requirement_coverage": False,
        "note": "Two bounded work slices remain deferred.",
    }
