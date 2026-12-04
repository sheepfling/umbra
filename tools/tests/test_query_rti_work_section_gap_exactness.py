from __future__ import annotations

from tools.query_rti_work import requirement_gap_inventory


def test_gap_section_queries_match_exact_clause_boundaries() -> None:
    document = "hla-1516.1-2025"
    requirements = [
        {"id": "clause-5.1", "document_id": document, "clause_id": "clause-5.1"},
        {
            "id": "clause-5.1.1",
            "document_id": document,
            "clause_id": "clause-5.1.1",
        },
        {"id": "clause-5.10", "document_id": document, "clause_id": "clause-5.10"},
        {
            "id": "clause-12.13.4.5.1",
            "document_id": document,
            "clause_id": "clause-12.13.4.5.1",
        },
    ]
    standard_requirements = {row["id"]: row for row in requirements}

    for selection in (
        {"query": f"{document}:clause-5.1"},
        {"document": document, "clause": "5.1"},
    ):
        result = requirement_gap_inventory(
            standard_requirements,
            [],
            limit=0,
            **selection,
        )

        assert result["total_requirement_count"] == 1
        assert [row["id"] for row in result["requirements"]] == ["clause-5.1"]
