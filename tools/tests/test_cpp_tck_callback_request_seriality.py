"""Tests the protocol-observation guard used by the C++ TCK adapter."""

from __future__ import annotations

import importlib.util
from pathlib import Path
import unittest


_ADAPTER_PATH = (
    Path(__file__).resolve().parents[2]
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_transport_session_cardinality.py"
)
_SPEC = importlib.util.spec_from_file_location(
    "transport_session_cardinality_adapter", _ADAPTER_PATH
)
if _SPEC is None or _SPEC.loader is None:
    raise RuntimeError(f"Could not load TCK adapter at {_ADAPTER_PATH}")
_ADAPTER = importlib.util.module_from_spec(_SPEC)
_SPEC.loader.exec_module(_ADAPTER)


class CallbackRequestSerialityTests(unittest.TestCase):
    def test_accepts_pipelined_requests_with_serial_responses(self) -> None:
        observations = [
            "frame 0 rti-to-federate 10 0 22 session-a 0",
            "frame 0 rti-to-federate 12 0 22 session-a 0",
            "frame 0 federate-to-rti 11 10 23 session-a 10",
            "frame 0 federate-to-rti 13 11 23 session-a 12",
        ]

        _ADAPTER.require_serial_callback_request_processing(observations)

    def test_rejects_out_of_order_callback_responses(self) -> None:
        observations = [
            "frame 0 rti-to-federate 10 0 22 session-a 0",
            "frame 0 rti-to-federate 12 0 22 session-a 0",
            "frame 0 federate-to-rti 13 10 23 session-a 12",
        ]

        with self.assertRaisesRegex(RuntimeError, "out of order"):
            _ADAPTER.require_serial_callback_request_processing(observations)

    def test_rejects_response_for_a_different_request(self) -> None:
        observations = [
            "frame 0 rti-to-federate 10 0 22 session-a 0",
            "frame 0 federate-to-rti 11 10 23 session-a 12",
        ]

        with self.assertRaisesRegex(RuntimeError, "out of order"):
            _ADAPTER.require_serial_callback_request_processing(observations)


if __name__ == "__main__":
    unittest.main()
