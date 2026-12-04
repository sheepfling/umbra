#!/usr/bin/env python3
"""Run the portable connection-loss TCK case with a process adapter.

The provider fixture is deliberately an adapter input.  The reusable TCK
executable receives only standard API configuration and never starts a
provider-specific process itself.  This wrapper uses argument lists only and
does not require a command shell.
"""

from __future__ import annotations

import argparse
import json
import shutil
import subprocess
import sys
import tempfile
import time
import xml.etree.ElementTree as ET
from collections.abc import Sequence
from pathlib import Path

from tck_evidence import (
    TckEvidencePayload,
    combine_tck_evidence,
    empty_tck_evidence,
    load_tck_evidence,
)

DEFAULT_FOM = (
    Path(__file__).resolve().parents[4]
    / "third_party"
    / "ieee1516.2-2025"
    / "resources"
    / "examples"
    / "RestaurantFOMmodule-2025.xml"
)
DEFAULT_P0_FOM = (
    Path(__file__).resolve().parents[2] / "fom" / "p0-tck.xml"
)
DEFAULT_MIM = (
    Path(__file__).resolve().parents[4]
    / "third_party"
    / "ieee1516.2-2025"
    / "resources"
    / "mim"
    / "HLAstandardMIM-2025.xml"
)
FEDERATE_LOST_MOM_REPORT_SCENARIOS = frozenset(
    {
        "cpp-tck.federate-lost-mom-report",
        "cpp-tck.federate-lost-mom-report-contract",
    }
)
SAVE_FAILURE_CONNECTION_LOSS_SCENARIOS = frozenset(
    {
        "cpp-tck.connection-loss-cleanup",
        "cpp-tck.connection-loss-cleanup-contract",
    }
)


def parse_arguments() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Run cpp-tck.connection-loss-cleanup through a process adapter"
    )
    parser.add_argument("--tck-executable", type=Path, required=True)
    parser.add_argument("--process-fixture", type=Path, required=True)
    parser.add_argument("--fom-path", type=Path)
    parser.add_argument("--mim-fom", type=Path, default=DEFAULT_MIM)
    parser.add_argument("--time-implementation", default="HLAinteger64Time")
    parser.add_argument(
        "--scenario",
        choices=(
            "cpp-tck.connection-loss-cleanup",
            "cpp-tck.connection-loss-cleanup-contract",
            "cpp-tck.federate-lost-mom-report",
            "cpp-tck.federate-lost-mom-report-contract",
            "cpp-tck.connection-loss-automatic-unconditional-divestiture",
            "cpp-tck.connection-loss-automatic-unconditional-divestiture-contract",
            "cpp-tck.connection-loss-automatic-delete-then-divest",
            "cpp-tck.connection-loss-automatic-delete-then-divest-contract",
            "cpp-tck.connection-loss-automatic-cancel-pending-acquisition",
            "cpp-tck.connection-loss-automatic-cancel-pending-acquisition-contract",
            "cpp-tck.automatic-resign-directive-delete-objects",
            "cpp-tck.automatic-resign-directive-delete-objects-contract",
        ),
        default="cpp-tck.connection-loss-cleanup",
    )
    parser.add_argument(
        "--callback-model",
        choices=("both", "evoked", "immediate"),
        default="both",
    )
    parser.add_argument("--provider-id", default="current-process")
    parser.add_argument("--timeout-ms", type=int, default=5000)
    parser.add_argument("--federation-name", default="process-execution")
    parser.add_argument("--owner-name", default="package-process-sender")
    parser.add_argument("--member-name", default="package-process-receiver")
    parser.add_argument("--federate-type", default="package-process-type")
    parser.add_argument("--owner-configuration-name", default="package-process-sender")
    parser.add_argument(
        "--member-configuration-name", default="package-process-receiver"
    )
    parser.add_argument("--configuration-name", default="")
    parser.add_argument("--additional-settings", default="")
    parser.add_argument("--service-report-directory", type=Path)
    parser.add_argument(
        "--artifact-directory",
        type=Path,
        help="Preserve adapter marker files and fixture diagnostics in this directory",
    )
    parser.add_argument("--interaction-class")
    parser.add_argument(
        "--cutoff-interaction-class",
        help="Application interaction used by the lost-federate TSO-cutoff case",
    )
    parser.add_argument("--object-class", default="HLAobjectRoot.Employee.Server")
    parser.add_argument("--attribute", default="Efficiency")
    parser.add_argument("--startup-timeout-s", type=float, default=30.0)
    parser.add_argument("--fixture-timeout-s", type=float, default=30.0)
    parser.add_argument("--scenario-timeout-s", type=float, default=60.0)
    parser.add_argument("--results", type=Path)
    parser.add_argument("--junit", type=Path)
    arguments = parser.parse_args()
    lost_mom_report = arguments.scenario in FEDERATE_LOST_MOM_REPORT_SCENARIOS
    save_failure_connection_loss = (
        arguments.scenario in SAVE_FAILURE_CONNECTION_LOSS_SCENARIOS
    )
    if arguments.fom_path is None:
        arguments.fom_path = (
            DEFAULT_P0_FOM
            if lost_mom_report or save_failure_connection_loss
            else DEFAULT_FOM
        )
    if arguments.interaction_class is None:
        arguments.interaction_class = (
            "HLAinteractionRoot.TckInteraction"
            if save_failure_connection_loss
            else "HLAinteractionRoot.CustomerTransactions.FoodServed.MainCourseServed"
        )
    if arguments.cutoff_interaction_class is None:
        arguments.cutoff_interaction_class = (
            "HLAinteractionRoot.TckInteraction"
            if lost_mom_report
            else "HLAinteractionRoot.CustomerTransactions.CustomerSeated"
        )
    return arguments


def wait_for_port(
    directory: Path,
    timeout_s: float,
    fixture: subprocess.Popen[bytes],
) -> int:
    port_path = directory / "port.txt"
    error_path = directory / "public-server-loss.error"
    deadline = time.monotonic() + timeout_s
    while time.monotonic() < deadline:
        try:
            port = int(port_path.read_text(encoding="utf-8").strip())
        except (FileNotFoundError, OSError, ValueError):
            port = 0
        if 0 < port <= 65535:
            return port
        exit_code = fixture.poll()
        if exit_code is not None:
            detail = (
                error_path.read_text(encoding="utf-8", errors="replace").strip()
                if error_path.is_file()
                else "no fixture error detail was written"
            )
            raise RuntimeError(
                "The provider loss fixture exited with code "
                f"{exit_code} before publishing a listening port: {detail}"
            )
        time.sleep(0.1)
    raise RuntimeError(
        "The provider loss fixture did not publish a listening port within "
        f"{timeout_s:g} seconds and remained running"
    )


def wait_for_fixture(process: subprocess.Popen[bytes], timeout_s: float) -> int:
    deadline = time.monotonic() + timeout_s
    while process.poll() is None and time.monotonic() < deadline:
        time.sleep(0.1)
    if process.poll() is None:
        process.terminate()
        try:
            process.wait(timeout=5)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait()
        raise RuntimeError("The provider loss fixture did not terminate")
    return int(process.returncode)


def tck_command(
    arguments: argparse.Namespace,
    callback_model: str,
    scenario_id: str,
    port: int,
    marker: Path,
    ready_marker: Path,
    results: Path,
    junit: Path,
) -> list[str]:
    interaction_class = arguments.interaction_class
    if scenario_id in FEDERATE_LOST_MOM_REPORT_SCENARIOS:
        interaction_class = arguments.cutoff_interaction_class
    command = [
        str(arguments.tck_executable),
        "--fom",
        str(arguments.fom_path),
        "--mim-fom",
        str(arguments.mim_fom),
        "--time-implementation",
        arguments.time_implementation,
        "--scenario",
        scenario_id,
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--rti-address",
        f"tcp://127.0.0.1:{port}",
        "--federation-name",
        arguments.federation_name,
        "--owner-name",
        arguments.owner_name,
        "--member-name",
        arguments.member_name,
        "--federate-type",
        arguments.federate_type,
        "--owner-configuration-name",
        arguments.owner_configuration_name,
        "--member-configuration-name",
        arguments.member_configuration_name,
        "--interaction-class",
        interaction_class,
        "--object-class",
        arguments.object_class,
        "--attribute",
        arguments.attribute,
        "--connection-loss-server-managed",
        "--connection-loss-marker",
        str(marker),
        "--connection-loss-ready-marker",
        str(ready_marker),
        "--timeout-ms",
        str(arguments.timeout_ms),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    if arguments.configuration_name:
        command.extend(["--configuration-name", arguments.configuration_name])
    # Keep the intentional transport-loss cases bounded. The production
    # profile retains its standard reconnect default; these tests shorten only
    # the adapter clients' retry window so ConnectionLost can be observed.
    additional_settings = (
        arguments.additional_settings or "FED_TIMEOUT_RECONNECT=0.25"
    )
    command.extend(["--additional-settings", additional_settings])
    return command


def run_one(
    arguments: argparse.Namespace,
    callback_model: str,
    scenario_id: str,
    root: Path,
) -> tuple[int, TckEvidencePayload, ET.Element]:
    marker_directory = root / callback_model
    marker_directory.mkdir()
    if arguments.service_report_directory:
        (marker_directory / "service-report-directory.txt").write_text(
            str(arguments.service_report_directory.resolve()) + "\n",
            encoding="utf-8",
        )
    results = marker_directory / "results.json"
    junit = marker_directory / "results.xml"
    marker = marker_directory / "receiver-loss.ok"
    ready_marker = marker_directory / "connection-loss-ready.ok"
    (marker_directory / (callback_model + ".mode")).write_text(
        "enabled", encoding="utf-8"
    )
    if scenario_id in {
        "cpp-tck.connection-loss-automatic-unconditional-divestiture",
        "cpp-tck.connection-loss-automatic-unconditional-divestiture-contract",
    }:
        (marker_directory / "automatic-unconditional.mode").write_text(
            "enabled\n", encoding="utf-8"
        )
    if scenario_id in {
        "cpp-tck.connection-loss-automatic-delete-then-divest",
        "cpp-tck.connection-loss-automatic-delete-then-divest-contract",
    }:
        (marker_directory / "automatic-delete-then-divest.mode").write_text(
            "enabled\n", encoding="utf-8"
        )
    if scenario_id in {
        "cpp-tck.automatic-resign-directive-delete-objects",
        "cpp-tck.automatic-resign-directive-delete-objects-contract",
    }:
        (marker_directory / "automatic-delete-objects.mode").write_text(
            "enabled\n", encoding="utf-8"
        )
    if scenario_id in {
        "cpp-tck.connection-loss-automatic-cancel-pending-acquisition",
        "cpp-tck.connection-loss-automatic-cancel-pending-acquisition-contract",
    }:
        (marker_directory / "automatic-cancel-pending-acquisition.mode").write_text(
            "enabled\n", encoding="utf-8"
        )
    if scenario_id in {
        "cpp-tck.federate-lost-mom-report",
        "cpp-tck.federate-lost-mom-report-contract",
    }:
        (marker_directory / "federate-lost-mom-report.mode").write_text(
            "enabled\n", encoding="utf-8"
        )
    if scenario_id in {
        "cpp-tck.connection-loss-cleanup",
        "cpp-tck.connection-loss-cleanup-contract",
    }:
        (marker_directory / "save-failure-during-connection-loss.mode").write_text(
            "enabled\n", encoding="utf-8"
        )
    fixture: subprocess.Popen[bytes] | None = None
    try:
        fixture = subprocess.Popen(
            [
                str(arguments.process_fixture),
                "public-server-loss",
                str(marker_directory),
            ]
        )
        port = wait_for_port(marker_directory, arguments.startup_timeout_s, fixture)
        try:
            tck_result = subprocess.run(
                tck_command(
                    arguments,
                    callback_model,
                    scenario_id,
                    port,
                    marker,
                    ready_marker,
                    results,
                    junit,
                ),
                check=False,
                capture_output=True,
                text=True,
                errors="replace",
                timeout=arguments.scenario_timeout_s,
            )
        except subprocess.TimeoutExpired as error:
            for label, output in (("stdout", error.stdout), ("stderr", error.stderr)):
                if output:
                    decoded = (
                        output.decode("utf-8", errors="replace")
                        if isinstance(output, bytes)
                        else output
                    )
                    print(
                        f"portable TCK {label} before timeout:\n{decoded.rstrip()}",
                        file=sys.stderr,
                    )
            fixture_error = marker_directory / "public-server-loss.error"
            receiver_closed = marker_directory / "receiver-closed.ok"
            fixture_status = fixture.poll()
            fixture_state = (
                "running" if fixture_status is None else f"exited({fixture_status})"
            )
            markers = (
                f"ready={ready_marker.is_file()}, "
                f"receiver_closed={receiver_closed.is_file()}, "
                f"callback_ok={marker.is_file()}"
            )
            fixture_detail = (
                fixture_error.read_text(encoding="utf-8", errors="replace").strip()
                if fixture_error.is_file()
                else "no fixture error detail"
            )
            raise RuntimeError(
                f"The portable TCK did not finish {scenario_id} [{callback_model}] "
                f"within {arguments.scenario_timeout_s:g} seconds; "
                f"fixture={fixture_state}, {markers}; {fixture_detail}"
            ) from error
        payload = (
            load_tck_evidence(results) if results.is_file() else empty_tck_evidence()
        )
        junit_root = (
            ET.parse(junit).getroot() if junit.is_file() else ET.Element("testsuite")
        )
        if tck_result.returncode != 0:
            print(
                "portable TCK exited with code "
                f"{tck_result.returncode}; results_written={results.is_file()}, "
                f"junit_written={junit.is_file()}",
                file=sys.stderr,
            )
            for label, output in (
                ("stdout", tck_result.stdout),
                ("stderr", tck_result.stderr),
            ):
                if output:
                    print(
                        f"portable TCK {label}:\n{output.rstrip()}",
                        file=sys.stderr,
                    )
            fixture_error = marker_directory / "public-server-loss.error"
            receiver_closed = marker_directory / "receiver-closed.ok"
            allocated_reports = marker_directory / "service-report-files.txt"
            configured_report_directory = (
                marker_directory / "service-report-directory-loaded.txt"
            )
            if fixture_error.is_file():
                detail = fixture_error.read_text(encoding="utf-8").strip()
                print(f"connection-loss fixture failed: {detail}", file=sys.stderr)
            if allocated_reports.is_file():
                print(
                    "connection-loss fixture allocated service reports: "
                    + allocated_reports.read_text(
                        encoding="utf-8", errors="replace"
                    ).strip(),
                    file=sys.stderr,
                )
            if configured_report_directory.is_file():
                print(
                    "connection-loss fixture report directory: "
                    + configured_report_directory.read_text(
                        encoding="utf-8", errors="replace"
                    ).strip(),
                    file=sys.stderr,
                )
            elif ready_marker.is_file() and not receiver_closed.is_file():
                fixture_status = fixture.poll()
                if fixture_status is None:
                    detail = "fixture is still running"
                else:
                    detail = f"fixture exited with code {fixture_status}"
                print(
                    "connection-loss fixture did not close the receiver after the TCK readiness signal ("
                    + detail
                    + ")",
                    file=sys.stderr,
                )
            elif receiver_closed.is_file():
                print(
                    "connection-loss fixture closed the receiver; the TCK failed during post-loss assertions (see the preceding TCK result for the specific failure)",
                    file=sys.stderr,
                )
            return int(tck_result.returncode), payload, junit_root
        if not marker.is_file():
            raise RuntimeError(
                "The TCK did not write the connection-loss completion marker"
            )
        fixture_status = wait_for_fixture(fixture, arguments.fixture_timeout_s)
        fixture = None
        if fixture_status != 0:
            raise RuntimeError(
                f"The provider loss fixture returned exit code {fixture_status}"
            )
        return 0, payload, junit_root
    finally:
        if fixture is not None and fixture.poll() is None:
            fixture.terminate()
            try:
                fixture.wait(timeout=5)
            except subprocess.TimeoutExpired:
                fixture.kill()
                fixture.wait()


def write_combined_evidence(
    arguments: argparse.Namespace,
    payloads: Sequence[TckEvidencePayload],
    junit_roots: Sequence[ET.Element],
) -> None:
    if arguments.results is not None and payloads:
        combined = combine_tck_evidence(payloads, arguments.callback_model)
        arguments.results.parent.mkdir(parents=True, exist_ok=True)
        arguments.results.write_text(
            json.dumps(combined, indent=2, sort_keys=True) + "\n",
            encoding="utf-8",
        )
    if arguments.junit is not None and junit_roots:
        test_count = sum(int(root.attrib.get("tests", "0")) for root in junit_roots)
        failure_count = sum(
            int(root.attrib.get("failures", "0")) for root in junit_roots
        )
        combined_root = ET.Element(
            "testsuite",
            {
                "name": "hla-rti-cpp-tck",
                "tests": str(test_count),
                "failures": str(failure_count),
            },
        )
        for root in junit_roots:
            combined_root.extend(list(root))
        arguments.junit.parent.mkdir(parents=True, exist_ok=True)
        ET.ElementTree(combined_root).write(
            arguments.junit,
            encoding="utf-8",
            xml_declaration=True,
        )


def run(arguments: argparse.Namespace) -> int:
    for path, description in (
        (arguments.tck_executable, "TCK executable"),
        (arguments.process_fixture, "process fixture"),
        (arguments.fom_path, "FOM"),
        (arguments.mim_fom, "MIM"),
    ):
        if not path.is_file():
            raise FileNotFoundError(f"{description} does not exist: {path}")

    root = (
        arguments.artifact_directory
        if arguments.artifact_directory is not None
        else Path(tempfile.mkdtemp(prefix="hla-rti-cpp-tck-"))
    )
    root.mkdir(parents=True, exist_ok=True)
    try:
        models = (
            ("evoked", "immediate")
            if arguments.callback_model == "both"
            else (arguments.callback_model,)
        )
        exit_code = 0
        payloads: list[TckEvidencePayload] = []
        junit_roots: list[ET.Element] = []
        for callback_model in models:
            code, payload, junit_root = run_one(
                arguments,
                callback_model,
                arguments.scenario,
                root,
            )
            exit_code = exit_code or code
            if payload.document:
                payloads.append(payload)
            junit_roots.append(junit_root)
        write_combined_evidence(arguments, payloads, junit_roots)
        return int(exit_code)
    finally:
        if arguments.artifact_directory is None:
            shutil.rmtree(root, ignore_errors=True)


def main() -> int:
    try:
        return run(parse_arguments())
    except (OSError, RuntimeError, TypeError, ValueError) as error:
        print(f"connection-loss adapter failed: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
