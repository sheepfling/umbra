"""Focused checks for lane work-selection semantics."""

from __future__ import annotations

from tools import query_rti_work


def test_explicit_no_surface_row_is_review_material_not_implementation_work() -> None:
    test = {
        "id": "umbra-cpp-mom-service-report-factory-class-table5-unit",
        "test_case": "MOM service-report FactoryClass uses Table 5 enumeration spellings",
        "tags": ["mom"],
        "source_locations": [
            {"path": "cpp/tests/mom_service_report_encoding_catch2.cpp", "line": 2452}
        ],
        "requirements": [],
        "requirements_lab_api_surface_status": "internal-unit-test-no-normative-mapping",
        "status": "internal-unit-test-no-normative-mapping",
        "assertions": 1,
    }
    index = {"items": [], "mapping": {"lane_owners": {}, "lane_handles": {}}}

    inventory = query_rti_work.lane_inventory(index, [test], limit=10)

    assert inventory["count"] == 1
    lane = inventory["lanes"][0]
    assert lane["tag"] == "mom"
    assert lane["state"] == "explicit-disposition"
    assert lane["explicit_disposition_count"] == 1
    assert lane["candidate_count"] == 0
    assert lane["next_test"] is None
    assert lane["review_test"] == test["test_case"]
    assert lane["review_source"] == "cpp/tests/mom_service_report_encoding_catch2.cpp:2452"

    family_counts = query_rti_work.live_item_mapping_counts(
        {"id": "mom-family", "query_tags": ["mom"]}, [test]
    )
    assert family_counts["explicit_disposition_count"] == 1
    assert family_counts["executable_candidate_count"] == 0
