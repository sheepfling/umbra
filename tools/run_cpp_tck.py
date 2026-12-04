"""Configure, build, and run the installed-package C++ TCK adapter.

The runner intentionally uses only the Python standard library.  CMake owns
the provider/package boundary and CTest owns the configured matrix; this
module only assembles argument lists and starts those tools without a shell.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET
from collections.abc import Iterable, Mapping, MutableMapping, Sequence
from pathlib import Path
from typing import TypedDict, cast

try:
    from .cpp_tck import (
        CPP_TCK_STANDARD,
        CPP_API_LANGUAGE,
        CPP_API_METHOD_MAPPING_SOURCE,
        CPP_API_PROFILE,
        DEFAULT_CATALOG,
        ROOT,
        STANDARD_CALLBACK_MODELS,
        CppTckCatalog,
        CppTckScenario,
        callback_models_for_scenario,
        load_catalog,
    )
except ImportError:  # Direct invocation: python tools/run_cpp_tck.py
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from cpp_tck import (
        CPP_TCK_STANDARD,
        CPP_API_LANGUAGE,
        CPP_API_METHOD_MAPPING_SOURCE,
        CPP_API_PROFILE,
        DEFAULT_CATALOG,
        ROOT,
        STANDARD_CALLBACK_MODELS,
        CppTckCatalog,
        CppTckScenario,
        callback_models_for_scenario,
        load_catalog,
    )


ADAPTER = ROOT / "packages" / "hla-rti-cpp-tck" / "adapters" / "current-package"
AUTHORIZER_CONNECT_DECISION_SCENARIO = (
    "cpp-tck.authorizer-connect-service-decision"
)
AUTHORIZER_FACTORY_FACTORY_RUNTIME_SELECTION_SCENARIO = (
    "cpp-tck.authorizer-factory-factory-runtime-selection"
)
AUTHORIZER_UNRECOGNIZED_CREDENTIALS_SCENARIO = (
    "cpp-tck.authorizer-unrecognized-credentials-unauthorized"
)
AUTHORIZER_DISABLED_CREDENTIALS_SCENARIO = (
    "cpp-tck.authorizer-disabled-service-rejects-credentials"
)
AUTHORIZER_FEDERATION_DECISION_SCENARIO = (
    "cpp-tck.authorizer-federation-service-decision"
)
AUTHORIZER_DESTROY_DECISION_SCENARIO = (
    "cpp-tck.authorizer-destroy-service-decision"
)
AUTHORIZER_JOIN_DECISION_SCENARIO = "cpp-tck.authorizer-join-service-decision"
AUTHORIZER_NO_CREDENTIALS_SCENARIO = "cpp-tck.authorizer-no-credentials-connect"
AUTHORIZER_RID_CONFIGURATION_SCENARIO = (
    "cpp-tck.authorizer-rid-configuration-decision"
)
AUTHORIZER_SINGLE_SERVICE_SCENARIO = (
    "cpp-tck.authorizer-single-service-per-rid-profile"
)
FEDERATE_RESIGNED_FORCED_DEPARTURE_SCENARIO = (
    "cpp-tck.federate-resigned-forced-departure"
)
AUTHORIZER_CONNECT_DECISION_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_authorizer_connect_decision.py"
)
AUTHORIZER_DISABLED_CREDENTIALS_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_authorizer_disabled_credentials.py"
)
AUTHORIZER_FEDERATION_DECISION_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_authorizer_federation_decision.py"
)
AUTHORIZER_RID_CONFIGURATION_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_authorizer_rid_configuration.py"
)
FEDERATE_RESIGNED_FORCED_DEPARTURE_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_federate_resigned_forced_departure.py"
)
FOM_ROOT = ROOT / "packages" / "hla-rti-cpp-tck" / "fom"
DEFAULT_MIM = (
    ROOT
    / "third_party"
    / "ieee1516.2-2025"
    / "resources"
    / "mim"
    / "HLAstandardMIM-2025.xml"
)
DEFAULT_INVALID_FOM = (
    FOM_ROOT / "invalid-malformed-tck.xml",
    FOM_ROOT / "invalid-namespace-tck.xml",
    FOM_ROOT / "invalid-duplicate-tck.xml",
)
DEFAULT_SCHEMA_VALID_FOM = FOM_ROOT / "schema-valid-minimal-2025-tck.xml"
DEFAULT_SCHEMA_INVALID_FOM = (
    FOM_ROOT / "schema-invalid-reliable-enumeration-2025-tck.xml"
)
DEFAULT_STANDARD_INVALID_FOM = (
    FOM_ROOT / "invalid-zero-update-rate-tck.xml",
    FOM_ROOT / "invalid-dimension-default-value-tck.xml",
    FOM_ROOT / "invalid-array-cardinality-tck.xml",
    FOM_ROOT / "invalid-variable-array-encoding-tck.xml",
    FOM_ROOT / "invalid-fixed-array-encoding-tck.xml",
    FOM_ROOT / "invalid-reference-object-name-tck.xml",
    FOM_ROOT / "invalid-reference-basic-representation-tck.xml",
    FOM_ROOT / "invalid-data-type-representation-name-collision-tck.xml",
    FOM_ROOT / "invalid-basic-data-representation-reserved-hla-name-tck.xml",
    FOM_ROOT / "invalid-basic-data-representation-endian-enumeration-tck.xml",
)

# Keep direct child-process command lines below the limits imposed by common
# process launchers. Large common option sets use the executable's argument
# file; scenario IDs can still be partitioned without changing the test binary.
DIRECT_COMMAND_LENGTH_LIMIT = 24000


class _ResolvedPathInputs(TypedDict):
    package_prefix: Path
    build_directory: Path
    service_report_directory: Path
    fom: Path
    schema_valid_fom: Path
    schema_invalid_fom: Path
    model_fom: Path
    rate_fom: Path
    ddm_fom: Path
    multi_attribute_fom: Path
    three_dimensional_fom: Path
    mim_fom: Path
    switches_fom: Path
    auto_provide_fom: Path
    data_type_merge_consumer_fom: Path
    data_type_merge_provider_fom: Path
    data_type_merge_conflicting_provider_fom: Path
    variant_alternative_base_fom: Path
    variant_alternative_disjoint_fom: Path
    variant_alternative_overlap_fom: Path
    interaction_parameter_base_fom: Path
    interaction_parameter_disjoint_fom: Path
    interaction_parameter_conflict_fom: Path
    object_attribute_base_fom: Path
    object_attribute_disjoint_fom: Path
    object_attribute_conflict_fom: Path
    known_class_fom: Path
    known_class_disabled_fom: Path
    ownership_extension_fom: Path


class ResolvedInputs(_ResolvedPathInputs):
    ddm_dimensions: list[str]
    three_dimensions: list[str]
    additional_fom: list[Path]
    invalid_fom: list[Path]
    standard_invalid_fom: list[Path]
    scenario_foms: list[str]


class _ResolvedInputsBuilder(_ResolvedPathInputs, total=False):
    ddm_dimensions: list[str]
    three_dimensions: list[str]
    additional_fom: list[Path]
    invalid_fom: list[Path]
    standard_invalid_fom: list[Path]
    scenario_foms: list[str]


class ConfiguredPackagePaths(TypedDict, total=False):
    umbra_rti_DIR: Path
    HLA_RTI_TCK_API_INCLUDE_DIR: Path


class DirectRunSummary(TypedDict):
    executable: str
    scenario_count: int
    scenario_ids: list[str]
    callback_model: str
    results: str | None
    junit: str | None


def default_path(relative: str) -> Path:
    return ROOT / relative


def resolve_path(value: str | Path, *, must_exist: bool, label: str) -> Path:
    path = Path(value)
    if not path.is_absolute():
        path = Path.cwd() / path
    path = path.resolve()
    if must_exist and not path.is_file():
        raise ValueError(f"{label} does not exist: {path}")
    return path


def resolve_directory(value: str | Path, *, must_exist: bool, label: str) -> Path:
    path = Path(value)
    if not path.is_absolute():
        path = Path.cwd() / path
    path = path.resolve()
    if must_exist and not path.is_dir():
        raise ValueError(f"{label} does not exist: {path}")
    return path


def path_list(
    values: Iterable[str], defaults: Iterable[Path], label: str
) -> list[Path]:
    selected = list(values)
    if not selected:
        selected = [str(value) for value in defaults]
    return [resolve_path(value, must_exist=True, label=label) for value in selected]


def join_cmake_list(values: Iterable[Path | str]) -> str:
    return ";".join(str(value) for value in values)


def command_text(command: Sequence[str]) -> str:
    if os.name == "nt":
        return subprocess.list2cmdline(command)
    return shlex.join(command)


def command_length(command: Sequence[str]) -> int:
    return len(os.fsencode(command_text(command)))


def run_command(
    command: Sequence[str],
    *,
    cwd: Path,
    env: Mapping[str, str] | None = None,
) -> None:
    command_arguments = list(command)
    executable_name = (
        Path(command_arguments[0]).name.casefold().removesuffix(".exe")
        if command_arguments
        else ""
    )
    if (
        executable_name == "hla_rti_cpp_tck"
        and not (
            len(command_arguments) > 1
            and command_arguments[1] == "--common-arguments-file"
        )
        and command_length(command_arguments) > DIRECT_COMMAND_LENGTH_LIMIT
    ):
        if any("\n" in value or "\r" in value for value in command_arguments[1:]):
            raise ValueError(
                "long direct C++ TCK arguments cannot contain newline characters"
            )
        with tempfile.TemporaryDirectory(prefix="cpp-tck-arguments-") as directory:
            argument_file = Path(directory) / "common-arguments.txt"
            with argument_file.open("w", encoding="utf-8", newline="\n") as stream:
                stream.writelines(f"{value}\n" for value in command_arguments[1:])
            command_arguments = [
                command_arguments[0],
                "--common-arguments-file",
                str(argument_file),
            ]
            print(f"+ {command_text(command_arguments)}", flush=True)
            subprocess.run(command_arguments, cwd=cwd, env=env, check=True)
        return
    print(f"+ {command_text(command_arguments)}", flush=True)
    subprocess.run(command_arguments, cwd=cwd, env=env, check=True)


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--package-prefix",
        required=True,
        help="Explicit installed provider package prefix; registry lookup is disabled",
    )
    parser.add_argument(
        "--build-directory",
        default=".build/cpp-tck-python",
        help="CMake build directory (default: .build/cpp-tck-python)",
    )
    parser.add_argument(
        "--service-report-directory",
        default="",
        help="Embedded profile's service-report directory (uses the adapter default when omitted)",
    )
    parser.add_argument("--generator", help="Optional CMake generator name")
    parser.add_argument(
        "--cxx-compiler",
        default="",
        help="Optional CMake C++ compiler path or executable name",
    )
    parser.add_argument("--cmake", default="cmake", help="CMake executable")
    parser.add_argument("--ctest", default="ctest", help="CTest executable")
    parser.add_argument(
        "--configuration",
        default="Debug",
        help="Build/CTest configuration (default: Debug)",
    )
    parser.add_argument(
        "--build-parallel",
        type=int,
        default=max(1, os.cpu_count() or 1),
        help="Build and CTest worker count (default: all available CPUs)",
    )
    parser.add_argument(
        "--scenario-set",
        choices=("verified", "all"),
        default=None,
        help="Catalog promotion set for CTest (default: verified for suite runs, all for explicit --scenario runs)",
    )
    parser.add_argument(
        "--scenario",
        action="append",
        default=[],
        help="Run this catalog scenario directly; repeat for a focused slice",
    )
    parser.add_argument(
        "--callback-model",
        choices=("both", "evoked", "immediate"),
        default="both",
        help="Callback model for CTest and direct evidence (default: both)",
    )
    parser.add_argument(
        "--time-implementation",
        default="HLAinteger64Time",
        help="Logical-time implementation selected by the adapter",
    )
    parser.add_argument(
        "--unsupported-time-implementation",
        default="TckUnavailableTimeFactory",
        help="Logical-time implementation name known to be unsupported by this provider",
    )
    parser.add_argument("--provider-id", default="installed-package")
    parser.add_argument("--timeout-ms", type=int, default=10000)

    parser.add_argument(
        "--fom", default=str(default_path("packages/hla-rti-cpp-tck/fom/p0-tck.xml"))
    )
    parser.add_argument(
        "--model-fom",
        default=str(default_path("packages/hla-rti-cpp-tck/fom/fom-model-tck.xml")),
    )
    parser.add_argument("--fom-custom-transportation", default="TckBestEffort")
    parser.add_argument(
        "--fom-additional-transportation",
        default="TckAdditionalTransport",
    )
    parser.add_argument("--fom-dimension", default="TckDimension")
    parser.add_argument(
        "--fom-additional-dimension",
        default="TckAdditionalDimension",
    )
    parser.add_argument(
        "--fom-additional-dimension-object-class",
        default="HLAobjectRoot.TckExtensionDimensionalObject",
    )
    parser.add_argument(
        "--fom-additional-dimension-attribute",
        default="AdditionalValue",
    )
    parser.add_argument(
        "--rate-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/attribute-relevance-rate-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--ddm-fom",
        default=str(default_path("packages/hla-rti-cpp-tck/fom/ddm-tck.xml")),
    )
    parser.add_argument(
        "--multi-attribute-fom",
        default=str(
            default_path("packages/hla-rti-cpp-tck/fom/ddm-multi-attribute-tck.xml")
        ),
    )
    parser.add_argument(
        "--three-dimensional-fom",
        default=str(
            default_path("packages/hla-rti-cpp-tck/fom/ddm-three-dimensional-tck.xml")
        ),
    )
    parser.add_argument("--mim-fom", default=str(DEFAULT_MIM))
    parser.add_argument(
        "--switches-fom",
        default=str(default_path("packages/hla-rti-cpp-tck/fom/switches-tck.xml")),
    )
    parser.add_argument(
        "--auto-provide-fom",
        default=str(default_path("packages/hla-rti-cpp-tck/fom/auto-provide-tck.xml")),
    )
    parser.add_argument(
        "--data-type-merge-consumer-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/data-type-merge-consumer-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--data-type-merge-provider-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/data-type-merge-provider-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--data-type-merge-conflicting-provider-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/data-type-merge-conflicting-provider-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--variant-alternative-base-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/variant-alternative-base-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--variant-alternative-disjoint-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/variant-alternative-disjoint-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--variant-alternative-overlap-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/variant-alternative-overlap-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--interaction-parameter-base-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/interaction-parameter-merge-base-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--interaction-parameter-disjoint-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/interaction-parameter-merge-disjoint-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--interaction-parameter-conflict-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/interaction-parameter-merge-conflict-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--object-attribute-base-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/object-attribute-merge-base-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--object-attribute-disjoint-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/object-attribute-merge-disjoint-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--object-attribute-conflict-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/object-attribute-merge-conflict-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--scenario-fom",
        action="append",
        default=None,
        metavar="NAME=FILE",
        help="repeatable adapter-owned FOM binding; explicit bindings replace adapter defaults",
    )
    parser.add_argument(
        "--known-class-fom",
        default=str(
            default_path("packages/hla-rti-cpp-tck/fom/known-class-advisory-tck.xml")
        ),
    )
    parser.add_argument(
        "--known-class-disabled-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/known-class-advisory-disabled-tck.xml"
            )
        ),
    )
    parser.add_argument(
        "--ownership-extension-fom",
        default=str(
            default_path(
                "packages/hla-rti-cpp-tck/fom/ownership-post-join-extension-tck.xml"
            )
        ),
        help="FOM module adding an attribute to an already registered class at join",
    )
    parser.add_argument(
        "--ddm-dimension",
        action="append",
        default=[],
        help="DDM dimension name; repeat for the two-dimensional fixture",
    )
    parser.add_argument(
        "--three-dimensional-dimension",
        action="append",
        default=[],
        help="Three-dimensional DDM dimension name; repeat at least three times",
    )
    parser.add_argument(
        "--three-dimensional-object-class",
        default="HLAobjectRoot.TckThreeDimensionalObject",
    )
    parser.add_argument("--three-dimensional-attribute", default="Value")
    parser.add_argument(
        "--custom-regional-object-class",
        default="HLAobjectRoot.TckTransportRegionalObject",
    )
    parser.add_argument("--custom-regional-attribute", default="RegionalValue")
    parser.add_argument(
        "--custom-regional-interaction-class",
        default="HLAinteractionRoot.TckTransportRegionalInteraction",
    )
    parser.add_argument("--custom-regional-parameter", default="RegionalPayload")
    parser.add_argument(
        "--additional-fom",
        action="append",
        default=[],
        help="Additional FOM module; repeat to replace the default extension",
    )
    parser.add_argument(
        "--schema-valid-fom",
        default=str(DEFAULT_SCHEMA_VALID_FOM),
        help="Official-XSD-valid FDD used by Annex F TCK coverage",
    )
    parser.add_argument(
        "--schema-invalid-fom",
        default=str(DEFAULT_SCHEMA_INVALID_FOM),
        help="Well-formed official-XSD-invalid FDD used by Annex F TCK coverage",
    )
    parser.add_argument(
        "--invalid-fom",
        action="append",
        default=[],
        help="Invalid FOM module; repeat to replace the default invalid corpus",
    )
    parser.add_argument(
        "--standard-invalid-fom",
        action="append",
        default=[],
        help="Standard-invalid FOM module; repeat to replace the default corpus",
    )

    parser.add_argument("--object-class", default="HLAobjectRoot.TckObject")
    parser.add_argument("--attribute", default="Value")
    parser.add_argument("--secondary-attribute", default="Name")
    parser.add_argument("--ownership-added-attribute", default="AddedAfterRegistration")
    parser.add_argument("--object-class-third-attribute", default="PayRate")
    parser.add_argument(
        "--auto-provide-object-class",
        default="HLAobjectRoot.TckAutoProvideObject",
    )
    parser.add_argument("--auto-provide-first", default="ProviderAValue")
    parser.add_argument("--auto-provide-second", default="ProviderBValue")
    parser.add_argument(
        "--multi-attribute-object-class",
        default="HLAobjectRoot.TckMultiAttributeObject",
    )
    parser.add_argument("--multi-attribute-first", default="FirstValue")
    parser.add_argument("--multi-attribute-second", default="SecondValue")
    parser.add_argument(
        "--timestamped-attribute-passel-object-class",
        default="HLAobjectRoot.TckTimestampedAttributePasselObject",
    )
    parser.add_argument(
        "--timestamped-attribute-passel-reliable-attribute",
        default="ReliableValue",
    )
    parser.add_argument(
        "--timestamped-attribute-passel-best-effort-attribute",
        default="BestEffortValue",
    )
    parser.add_argument(
        "--rate-object-class",
        default="HLAobjectRoot.TckRateObject",
    )
    parser.add_argument("--rate-reliable-attribute", default="ReliableValue")
    parser.add_argument("--rate-best-effort-attribute", default="BestEffortValue")
    parser.add_argument("--rate-designator", default="TckSlow")
    parser.add_argument("--fom-update-rate", default="TckFast")
    parser.add_argument("--fom-additional-update-rate", default="TckAdditionalRate")
    parser.add_argument(
        "--interaction-class", default="HLAinteractionRoot.TckInteraction"
    )
    parser.add_argument(
        "--preferred-timestamp-interaction-class",
        default="HLAinteractionRoot.TckPreferredTimestampInteraction",
    )
    parser.add_argument(
        "--preferred-receive-interaction-class",
        default="HLAinteractionRoot.TckPreferredReceiveInteraction",
    )
    parser.add_argument(
        "--secondary-directed-object-class",
        default="HLAobjectRoot.TckObject.TckSecondaryObject",
    )
    parser.add_argument(
        "--secondary-directed-interaction-class",
        default="HLAinteractionRoot.TckSecondaryDirectedInteraction",
    )
    parser.add_argument(
        "--secondary-directed-interaction-parameter",
        default="SecondaryPayload",
    )
    parser.add_argument("--parameter", default="Payload")
    parser.add_argument(
        "--known-class-object-class",
        default="HLAobjectRoot.TckKnownClassObject",
    )
    parser.add_argument(
        "--known-class-derived-object-class",
        default="HLAobjectRoot.TckKnownClassObject.TckKnownClassDerivedObject",
    )
    parser.add_argument("--known-class-known-attribute", default="Name")
    parser.add_argument("--known-class-derived-attribute", default="Efficiency")

    parser.add_argument("--rti-address", default="")
    parser.add_argument("--configuration-name", default="")
    parser.add_argument("--owner-configuration-name", default="")
    parser.add_argument("--member-configuration-name", default="")
    parser.add_argument("--additional-settings", default="")
    parser.add_argument("--federation-prefix", default="cpp-tck")
    parser.add_argument("--federation-name", default="")
    parser.add_argument("--owner-name", default="tck-owner")
    parser.add_argument("--member-name", default="tck-member")
    parser.add_argument("--federate-type", default="tck-type")

    parser.add_argument("--connection-loss-marker", default="")
    parser.add_argument("--connection-loss-server-managed", action="store_true")
    parser.add_argument(
        "--connection-loss-fixture",
        default="",
        help=(
            "Adapter-managed connection-loss fixture executable. When supplied, "
            "the Python adapter harness contributes the connection-loss evidence "
            "to the direct result instead of invoking that scenario in-process."
        ),
    )
    parser.add_argument(
        "--federate-resignation-fixture",
        default="",
        help=(
            "Process fixture for the adapter-required public Federate Resigned "
            "TCK scenario"
        ),
    )
    parser.add_argument(
        "--message-history-recovery-fixture",
        default="",
        help=(
            "Process fixture executable for public TCK message-history replay "
            "scenarios"
        ),
    )
    parser.add_argument(
        "--federate-heartbeat-fixture",
        "--websocket-frame-fixture",
        "--tls-encryption-only-fixture",
        "--tls-server-validation-fixture",
        dest="federate_heartbeat_fixture",
        default="",
        help="Process fixture for adapter-managed heartbeat, WebSocket, and TLS TCK scenarios",
    )
    parser.add_argument(
        "--ownership-service-report-fixture",
        "--confirm-divestiture-fixture",
        dest="ownership_service_report_fixture",
        default="",
        help=(
            "Optional process fixture executable for public Query Ownership, "
            "Cancel Acquisition, and Confirm Divestiture service-report scenarios"
        ),
    )
    parser.add_argument("--connection-loss-fom", default="")
    parser.add_argument("--connection-loss-federation-name", default="")
    parser.add_argument("--connection-loss-owner-name", default="")
    parser.add_argument("--connection-loss-member-name", default="")
    parser.add_argument("--connection-loss-federate-type", default="")
    parser.add_argument("--connection-loss-owner-configuration-name", default="")
    parser.add_argument("--connection-loss-member-configuration-name", default="")
    parser.add_argument("--connection-loss-configuration-name", default="")
    parser.add_argument("--connection-loss-additional-settings", default="")
    parser.add_argument("--connection-loss-interaction-class", default="")
    parser.add_argument("--connection-loss-cutoff-interaction-class", default="")
    parser.add_argument("--connection-loss-object-class", default="")
    parser.add_argument("--connection-loss-attribute", default="")
    parser.add_argument("--results", help="Write direct-run JSON evidence to this path")
    parser.add_argument("--junit", help="Write direct-run JUnit evidence to this path")
    parser.add_argument(
        "--skip-configure",
        action="store_true",
        help="Reuse an existing CMake configuration",
    )
    parser.add_argument(
        "--skip-build",
        action="store_true",
        help="Reuse an existing built executable",
    )
    parser.add_argument(
        "--skip-ctest",
        action="store_true",
        help="Do not run the configured CTest matrix",
    )
    return parser


def load_arguments(parser: argparse.ArgumentParser) -> argparse.Namespace:
    arguments = parser.parse_args()
    arguments.scenario_set = resolve_scenario_set(
        arguments.scenario_set, arguments.scenario
    )
    if arguments.build_parallel < 1:
        parser.error("--build-parallel must be at least 1")
    if arguments.timeout_ms < 1:
        parser.error("--timeout-ms must be positive")
    if not shutil.which(arguments.cmake):
        parser.error(f"CMake executable was not found: {arguments.cmake}")
    if not arguments.skip_ctest and not shutil.which(arguments.ctest):
        parser.error(f"CTest executable was not found: {arguments.ctest}")
    return arguments


def resolve_scenario_set(
    requested_scenario_set: str | None, selected_scenarios: Sequence[str]
) -> str:
    if requested_scenario_set is not None:
        return requested_scenario_set
    return "all" if selected_scenarios else "verified"


def resolve_inputs(arguments: argparse.Namespace) -> ResolvedInputs:
    if arguments.connection_loss_marker:
        arguments.connection_loss_marker = str(
            resolve_path(
                arguments.connection_loss_marker,
                must_exist=False,
                label="connection-loss marker",
            )
        )
    if arguments.connection_loss_fixture:
        arguments.connection_loss_fixture = str(
            resolve_path(
                arguments.connection_loss_fixture,
                must_exist=True,
                label="connection-loss fixture",
            )
        )
    if arguments.federate_resignation_fixture:
        arguments.federate_resignation_fixture = str(
            resolve_path(
                arguments.federate_resignation_fixture,
                must_exist=True,
                label="forced-resignation process fixture",
            )
        )
    if arguments.message_history_recovery_fixture:
        arguments.message_history_recovery_fixture = str(
            resolve_path(
                arguments.message_history_recovery_fixture,
                must_exist=True,
                label="message-history recovery fixture",
            )
        )
    if arguments.federate_heartbeat_fixture:
        arguments.federate_heartbeat_fixture = str(
            resolve_path(
                arguments.federate_heartbeat_fixture,
                must_exist=True,
                label="process TCK fixture",
            )
        )
    if arguments.connection_loss_fom:
        arguments.connection_loss_fom = str(
            resolve_path(
                arguments.connection_loss_fom,
                must_exist=True,
                label="connection-loss FOM",
            )
        )
    package_prefix = resolve_directory(
        arguments.package_prefix,
        must_exist=True,
        label="package prefix",
    )
    build_directory = resolve_directory(
        arguments.build_directory,
        must_exist=False,
        label="build directory",
    )
    if arguments.service_report_directory:
        service_report_directory = resolve_directory(
            arguments.service_report_directory,
            must_exist=False,
            label="service-report directory",
        )
    else:
        # Windows app sandboxes can make TEMP deep enough that the scenario's
        # federation and report-file names exceed the legacy path limit. Keep
        # the default beside the build tree; callers can still override it.
        default_report_directory = build_directory.parent / "sr"
        service_report_directory = resolve_directory(
            default_report_directory,
            must_exist=False,
            label="service-report directory",
        )
    inputs: _ResolvedInputsBuilder = {
        "package_prefix": package_prefix,
        "build_directory": build_directory,
        "service_report_directory": service_report_directory,
        "fom": resolve_path(arguments.fom, must_exist=True, label="FOM"),
        "schema_valid_fom": resolve_path(
            arguments.schema_valid_fom,
            must_exist=True,
            label="schema-valid FDD",
        ),
        "schema_invalid_fom": resolve_path(
            arguments.schema_invalid_fom,
            must_exist=True,
            label="schema-invalid FDD",
        ),
        "model_fom": resolve_path(
            arguments.model_fom, must_exist=True, label="model FOM"
        ),
        "rate_fom": resolve_path(
            arguments.rate_fom,
            must_exist=True,
            label="attribute relevance rate advisory FOM",
        ),
        "ddm_fom": resolve_path(arguments.ddm_fom, must_exist=True, label="DDM FOM"),
        "multi_attribute_fom": resolve_path(
            arguments.multi_attribute_fom,
            must_exist=True,
            label="multi-attribute FOM",
        ),
        "three_dimensional_fom": resolve_path(
            arguments.three_dimensional_fom,
            must_exist=True,
            label="three-dimensional FOM",
        ),
        "mim_fom": resolve_path(arguments.mim_fom, must_exist=True, label="MIM FOM"),
        "switches_fom": resolve_path(
            arguments.switches_fom,
            must_exist=True,
            label="switch-declaration FOM",
        ),
        "auto_provide_fom": resolve_path(
            arguments.auto_provide_fom,
            must_exist=True,
            label="Auto Provide FOM",
        ),
        "data_type_merge_consumer_fom": resolve_path(
            arguments.data_type_merge_consumer_fom,
            must_exist=True,
            label="data-type merge consumer FOM",
        ),
        "data_type_merge_provider_fom": resolve_path(
            arguments.data_type_merge_provider_fom,
            must_exist=True,
            label="data-type merge provider FOM",
        ),
        "data_type_merge_conflicting_provider_fom": resolve_path(
            arguments.data_type_merge_conflicting_provider_fom,
            must_exist=True,
            label="data-type merge conflicting provider FOM",
        ),
        "variant_alternative_base_fom": resolve_path(
            arguments.variant_alternative_base_fom,
            must_exist=True,
            label="variant-alternative base FOM",
        ),
        "variant_alternative_disjoint_fom": resolve_path(
            arguments.variant_alternative_disjoint_fom,
            must_exist=True,
            label="variant-alternative disjoint FOM",
        ),
        "variant_alternative_overlap_fom": resolve_path(
            arguments.variant_alternative_overlap_fom,
            must_exist=True,
            label="variant-alternative overlap FOM",
        ),
        "interaction_parameter_base_fom": resolve_path(
            arguments.interaction_parameter_base_fom,
            must_exist=True,
            label="interaction-parameter base FOM",
        ),
        "interaction_parameter_disjoint_fom": resolve_path(
            arguments.interaction_parameter_disjoint_fom,
            must_exist=True,
            label="interaction-parameter disjoint FOM",
        ),
        "interaction_parameter_conflict_fom": resolve_path(
            arguments.interaction_parameter_conflict_fom,
            must_exist=True,
            label="interaction-parameter conflict FOM",
        ),
        "object_attribute_base_fom": resolve_path(
            arguments.object_attribute_base_fom,
            must_exist=True,
            label="object-attribute base FOM",
        ),
        "object_attribute_disjoint_fom": resolve_path(
            arguments.object_attribute_disjoint_fom,
            must_exist=True,
            label="object-attribute disjoint FOM",
        ),
        "object_attribute_conflict_fom": resolve_path(
            arguments.object_attribute_conflict_fom,
            must_exist=True,
            label="object-attribute conflict FOM",
        ),
        "known_class_fom": resolve_path(
            arguments.known_class_fom,
            must_exist=True,
            label="known-class advisory FOM",
        ),
        "known_class_disabled_fom": resolve_path(
            arguments.known_class_disabled_fom,
            must_exist=True,
            label="known-class-disabled advisory FOM",
        ),
        "ownership_extension_fom": resolve_path(
            arguments.ownership_extension_fom,
            must_exist=True,
            label="ownership post-join extension FOM",
        ),
    }
    ddm_dimensions = arguments.ddm_dimension or ["TckDimensionX", "TckDimensionY"]
    three_dimensions = arguments.three_dimensional_dimension or [
        "TckDimensionX",
        "TckDimensionY",
        "TckDimensionZ",
    ]
    if len(ddm_dimensions) < 2:
        raise ValueError("at least two --ddm-dimension values are required")
    if len(three_dimensions) < 3:
        raise ValueError(
            "at least three --three-dimensional-dimension values are required"
        )
    inputs["ddm_dimensions"] = ddm_dimensions
    inputs["three_dimensions"] = three_dimensions
    inputs["additional_fom"] = path_list(
        arguments.additional_fom,
        (FOM_ROOT / "fom-extension-tck.xml",),
        "additional FOM",
    )
    inputs["invalid_fom"] = path_list(
        arguments.invalid_fom,
        DEFAULT_INVALID_FOM,
        "invalid FOM",
    )
    inputs["standard_invalid_fom"] = path_list(
        arguments.standard_invalid_fom,
        DEFAULT_STANDARD_INVALID_FOM,
        "standard-invalid FOM",
    )
    scenario_fom_bindings = arguments.scenario_fom
    if scenario_fom_bindings is None:
        scenario_fom_bindings = [
            "delay-subscription-evaluation="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/delay-subscription-evaluation-tck.xml"
                )
            ),
            "transport-order-fdd-default="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transport-default-best-effort-tck.xml"
                )
            ),
            "fqr-undefined-galt-nrg-disabled="
            + str(default_path("packages/hla-rti-cpp-tck/fom/p0-tck.xml")),
            "fqr-undefined-galt-nrg-enabled="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/nrg-interaction-tck.xml"
                )
            ),
            "nmr-undefined-galt-nrg-disabled="
            + str(default_path("packages/hla-rti-cpp-tck/fom/p0-tck.xml")),
            "nmr-undefined-galt-nrg-enabled="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/nrg-interaction-tck.xml"
                )
            ),
            "nmra-undefined-galt-nrg-disabled="
            + str(default_path("packages/hla-rti-cpp-tck/fom/p0-tck.xml")),
            "nmra-undefined-galt-nrg-enabled="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/nrg-interaction-tck.xml"
                )
            ),
            "tara-undefined-galt-nrg-disabled="
            + str(default_path("packages/hla-rti-cpp-tck/fom/p0-tck.xml")),
            "tara-undefined-galt-nrg-enabled="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/nrg-interaction-tck.xml"
                )
            ),
            "restore-pending-time-advance="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/non-regulated-grant-enabled.xml"
                )
            ),
            "restore-pending-flush-queue-request="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/non-regulated-grant-enabled.xml"
                )
            ),
            "nrg-regulator-release="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/non-regulated-grant-enabled.xml"
                )
            ),
            "federation-supplied-custom-tradt="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/time-representation-custom-tradt-tck.xml"
                )
            ),
            "support-switch-getter-lifecycle="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/support-switch-getter-lifecycle-tck.xml"
                )
            ),
            "empty-domain-tables="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/fom-empty-domain-content-tck.xml"
                )
            ),
            "additional-join-duplicate="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/fom-additional-duplicate-tck.xml"
                )
            ),
            "additional-join-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/fom-additional-order-conflict-tck.xml"
                )
            ),
            "additional-join-interaction-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/fom-additional-interaction-order-conflict-tck.xml"
                )
            ),
            "additional-join-transport-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/fom-additional-transportation-conflict-tck.xml"
                )
            ),
            "fom-handle-uniqueness="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/fom-handle-uniqueness-tck.xml"
                )
            ),
            "fom-root-classes-omitted="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/fom-root-classes-omitted-tck.xml"
                )
            ),
            "object-class-semantics-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/object-class-semantics-conflict-tck.xml"
                )
            ),
            "object-attribute-transportation-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/object-attribute-transportation-conflict-tck.xml"
                )
            ),
            "mom-table-attribute-transportation-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/mom-table-attribute-transportation-conflict-tck.xml"
                )
            ),
            "mom-category-c-interaction="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/mom-category-c-interaction-tck.xml"
                )
            ),
            "object-attribute-order-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/object-attribute-order-conflict-tck.xml"
                )
            ),
            "interaction-transportation-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/interaction-transportation-conflict-tck.xml"
                )
            ),
            "interaction-order-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/interaction-order-conflict-tck.xml"
                )
            ),
            "interaction-order-invalid-value="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/interaction-order-invalid-value-tck.xml"
                )
            ),
            "attribute-fdd-preferred-order-default="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-fdd-preferred-order-tck.xml"
                )
            ),
            "directed-interaction-subscription-accumulation="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/directed-interaction-subscription-accumulation-tck.xml"
                )
            ),
            "timestamped-update-before-delete="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-fdd-preferred-order-tck.xml"
                )
            ),
            "matching-data-types-first="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/matching-data-types-first-tck.xml"
                )
            ),
            "matching-data-types-second="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/matching-data-types-second-tck.xml"
                )
            ),
            "object-dimension-merge-first="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/object-dimension-merge-first-tck.xml"
                )
            ),
            "object-dimension-merge-second="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/object-dimension-merge-second-tck.xml"
                )
            ),
            "interaction-dimension-merge-first="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/interaction-dimension-merge-first-tck.xml"
                )
            ),
            "interaction-dimension-merge-second="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/interaction-dimension-merge-second-tck.xml"
                )
            ),
            "ddm-region-realization-default-range="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/ddm-region-realization-default-range-tck.xml"
                )
            ),
            "ddm-region-realization-excluded-dimensions="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/ddm-region-realization-excluded-dimensions-tck.xml"
                )
            ),
            "named-variant-alternative-first="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/named-variant-alternative-first-tck.xml"
                )
            ),
            "named-variant-alternative-second="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/named-variant-alternative-second-tck.xml"
                )
            ),
            "extendable-hlaother-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/named-variant-alternative-first-tck.xml"
                )
            ),
            "extendable-hlaother-invalid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/extendable-variant-hlaother-tck.xml"
                )
            ),
            "enumerated-value-collision-first="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/enumerated-value-collision-first-tck.xml"
                )
            ),
            "enumerated-value-collision-second="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/enumerated-value-collision-second-tck.xml"
                )
            ),
            "enumerated-value-merge-first="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/enumerated-value-merge-first-tck.xml"
                )
            ),
            "enumerated-value-merge-second="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/enumerated-value-merge-second-tck.xml"
                )
            ),
            "nonextendable-variant-first="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/nonextendable-variant-first-tck.xml"
                )
            ),
            "nonextendable-variant-second="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/nonextendable-variant-second-tck.xml"
                )
            ),
            "array-cardinality-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/valid-array-cardinality-forms-tck.xml"
                )
            ),
            "array-cardinality-reversed-range="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/invalid-array-cardinality-tck.xml"
                )
            ),
            "array-cardinality-fixed-encoding-mismatch="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/invalid-fixed-array-encoding-tck.xml"
                )
            ),
            "array-cardinality-variable-encoding-mismatch="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/invalid-variable-array-encoding-tck.xml"
                )
            ),
            "time-representation-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/time-representation-valid-tck.xml"
                )
            ),
            "time-representation-valid-float64="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/time-representation-float64-tck.xml"
                )
            ),
            "default-logical-time="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/default-logical-time-tck.xml"
                )
            ),
            "time-representation-basic-data="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/time-representation-basic-data-tck.xml"
                )
            ),
            "time-representation-reference-data="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/time-representation-reference-data-tck.xml"
                )
            ),
            "member-data-type-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/member-data-type-valid-tck.xml"
                )
            ),
            "member-data-type-attribute-basic="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/member-data-type-attribute-basic-tck.xml"
                )
            ),
            "member-data-type-parameter-basic="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/member-data-type-parameter-basic-tck.xml"
                )
            ),
            "attribute-na-valid-companions="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-na-valid-companions-tck.xml"
                )
            ),
            "attribute-na-invalid-update-type="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-na-invalid-update-type-tck.xml"
                )
            ),
            "attribute-na-invalid-update-condition="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-na-invalid-update-condition-tck.xml"
                )
            ),
            "attribute-na-invalid-transportation="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-na-invalid-transportation-tck.xml"
                )
            ),
            "attribute-na-omitted-companions="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-na-omitted-companions-tck.xml"
                )
            ),
            "attribute-na-omitted-companions-extension="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-na-omitted-companions-extension-tck.xml"
                )
            ),
            "attribute-dynamic-update-condition-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-dynamic-update-condition-valid-tck.xml"
                )
            ),
            "attribute-conditional-update-condition-na="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-conditional-update-condition-na-tck.xml"
                )
            ),
            "attribute-periodic-update-condition-na="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-periodic-update-condition-na-tck.xml"
                )
            ),
            "attribute-conditional-update-condition-empty="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-conditional-update-condition-empty-tck.xml"
                )
            ),
            "attribute-neither-value-required-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-neither-value-required-valid-tck.xml"
                )
            ),
            "attribute-neither-value-required-true="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/attribute-neither-value-required-true-tck.xml"
                )
            ),
            "root-hierarchy-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/root-hierarchy-valid-tck.xml"
                )
            ),
            "root-hierarchy-invalid-object="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/root-hierarchy-invalid-object-tck.xml"
                )
            ),
            "root-hierarchy-invalid-interaction="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/root-hierarchy-invalid-interaction-tck.xml"
                )
            ),
            "tag-data-type-category-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/tag-data-type-category-valid-tck.xml"
                )
            ),
            "tag-data-type-basic-user="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/tag-data-type-basic-user-tck.xml"
                )
            ),
            "tag-data-type-basic-synchronization="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/tag-data-type-basic-synchronization-tck.xml"
                )
            ),
            "tag-synchronization-capability-register="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/tag-synchronization-capability-register-tck.xml"
                )
            ),
            "inherited-member-names-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/inherited-member-names-valid-tck.xml"
                )
            ),
            "inherited-attribute-duplicate="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/inherited-attribute-duplicate-tck.xml"
                )
            ),
            "inherited-parameter-duplicate="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/inherited-parameter-duplicate-tck.xml"
                )
            ),
            "equivalent-class-base="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/equivalent-class-base-tck.xml"
                )
            ),
            "equivalent-class-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/equivalent-class-conflict-tck.xml"
                )
            ),
            "reference-class-consumer="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/reference-class-consumer-tck.xml"
                )
            ),
            "reference-class-provider="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/reference-class-provider-tck.xml"
                )
            ),
            "reference-class-unresolved="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/reference-class-unresolved-tck.xml"
                )
            ),
            "reference-data-type-invalid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/reference-data-type-invalid-name-tck.xml"
                )
            ),
            "reference-data-type-valid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/reference-data-type-valid-name-tck.xml"
                )
            ),
            "simple-data-type-valid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/simple-data-type-valid-name-tck.xml"
                )
            ),
            "simple-data-type-invalid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/simple-data-type-invalid-name-tck.xml"
                )
            ),
            "enumerated-data-type-valid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/enumerated-data-type-valid-name-tck.xml"
                )
            ),
            "enumerated-data-type-invalid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/enumerated-data-type-invalid-name-tck.xml"
                )
            ),
            "enumerator-valid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/enumerator-valid-name-tck.xml"
                )
            ),
            "enumerator-invalid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/enumerator-invalid-name-tck.xml"
                )
            ),
            "array-data-type-valid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/array-data-type-valid-name-tck.xml"
                )
            ),
            "array-data-type-invalid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/array-data-type-invalid-name-tck.xml"
                )
            ),
            "enumerated-representation-omitted="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/enumerated-representation-omitted-tck.xml"
                )
            ),
            "enumerated-representation-nonbasic="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/enumerated-representation-nonbasic-tck.xml"
                )
            ),
            "array-element-valid="
            + str(
                default_path("packages/hla-rti-cpp-tck/fom/array-element-valid-tck.xml")
            ),
            "array-element-omitted="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/array-element-omitted-tck.xml"
                )
            ),
            "array-element-basic="
            + str(
                default_path("packages/hla-rti-cpp-tck/fom/array-element-basic-tck.xml")
            ),
            "array-element-invalid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/array-element-invalid-name-tck.xml"
                )
            ),
            "array-element-type-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/array-element-type-valid-tck.xml"
                )
            ),
            "array-element-type-invalid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/array-element-type-invalid-tck.xml"
                )
            ),
            "record-member-valid="
            + str(
                default_path("packages/hla-rti-cpp-tck/fom/record-member-valid-tck.xml")
            ),
            "record-member-encoding-mismatch="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/record-member-encoding-mismatch-tck.xml"
                )
            ),
            "record-member-field-types="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/record-member-field-types-tck.xml"
                )
            ),
            "record-member-omitted="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/record-member-omitted-tck.xml"
                )
            ),
            "record-member-basic-field="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/record-member-basic-field-tck.xml"
                )
            ),
            "record-member-basic-alternative="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/record-member-basic-alternative-tck.xml"
                )
            ),
            "record-member-reserved-hla-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/record-member-reserved-hla-name-tck.xml"
                )
            ),
            "record-member-reserved-na-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/record-member-reserved-na-name-tck.xml"
                )
            ),
            "record-member-reserved-hla-field-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/record-member-reserved-hla-field-name-tck.xml"
                )
            ),
            "record-member-reserved-na-field-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/record-member-reserved-na-field-name-tck.xml"
                )
            ),
            "variant-record-valid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-record-valid-name-tck.xml"
                )
            ),
            "variant-record-invalid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-record-invalid-name-tck.xml"
                )
            ),
            "variant-discriminant-valid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-discriminant-valid-name-tck.xml"
                )
            ),
            "variant-discriminant-invalid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-discriminant-invalid-name-tck.xml"
                )
            ),
            "variant-alternative-valid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-alternative-valid-name-tck.xml"
                )
            ),
            "variant-alternative-invalid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-alternative-invalid-name-tck.xml"
                )
            ),
            "variant-discriminant-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-discriminant-valid-tck.xml"
                )
            ),
            "variant-discriminant-omitted="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-discriminant-omitted-tck.xml"
                )
            ),
            "variant-discriminant-basic="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-discriminant-basic-tck.xml"
                )
            ),
            "variant-discriminant-simple="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-discriminant-simple-tck.xml"
                )
            ),
            "variant-discriminant-na="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-discriminant-na-tck.xml"
                )
            ),
            "variant-alternative-type-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-alternative-type-valid-tck.xml"
                )
            ),
            "variant-alternative-type-invalid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-alternative-type-invalid-tck.xml"
                )
            ),
            "variant-record-encoding-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-record-encoding-valid-tck.xml"
                )
            ),
            "variant-record-encoding-invalid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-record-encoding-invalid-tck.xml"
                )
            ),
            "variant-enumerator-range="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-enumerator-range-tck.xml"
                )
            ),
            "variant-enumerator-hlaother="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-enumerator-hlaother-tck.xml"
                )
            ),
            "variant-enumerator-omitted="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-enumerator-omitted-tck.xml"
                )
            ),
            "variant-enumerator-malformed-range="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-enumerator-malformed-range-tck.xml"
                )
            ),
            "variant-enumerator-composite-hlaother="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-enumerator-composite-hlaother-tck.xml"
                )
            ),
            "variant-member-unknown="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-enumerator-unknown-member-tck.xml"
                )
            ),
            "variant-member-unknown-endpoint="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-enumerator-unknown-endpoint-tck.xml"
                )
            ),
            "variant-member-incomplete="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-enumerator-incomplete-members-tck.xml"
                )
            ),
            "variant-member-later-consumer="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-enumerator-later-consumer-tck.xml"
                )
            ),
            "variant-member-later-provider="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-enumerator-later-provider-tck.xml"
                )
            ),
            "variant-range-order-base="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-range-order-base-tck.xml"
                )
            ),
            "variant-range-order-valid-extension="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-range-order-valid-extension-tck.xml"
                )
            ),
            "variant-range-order-conflict-extension="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-range-order-conflict-extension-tck.xml"
                )
            ),
            "variant-range-other-complement="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/variant-range-other-complement-tck.xml"
                )
            ),
            "reference-attribute-consumer="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/reference-attribute-consumer-tck.xml"
                )
            ),
            "reference-attribute-provider="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/reference-attribute-provider-tck.xml"
                )
            ),
            "reference-attribute-missing="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/reference-attribute-missing-tck.xml"
                )
            ),
            "reference-attribute-mismatched="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/reference-attribute-mismatched-tck.xml"
                )
            ),
            "representation-special="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/representation-special-identifiers-tck.xml"
                )
            ),
            "basic-data-representation-endian-big="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/basic-data-representation-endian-big-tck.xml"
                )
            ),
            "basic-data-representation-endian-little="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/basic-data-representation-endian-little-tck.xml"
                )
            ),
            "representation-missing-simple="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/representation-missing-simple-tck.xml"
                )
            ),
            "representation-missing-enumerated="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/representation-missing-enumerated-tck.xml"
                )
            ),
            "representation-invalid-special="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/invalid-reference-object-name-tck.xml"
                )
            ),
            "representation-invalid-basic="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/representation-invalid-basic-reference-tck.xml"
                )
            ),
            "representation-invalid-basic-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/representation-invalid-basic-name-tck.xml"
                )
            ),
            "representation-invalid-reference-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/representation-invalid-reference-name-tck.xml"
                )
            ),
            "noncompliant-update-rate="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/invalid-zero-update-rate-tck.xml"
                )
            ),
            "noncompliant-module-atomicity="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/noncompliant-module-atomicity-tck.xml"
                )
            ),
            "incomplete-object-class-scaffold="
            + str(default_path(
                "packages/hla-rti-cpp-tck/fom/incomplete-object-class-scaffold-tck.xml"
            )),
            "complete-object-class-scaffold-provider="
            + str(default_path(
                "packages/hla-rti-cpp-tck/fom/complete-object-class-scaffold-provider-tck.xml"
            )),
            "incomplete-interaction-class-scaffold="
            + str(default_path(
                "packages/hla-rti-cpp-tck/fom/incomplete-interaction-class-scaffold-tck.xml"
            )),
            "complete-interaction-class-scaffold-provider="
            + str(default_path(
                "packages/hla-rti-cpp-tck/fom/complete-interaction-class-scaffold-provider-tck.xml"
            )),
            "transportation-reference-consumer="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transportation-reference-consumer-tck.xml"
                )
            ),
            "transportation-reference-provider="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transportation-reference-provider-tck.xml"
                )
            ),
            "transportation-reference-missing="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transportation-reference-missing-tck.xml"
                )
            ),
            "directed-reference-object="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/directed-reference-object-tck.xml"
                )
            ),
            "directed-reference-interaction="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/directed-reference-interaction-tck.xml"
                )
            ),
            "directed-reference-missing="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/directed-reference-missing-tck.xml"
                )
            ),
            "directed-reference-invalid-sharing="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/directed-reference-invalid-sharing-tck.xml"
                )
            ),
            "interaction-parameter-unresolved-data-type="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/interaction-parameter-unresolved-data-type-tck.xml"
                )
            ),
            "dimension-reference-consumer="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-reference-consumer-tck.xml"
                )
            ),
            "dimension-reference-provider="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-reference-provider-tck.xml"
                )
            ),
            "dimension-reference-missing="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-reference-missing-tck.xml"
                )
            ),
            "dimension-duplicate-base="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-duplicate-base-tck.xml"
                )
            ),
            "dimension-duplicate-equal-unique="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-duplicate-equal-unique-tck.xml"
                )
            ),
            "dimension-duplicate-conflicting-upper-bound="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-duplicate-conflicting-upper-bound-tck.xml"
                )
            ),
            "dimension-duplicate-unspecified-upper-bound="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-duplicate-unspecified-upper-bound-tck.xml"
                )
            ),
            "dimension-input-raw-basic="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-input-raw-basic-tck.xml"
                )
            ),
            "dimension-input-na="
            + str(
                default_path("packages/hla-rti-cpp-tck/fom/dimension-input-na-tck.xml")
            ),
            "dimension-input-mixed-na="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-input-mixed-na-tck.xml"
                )
            ),
            "dimension-duplicate-within-module="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-duplicate-within-module-tck.xml"
                )
            ),
            "object-class-name-period="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/object-class-name-period-tck.xml"
                )
            ),
            "object-class-name-reserved-hla="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/object-class-name-reserved-hla-tck.xml"
                )
            ),
            "object-class-name-reserved-na="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/object-class-name-reserved-na-tck.xml"
                )
            ),
            "object-class-name-allowed-punctuation="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/object-class-name-allowed-punctuation-tck.xml"
                )
            ),
            "model-identification-name-valid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/model-identification-name-valid-tck.xml"
                )
            ),
            "model-modification-date-timezone="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/model-modification-date-timezone-tck.xml"
                )
            ),
            "model-modification-date-exact="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/model-modification-date-exact-tck.xml"
                )
            ),
            "update-rate-zero-preflight="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/update-rate-zero-preflight-tck.xml"
                )
            ),
            "update-rate-invalid-name-preflight="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/update-rate-invalid-name-preflight-tck.xml"
                )
            ),
            "update-rate-positive-preflight="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/update-rate-positive-preflight-tck.xml"
                )
            ),
            "dimension-default-range-outside="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-default-range-outside-tck.xml"
                )
            ),
            "dimension-default-range-bounded="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-default-range-bounded-tck.xml"
                )
            ),
            "dimension-input-table-type="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-input-table-type-tck.xml"
                )
            ),
            "dimension-input-description-na-invalid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-input-description-na-invalid-tck.xml"
                )
            ),
            "dimension-input-description-text="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-input-description-text-tck.xml"
                )
            ),
            "dimension-input-description-named-na="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-input-description-named-na-tck.xml"
                )
            ),
            "dimension-input-description-named-text="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-input-table-type-tck.xml"
                )
            ),
            "dimension-table-normalization-empty="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-table-normalization-empty-tck.xml"
                )
            ),
            "dimension-table-input-description-empty="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-table-input-description-empty-tck.xml"
                )
            ),
            "dimension-table-output-semantics-empty="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/dimension-table-output-semantics-empty-tck.xml"
                )
            ),
            "synchronization-duplicate-base="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/synchronization-duplicate-base-tck.xml"
                )
            ),
            "synchronization-duplicate-equal="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/synchronization-duplicate-equal-tck.xml"
                )
            ),
            "synchronization-duplicate-note-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/synchronization-duplicate-note-conflict-tck.xml"
                )
            ),
            "sync-cap-na="
            + str(default_path("packages/hla-rti-cpp-tck/fom/sync-cap-na.xml")),
            "sync-cap-action="
            + str(default_path("packages/hla-rti-cpp-tck/fom/sync-cap-action.xml")),
            "sync-label-invalid="
            + str(default_path("packages/hla-rti-cpp-tck/fom/sync-label-invalid.xml")),
            "transportation-duplicate-base="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transportation-duplicate-base-tck.xml"
                )
            ),
            "transportation-duplicate-equal="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transportation-duplicate-equal-tck.xml"
                )
            ),
            "transportation-description-different="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transportation-description-different-tck.xml"
                )
            ),
            "transportation-duplicate-note-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transportation-duplicate-note-conflict-tck.xml"
                )
            ),
            "transportation-duplicate-reliability-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transportation-duplicate-reliability-conflict-tck.xml"
                )
            ),
            "transportation-table-invalid-name="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transportation-table-invalid-name-tck.xml"
                )
            ),
            "transportation-table-invalid-reliability="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/transportation-table-invalid-reliability-tck.xml"
                )
            ),
            "update-rate-duplicate-base="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/update-rate-duplicate-base-tck.xml"
                )
            ),
            "update-rate-duplicate-equal="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/update-rate-duplicate-equal-tck.xml"
                )
            ),
            "update-rate-duplicate-note-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/update-rate-duplicate-note-conflict-tck.xml"
                )
            ),
            "update-rate-duplicate-rate-conflict="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/update-rate-duplicate-rate-conflict-tck.xml"
                )
            ),
            "update-rate-unique-merge="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/update-rate-unique-merge-tck.xml"
                )
            ),
            "switch-duplicate-disabled="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/switch-duplicate-disabled-tck.xml"
                )
            ),
            "switch-duplicate-equal="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/switch-duplicate-equal-tck.xml"
                )
            ),
            "switch-duplicate-enabled="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/switch-duplicate-enabled-tck.xml"
                )
            ),
            "switch-duplicate-omitted="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/switch-duplicate-omitted-tck.xml"
                )
            ),
            "resign-invalid="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/resign-invalid-tck.xml"
                )
            ),
            "resign-uncond="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/resign-uncond-tck.xml"
                )
            ),
            "resign-delete="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/resign-delete-tck.xml"
                )
            ),
            "resign-cancel="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/resign-cancel-tck.xml"
                )
            ),
            "resign-delete-divest="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/resign-delete-divest-tck.xml"
                )
            ),
            "resign-cancel-delete-divest="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/resign-cancel-delete-divest-tck.xml"
                )
            ),
            "resign-no-action="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/resign-no-action-tck.xml"
                )
            ),
            "advisory-switch-duplicate-disabled="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/advisory-switch-duplicate-disabled-tck.xml"
                )
            ),
            "advisory-switch-duplicate-equal="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/advisory-switch-duplicate-equal-tck.xml"
                )
            ),
            "advisory-switch-duplicate-enabled="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/advisory-switch-duplicate-enabled-tck.xml"
                )
            ),
            "advisory-switch-duplicate-omitted="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/advisory-switch-duplicate-omitted-tck.xml"
                )
            ),
            "service-usage-first="
            + str(
                default_path("packages/hla-rti-cpp-tck/fom/service-usage-first-tck.xml")
            ),
            "service-usage-second="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/service-usage-second-tck.xml"
                )
            ),
            "note-collision-first="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/note-collision-first-tck.xml"
                )
            ),
            "note-collision-second="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/note-collision-second-tck.xml"
                )
            ),
            "service-reporting-initial-omitted="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/service-reporting-initial-omitted-tck.xml"
                )
            ),
            "service-reporting-initial-enabled="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/service-reporting-initial-enabled-tck.xml"
                )
            ),
            "mom-federate-subclass-instance="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/mom-federate-subclass-instance-tck.xml"
                )
            ),
            "mom-federate-added-attribute-same-instance="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/mom-federate-added-attribute-same-instance-tck.xml"
                )
            ),
            "mom-report-added-subclass-not-sent="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/mom-report-added-subclass-tck.xml"
                )
            ),
            "mom-report-service-invocation-extension-parameter="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/service-report-invocation-extension-parameter-tck.xml"
                )
            ),
            "mom-set-switches-extra-parameter="
            + str(
                default_path(
                    "packages/hla-rti-cpp-tck/fom/mom-set-switches-extra-parameter-tck.xml"
                )
            ),
            "official-restaurant-example="
            + str(
                default_path(
                    "third_party/ieee1516.2-2025/resources/examples/RestaurantFOMmodule-2025.xml"
                )
            ),
        ]
    scenario_foms: list[str] = []
    seen_scenario_foms: set[str] = set()
    for binding in scenario_fom_bindings:
        name, separator, file_name = binding.partition("=")
        if not separator or not name or not file_name or name in seen_scenario_foms:
            raise ValueError("--scenario-fom requires a unique NAME=FILE binding")
        seen_scenario_foms.add(name)
        path = resolve_path(file_name, must_exist=True, label=f"scenario FOM {name}")
        scenario_foms.append(f"{name}={path}")
    inputs["scenario_foms"] = scenario_foms
    return cast(ResolvedInputs, inputs)


def cmake_definitions(
    arguments: argparse.Namespace, inputs: ResolvedInputs
) -> list[str]:
    definitions = {
        "CMAKE_BUILD_TYPE": arguments.configuration,
        "BUILD_TESTING": "ON",
        "CMAKE_PREFIX_PATH": inputs["package_prefix"],
        "HLA_RTI_TCK_ADAPTER_FOM": inputs["fom"],
        "HLA_RTI_TCK_ADAPTER_SCHEMA_VALID_FOM": inputs["schema_valid_fom"],
        "HLA_RTI_TCK_ADAPTER_SCHEMA_INVALID_FOM": inputs["schema_invalid_fom"],
        "HLA_RTI_TCK_ADAPTER_MODEL_FOM": inputs["model_fom"],
        "HLA_RTI_TCK_ADAPTER_FOM_CUSTOM_TRANSPORTATION": arguments.fom_custom_transportation,
        "HLA_RTI_TCK_ADAPTER_FOM_ADDITIONAL_TRANSPORTATION": arguments.fom_additional_transportation,
        "HLA_RTI_TCK_ADAPTER_FOM_DIMENSION": arguments.fom_dimension,
        "HLA_RTI_TCK_ADAPTER_FOM_ADDITIONAL_DIMENSION": arguments.fom_additional_dimension,
        "HLA_RTI_TCK_ADAPTER_FOM_ADDITIONAL_DIMENSION_OBJECT_CLASS": arguments.fom_additional_dimension_object_class,
        "HLA_RTI_TCK_ADAPTER_FOM_ADDITIONAL_DIMENSION_ATTRIBUTE": arguments.fom_additional_dimension_attribute,
        "HLA_RTI_TCK_ADAPTER_FOM_ADDITIONAL_UPDATE_RATE": arguments.fom_additional_update_rate,
        "HLA_RTI_TCK_ADAPTER_RATE_FOM": inputs["rate_fom"],
        "HLA_RTI_TCK_ADAPTER_DDM_FOM": inputs["ddm_fom"],
        "HLA_RTI_TCK_ADAPTER_MULTI_ATTRIBUTE_FOM": inputs["multi_attribute_fom"],
        "HLA_RTI_TCK_ADAPTER_THREE_DIMENSIONAL_FOM": inputs["three_dimensional_fom"],
        "HLA_RTI_TCK_ADAPTER_MIM_FOM": inputs["mim_fom"],
        "HLA_RTI_TCK_ADAPTER_SWITCHES_FOM": inputs["switches_fom"],
        "HLA_RTI_TCK_ADAPTER_AUTO_PROVIDE_FOM": inputs["auto_provide_fom"],
        "HLA_RTI_TCK_ADAPTER_DATA_TYPE_MERGE_CONSUMER_FOM": inputs[
            "data_type_merge_consumer_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_DATA_TYPE_MERGE_PROVIDER_FOM": inputs[
            "data_type_merge_provider_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_DATA_TYPE_MERGE_CONFLICTING_PROVIDER_FOM": inputs[
            "data_type_merge_conflicting_provider_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_VARIANT_ALTERNATIVE_BASE_FOM": inputs[
            "variant_alternative_base_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_VARIANT_ALTERNATIVE_DISJOINT_FOM": inputs[
            "variant_alternative_disjoint_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_VARIANT_ALTERNATIVE_OVERLAP_FOM": inputs[
            "variant_alternative_overlap_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_INTERACTION_PARAMETER_BASE_FOM": inputs[
            "interaction_parameter_base_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_INTERACTION_PARAMETER_DISJOINT_FOM": inputs[
            "interaction_parameter_disjoint_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_INTERACTION_PARAMETER_CONFLICT_FOM": inputs[
            "interaction_parameter_conflict_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_OBJECT_ATTRIBUTE_BASE_FOM": inputs[
            "object_attribute_base_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_OBJECT_ATTRIBUTE_DISJOINT_FOM": inputs[
            "object_attribute_disjoint_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_OBJECT_ATTRIBUTE_CONFLICT_FOM": inputs[
            "object_attribute_conflict_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_KNOWN_CLASS_FOM": inputs["known_class_fom"],
        "HLA_RTI_TCK_ADAPTER_KNOWN_CLASS_DISABLED_FOM": inputs[
            "known_class_disabled_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_OWNERSHIP_EXTENSION_FOM": inputs[
            "ownership_extension_fom"
        ],
        "HLA_RTI_TCK_ADAPTER_OWNERSHIP_ADDED_ATTRIBUTE": arguments.ownership_added_attribute,
        "HLA_RTI_TCK_ADAPTER_DDM_DIMENSIONS": ";".join(inputs["ddm_dimensions"]),
        "HLA_RTI_TCK_ADAPTER_THREE_DIMENSIONAL_DIMENSIONS": ";".join(
            inputs["three_dimensions"]
        ),
        "HLA_RTI_TCK_ADAPTER_THREE_DIMENSIONAL_OBJECT_CLASS": arguments.three_dimensional_object_class,
        "HLA_RTI_TCK_ADAPTER_THREE_DIMENSIONAL_ATTRIBUTE": arguments.three_dimensional_attribute,
        "HLA_RTI_TCK_ADAPTER_CUSTOM_REGIONAL_OBJECT_CLASS": arguments.custom_regional_object_class,
        "HLA_RTI_TCK_ADAPTER_CUSTOM_REGIONAL_ATTRIBUTE": arguments.custom_regional_attribute,
        "HLA_RTI_TCK_ADAPTER_CUSTOM_REGIONAL_INTERACTION_CLASS": arguments.custom_regional_interaction_class,
        "HLA_RTI_TCK_ADAPTER_CUSTOM_REGIONAL_PARAMETER": arguments.custom_regional_parameter,
        "HLA_RTI_TCK_ADAPTER_OBJECT_CLASS": arguments.object_class,
        "HLA_RTI_TCK_ADAPTER_ATTRIBUTE": arguments.attribute,
        "HLA_RTI_TCK_ADAPTER_SECONDARY_ATTRIBUTE": arguments.secondary_attribute,
        "HLA_RTI_TCK_ADAPTER_OBJECT_CLASS_THIRD_ATTRIBUTE": arguments.object_class_third_attribute,
        "HLA_RTI_TCK_ADAPTER_AUTO_PROVIDE_OBJECT_CLASS": arguments.auto_provide_object_class,
        "HLA_RTI_TCK_ADAPTER_AUTO_PROVIDE_FIRST": arguments.auto_provide_first,
        "HLA_RTI_TCK_ADAPTER_AUTO_PROVIDE_SECOND": arguments.auto_provide_second,
        "HLA_RTI_TCK_ADAPTER_MULTI_ATTRIBUTE_OBJECT_CLASS": arguments.multi_attribute_object_class,
        "HLA_RTI_TCK_ADAPTER_MULTI_ATTRIBUTE_FIRST": arguments.multi_attribute_first,
        "HLA_RTI_TCK_ADAPTER_MULTI_ATTRIBUTE_SECOND": arguments.multi_attribute_second,
        "HLA_RTI_TCK_ADAPTER_TIMESTAMPED_ATTRIBUTE_PASSEL_OBJECT_CLASS": (
            arguments.timestamped_attribute_passel_object_class
        ),
        "HLA_RTI_TCK_ADAPTER_TIMESTAMPED_ATTRIBUTE_PASSEL_RELIABLE_ATTRIBUTE": (
            arguments.timestamped_attribute_passel_reliable_attribute
        ),
        "HLA_RTI_TCK_ADAPTER_TIMESTAMPED_ATTRIBUTE_PASSEL_BEST_EFFORT_ATTRIBUTE": (
            arguments.timestamped_attribute_passel_best_effort_attribute
        ),
        "HLA_RTI_TCK_ADAPTER_INTERACTION_CLASS": arguments.interaction_class,
        "HLA_RTI_TCK_ADAPTER_PREFERRED_TIMESTAMP_INTERACTION_CLASS": (
            arguments.preferred_timestamp_interaction_class
        ),
        "HLA_RTI_TCK_ADAPTER_PREFERRED_RECEIVE_INTERACTION_CLASS": (
            arguments.preferred_receive_interaction_class
        ),
        "HLA_RTI_TCK_ADAPTER_SECONDARY_DIRECTED_OBJECT_CLASS": (
            arguments.secondary_directed_object_class
        ),
        "HLA_RTI_TCK_ADAPTER_SECONDARY_DIRECTED_INTERACTION_CLASS": (
            arguments.secondary_directed_interaction_class
        ),
        "HLA_RTI_TCK_ADAPTER_PARAMETER": arguments.parameter,
        "HLA_RTI_TCK_ADAPTER_KNOWN_CLASS_OBJECT_CLASS": arguments.known_class_object_class,
        "HLA_RTI_TCK_ADAPTER_KNOWN_CLASS_DERIVED_OBJECT_CLASS": (
            arguments.known_class_derived_object_class
        ),
        "HLA_RTI_TCK_ADAPTER_KNOWN_CLASS_KNOWN_ATTRIBUTE": (
            arguments.known_class_known_attribute
        ),
        "HLA_RTI_TCK_ADAPTER_KNOWN_CLASS_DERIVED_ATTRIBUTE": (
            arguments.known_class_derived_attribute
        ),
        "HLA_RTI_TCK_ADAPTER_ADDITIONAL_FOM_MODULES": join_cmake_list(
            inputs["additional_fom"]
        ),
        "HLA_RTI_TCK_ADAPTER_INVALID_FOM_MODULES": join_cmake_list(
            inputs["invalid_fom"]
        ),
        "HLA_RTI_TCK_ADAPTER_STANDARD_INVALID_FOM_MODULES": join_cmake_list(
            inputs["standard_invalid_fom"]
        ),
        "HLA_RTI_TCK_ADAPTER_CALLBACK_MODEL": arguments.callback_model,
        "HLA_RTI_TCK_ADAPTER_TIMEOUT_MS": str(arguments.timeout_ms),
        "HLA_RTI_TCK_ADAPTER_SCENARIO_SET": arguments.scenario_set,
        "HLA_RTI_TCK_ADAPTER_PROVIDER_ID": arguments.provider_id,
        "HLA_RTI_TCK_ADAPTER_TIME_IMPLEMENTATION": arguments.time_implementation,
        "HLA_RTI_TCK_ADAPTER_UNSUPPORTED_TIME_IMPLEMENTATION": arguments.unsupported_time_implementation,
        "HLA_RTI_TCK_ADAPTER_SERVICE_REPORT_DIRECTORY": inputs[
            "service_report_directory"
        ],
        "HLA_RTI_TCK_ADAPTER_SCENARIO_FILTER": ";".join(arguments.scenario),
    }
    optional = {
        "HLA_RTI_TCK_ADAPTER_RTI_ADDRESS": arguments.rti_address,
        "HLA_RTI_TCK_ADAPTER_CONFIGURATION_NAME": arguments.configuration_name,
        "HLA_RTI_TCK_ADAPTER_ADDITIONAL_SETTINGS": arguments.additional_settings,
        "HLA_RTI_TCK_ADAPTER_CONNECTION_LOSS_MARKER": arguments.connection_loss_marker,
    }
    definitions.update({key: value for key, value in optional.items() if value})
    if arguments.federate_resignation_fixture:
        runtime_directory = Path(inputs["package_prefix"]) / (
            "bin" if os.name == "nt" else "lib"
        )
        if not runtime_directory.is_dir():
            raise ValueError(
                "forced-resignation TCK requires the selected package runtime "
                f"directory: {runtime_directory}"
            )
        definitions["HLA_RTI_TCK_ADAPTER_FEDERATE_RESIGNATION_FIXTURE"] = (
            arguments.federate_resignation_fixture
        )
        definitions["HLA_RTI_TCK_ADAPTER_PROVIDER_BIN"] = str(runtime_directory)
    if arguments.connection_loss_fixture:
        "-UHLA_RTI_TCK_ADAPTER_FEDERATE_RESIGNATION_FIXTURE",
        "-UHLA_RTI_TCK_ADAPTER_PROVIDER_BIN",
        definitions["HLA_RTI_TCK_ADAPTER_EXCLUDED_SCENARIOS"] = ";".join(
            CONNECTION_LOSS_SCENARIOS
        )
        definitions["HLA_RTI_TCK_ADAPTER_CONNECTION_LOSS_SERVER_MANAGED"] = "ON"
    if arguments.connection_loss_server_managed:
        definitions["HLA_RTI_TCK_ADAPTER_CONNECTION_LOSS_SERVER_MANAGED"] = "ON"
    return [f"-D{key}={value}" for key, value in definitions.items()]


def configure(arguments: argparse.Namespace, inputs: ResolvedInputs) -> None:
    build_directory: Path = inputs["build_directory"]
    scenario_fom_cache: Path | None = None
    if arguments.scenario_fom is not None and inputs["scenario_foms"]:
        build_directory.mkdir(parents=True, exist_ok=True)
        scenario_fom_cache = build_directory / "scenario-fom-bindings.cmake"
        scenario_fom_value = ";".join(inputs["scenario_foms"])
        bracket_equals = "="
        while f"]{bracket_equals}]" in scenario_fom_value:
            bracket_equals += "="
        bracket_value = (
            f"[{bracket_equals}[{scenario_fom_value}]{bracket_equals}]"
        )
        scenario_fom_cache.write_text(
            "set(HLA_RTI_TCK_ADAPTER_SCENARIO_FOMS "
            f"{bracket_value} CACHE STRING "
            '"Adapter-supplied scenario FOM bindings" FORCE)\n',
            encoding="utf-8",
        )
    command = [
        arguments.cmake,
        "-S",
        str(ADAPTER),
        "-B",
        str(build_directory),
        # CMAKE_PREFIX_PATH is only a search hint. Drop a previous provider's
        # cached *_DIR so a reused runner cannot configure against a stale RTI.
        "-Uumbra_rti_DIR",
        # Interoperability runs use an ephemeral loopback peer; do not carry
        # that peer's address into the next ordinary TCK configuration.
        "-UHLA_RTI_TCK_ADAPTER_RTI_ADDRESS",
    ]
    if scenario_fom_cache is not None:
        command.extend(["-C", str(scenario_fom_cache)])
    else:
        # The adapter owns its complete built-in fixture set. Clear any prior
        # explicit override so a reused build directory returns to that set.
        command.append("-UHLA_RTI_TCK_ADAPTER_SCENARIO_FOMS")
    if arguments.generator:
        command.extend(["-G", arguments.generator])
        normalized_generator = arguments.generator.casefold()
        if (
            normalized_generator.startswith("ninja")
            or "makefiles" in normalized_generator
        ):
            command.append("-DCMAKE_EXPORT_COMPILE_COMMANDS=ON")
    if arguments.cxx_compiler:
        command.append(f"-DCMAKE_CXX_COMPILER={arguments.cxx_compiler}")
    command.extend(cmake_definitions(arguments, inputs))
    run_command(command, cwd=ROOT)


def verify_configured_package(inputs: ResolvedInputs) -> ConfiguredPackagePaths:
    """Reject a reused CMake cache bound to a different installed package.

    CMAKE_PREFIX_PATH is only a search hint: a cached package ``_DIR`` may
    select another installation. Check the resolved provider configuration and
    API headers before building or treating any run as package evidence.
    """
    build_directory: Path = inputs["build_directory"]
    cache = build_directory / "CMakeCache.txt"
    if not cache.is_file():
        raise ValueError(f"configured CMake cache was not found: {cache}")
    keys = ("umbra_rti_DIR", "HLA_RTI_TCK_API_INCLUDE_DIR")
    values: ConfiguredPackagePaths = {}
    for line in cache.read_text(encoding="utf-8", errors="replace").splitlines():
        name_and_type, separator, value = line.partition("=")
        if not separator:
            continue
        name = name_and_type.partition(":")[0]
        if value and not value.endswith("-NOTFOUND"):
            resolved = Path(value).resolve()
            if name == "umbra_rti_DIR":
                values["umbra_rti_DIR"] = resolved
            elif name == "HLA_RTI_TCK_API_INCLUDE_DIR":
                values["HLA_RTI_TCK_API_INCLUDE_DIR"] = resolved
    prefix: Path = inputs["package_prefix"].resolve()
    actual_paths = (
        values.get("umbra_rti_DIR"),
        values.get("HLA_RTI_TCK_API_INCLUDE_DIR"),
    )
    for key, actual in zip(keys, actual_paths, strict=True):
        if actual is None or not actual.is_dir():
            raise ValueError(
                f"configured {key} is missing or not a directory in {cache}"
            )
        if not actual.is_relative_to(prefix):
            raise ValueError(
                f"configured {key} resolves outside --package-prefix: "
                f"{actual} (requested {prefix}); use a fresh build directory "
                "or clear the stale CMake package cache"
            )
    return values


def build(arguments: argparse.Namespace, inputs: ResolvedInputs) -> None:
    command = [
        arguments.cmake,
        "--build",
        str(inputs["build_directory"]),
        "--config",
        arguments.configuration,
        "--parallel",
        str(arguments.build_parallel),
    ]
    run_command(command, cwd=ROOT)


def ctest_scenario_regex(selected: Sequence[CppTckScenario]) -> str | None:
    """Return an exact CTest-name filter for a selected catalog slice.

    CMake applies the scenario filter while configuring the adapter, but a
    caller may intentionally reuse an existing build with ``--skip-configure``.
    In that case the old CTest matrix can still contain every promoted case;
    constrain the invocation itself so a focused run never silently expands to
    the full label matrix.
    """
    if not selected:
        return None
    slugs = {re.sub(r"[^A-Za-z0-9_]", "_", scenario["id"]) for scenario in selected}
    alternatives = sorted(f"hla_rti_cpp_tck\\.{re.escape(slug)}\\." for slug in slugs)
    return "(" + "|".join(alternatives) + ")"


def ctest_callback_model_exclusion_regex(
    arguments: argparse.Namespace,
    selected: Sequence[CppTckScenario],
) -> str | None:
    if arguments.callback_model != "both":
        return None
    exclusions = []
    for scenario in selected:
        slug = re.sub(r"[^A-Za-z0-9_]", "_", scenario["id"])
        declared_models = set(callback_models_for_scenario(scenario))
        exclusions.extend(
            rf"hla_rti_cpp_tck\.{re.escape(slug)}\.{model}$"
            for model in STANDARD_CALLBACK_MODELS
            if model not in declared_models
        )
    return "(" + "|".join(sorted(exclusions)) + ")" if exclusions else None


def ctest_registered_scenarios(
    arguments: argparse.Namespace,
    selected: Sequence[CppTckScenario],
) -> list[CppTckScenario]:
    """Remove scenarios executed only through an adapter-managed fixture."""
    return [
        scenario
        for scenario in selected
        if not (
            arguments.connection_loss_fixture
            and is_connection_loss_scenario(scenario["id"])
        )
        and not (
            arguments.ownership_service_report_fixture
            and is_ownership_service_report_scenario(scenario["id"])
        )
        and not (
            arguments.message_history_recovery_fixture
            and is_message_history_recovery_scenario(scenario["id"])
        )
        and not (
            arguments.federate_heartbeat_fixture
            and is_federate_process_fixture_scenario(scenario["id"])
        )
    ]


def validate_ctest_junit_no_skips(junit_path: Path) -> None:
    """Reject a successful CTest process that skipped selected TCK cases."""
    try:
        root = ET.parse(junit_path).getroot()
    except ET.ParseError as error:
        raise ValueError(f"CTest produced invalid JUnit XML at {junit_path}: {error}") from error

    def local_name(element: ET.Element) -> str:
        return element.tag.rsplit("}", 1)[-1]

    skipped_names = []
    for testcase in (element for element in root.iter() if local_name(element) == "testcase"):
        status = testcase.attrib.get("status", "").casefold()
        has_skipped_child = any(
            local_name(element) == "skipped" for element in testcase.iter()
        )
        if status in {"notrun", "disabled", "skipped"} or has_skipped_child:
            skipped_names.append(
                testcase.attrib.get("name", "<unnamed test case>")
            )

    skipped_totals = []
    for element in root.iter():
        try:
            skipped_totals.append(int(element.attrib.get("skipped", "0")))
        except ValueError as error:
            raise ValueError(
                f"CTest produced a non-integer skipped count in {junit_path}"
            ) from error
    if skipped_names or any(total > 0 for total in skipped_totals):
        details = ", ".join(skipped_names) if skipped_names else "JUnit skipped count is nonzero"
        raise ValueError(
            f"CTest exited successfully but skipped selected TCK cases: {details}"
        )


def run_ctest(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    selected: Sequence[CppTckScenario],
) -> None:
    command = [
        arguments.ctest,
        "--test-dir",
        str(inputs["build_directory"]),
        "-C",
        arguments.configuration,
        "-L",
        "^portable-cpp-tck$",
    ]
    scenario_regex = ctest_scenario_regex(selected) if arguments.scenario else None
    if scenario_regex:
        command.extend(["-R", scenario_regex])
    callback_model_exclusions = ctest_callback_model_exclusion_regex(
        arguments, selected
    )
    if callback_model_exclusions:
        command.extend(["-E", callback_model_exclusions])
    command.extend(["--parallel", str(arguments.build_parallel)])
    command.append("--no-tests=error")
    command.append("--output-on-failure")
    with tempfile.TemporaryDirectory(prefix="cpp-tck-ctest-") as temporary_directory:
        junit_path = Path(temporary_directory) / "ctest-results.xml"
        command.extend(["--output-junit", str(junit_path)])
        run_command(command, cwd=ROOT, env=direct_run_environment(inputs))
        validate_ctest_junit_no_skips(junit_path)


def find_executable(build_directory: Path, configuration: str) -> Path:
    names = ("hla_rti_cpp_tck.exe", "hla_rti_cpp_tck")
    preferred_roots = (
        build_directory / "portable-tck" / configuration,
        build_directory / "portable-tck",
        build_directory / configuration,
        build_directory,
    )
    for root in preferred_roots:
        for name in names:
            candidate = root / name
            if candidate.is_file():
                return candidate.resolve()
    candidates = sorted(
        candidate
        for name in names
        for candidate in build_directory.rglob(name)
        if candidate.is_file()
    )
    if candidates:
        return candidates[0].resolve()
    raise ValueError(
        "portable TCK executable was not found under "
        f"{build_directory}; configure/build the adapter first"
    )


def select_scenarios(
    arguments: argparse.Namespace, catalog: CppTckCatalog
) -> list[CppTckScenario]:
    by_id = {scenario["id"]: scenario for scenario in catalog["scenarios"]}
    if arguments.scenario:
        unknown = [
            scenario_id
            for scenario_id in arguments.scenario
            if scenario_id not in by_id
        ]
        if unknown:
            raise ValueError("unknown catalog scenario(s): " + ", ".join(unknown))
        if len(set(arguments.scenario)) != len(arguments.scenario):
            raise ValueError("--scenario values must be unique")
        selected = [by_id[scenario_id] for scenario_id in arguments.scenario]
    else:
        selected = [
            scenario
            for scenario in catalog["scenarios"]
            if scenario["default_status"] != "unsupported"
            and (arguments.scenario_set == "all" or scenario["promotion"] == "promoted")
        ]
    unsupported = [
        scenario["id"]
        for scenario in selected
        if scenario["default_status"] == "unsupported"
    ]
    if unsupported:
        raise ValueError("unsupported catalog scenario(s): " + ", ".join(unsupported))
    if arguments.callback_model != "both":
        incompatible = [
            scenario["id"]
            for scenario in selected
            if arguments.callback_model not in callback_models_for_scenario(scenario)
        ]
        if incompatible:
            raise ValueError(
                "scenario(s) do not declare callback model "
                f"{arguments.callback_model}: " + ", ".join(incompatible)
            )
    return selected


def direct_arguments(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    selected: Sequence[CppTckScenario],
    results: Path | None,
    junit: Path | None,
) -> list[str]:
    command = [
        "--fom",
        str(inputs["fom"]),
        "--schema-valid-fom",
        str(inputs["schema_valid_fom"]),
        "--schema-invalid-fom",
        str(inputs["schema_invalid_fom"]),
        "--model-fom",
        str(inputs["model_fom"]),
        "--fom-custom-transportation",
        arguments.fom_custom_transportation,
        "--fom-additional-transportation",
        arguments.fom_additional_transportation,
        "--fom-dimension",
        arguments.fom_dimension,
        "--fom-additional-dimension",
        arguments.fom_additional_dimension,
        "--fom-additional-dimension-object-class",
        arguments.fom_additional_dimension_object_class,
        "--fom-additional-dimension-attribute",
        arguments.fom_additional_dimension_attribute,
        "--rate-fom",
        str(inputs["rate_fom"]),
        "--ddm-fom",
        str(inputs["ddm_fom"]),
        "--multi-attribute-fom",
        str(inputs["multi_attribute_fom"]),
        "--three-dimensional-fom",
        str(inputs["three_dimensional_fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--switches-fom",
        str(inputs["switches_fom"]),
        "--auto-provide-fom",
        str(inputs["auto_provide_fom"]),
        "--data-type-merge-consumer-fom",
        str(inputs["data_type_merge_consumer_fom"]),
        "--data-type-merge-provider-fom",
        str(inputs["data_type_merge_provider_fom"]),
        "--data-type-merge-conflicting-provider-fom",
        str(inputs["data_type_merge_conflicting_provider_fom"]),
        "--variant-alternative-base-fom",
        str(inputs["variant_alternative_base_fom"]),
        "--variant-alternative-disjoint-fom",
        str(inputs["variant_alternative_disjoint_fom"]),
        "--variant-alternative-overlap-fom",
        str(inputs["variant_alternative_overlap_fom"]),
        "--interaction-parameter-base-fom",
        str(inputs["interaction_parameter_base_fom"]),
        "--interaction-parameter-disjoint-fom",
        str(inputs["interaction_parameter_disjoint_fom"]),
        "--interaction-parameter-conflict-fom",
        str(inputs["interaction_parameter_conflict_fom"]),
        "--object-attribute-base-fom",
        str(inputs["object_attribute_base_fom"]),
        "--object-attribute-disjoint-fom",
        str(inputs["object_attribute_disjoint_fom"]),
        "--object-attribute-conflict-fom",
        str(inputs["object_attribute_conflict_fom"]),
        "--known-class-fom",
        str(inputs["known_class_fom"]),
        "--known-class-disabled-fom",
        str(inputs["known_class_disabled_fom"]),
        "--ownership-extension-fom",
        str(inputs["ownership_extension_fom"]),
        "--ownership-added-attribute",
        arguments.ownership_added_attribute,
        "--time-implementation",
        arguments.time_implementation,
        "--unsupported-time-implementation",
        arguments.unsupported_time_implementation,
        "--provider-id",
        arguments.provider_id,
        "--timeout-ms",
        str(arguments.timeout_ms),
        "--callback-model",
        arguments.callback_model,
        "--object-class",
        arguments.object_class,
        "--attribute",
        arguments.attribute,
        "--secondary-attribute",
        arguments.secondary_attribute,
        "--object-class-third-attribute",
        arguments.object_class_third_attribute,
        "--auto-provide-object-class",
        arguments.auto_provide_object_class,
        "--auto-provide-first",
        arguments.auto_provide_first,
        "--auto-provide-second",
        arguments.auto_provide_second,
        "--multi-attribute-object-class",
        arguments.multi_attribute_object_class,
        "--multi-attribute-first",
        arguments.multi_attribute_first,
        "--multi-attribute-second",
        arguments.multi_attribute_second,
        "--timestamped-attribute-passel-object-class",
        arguments.timestamped_attribute_passel_object_class,
        "--timestamped-attribute-passel-reliable-attribute",
        arguments.timestamped_attribute_passel_reliable_attribute,
        "--timestamped-attribute-passel-best-effort-attribute",
        arguments.timestamped_attribute_passel_best_effort_attribute,
        "--rate-object-class",
        arguments.rate_object_class,
        "--rate-reliable-attribute",
        arguments.rate_reliable_attribute,
        "--rate-best-effort-attribute",
        arguments.rate_best_effort_attribute,
        "--rate-designator",
        arguments.rate_designator,
        "--fom-update-rate",
        arguments.fom_update_rate,
        "--fom-additional-update-rate",
        arguments.fom_additional_update_rate,
        "--three-dimensional-object-class",
        arguments.three_dimensional_object_class,
        "--three-dimensional-attribute",
        arguments.three_dimensional_attribute,
        "--custom-regional-object-class",
        arguments.custom_regional_object_class,
        "--custom-regional-attribute",
        arguments.custom_regional_attribute,
        "--custom-regional-interaction-class",
        arguments.custom_regional_interaction_class,
        "--custom-regional-parameter",
        arguments.custom_regional_parameter,
        "--interaction-class",
        arguments.interaction_class,
        "--preferred-timestamp-interaction-class",
        arguments.preferred_timestamp_interaction_class,
        "--preferred-receive-interaction-class",
        arguments.preferred_receive_interaction_class,
        "--secondary-directed-object-class",
        arguments.secondary_directed_object_class,
        "--secondary-directed-interaction-class",
        arguments.secondary_directed_interaction_class,
        "--secondary-directed-interaction-parameter",
        arguments.secondary_directed_interaction_parameter,
        "--parameter",
        arguments.parameter,
        "--known-class-object-class",
        arguments.known_class_object_class,
        "--known-class-derived-object-class",
        arguments.known_class_derived_object_class,
        "--known-class-known-attribute",
        arguments.known_class_known_attribute,
        "--known-class-derived-attribute",
        arguments.known_class_derived_attribute,
        "--federation-prefix",
        arguments.federation_prefix,
        "--owner-name",
        arguments.owner_name,
        "--member-name",
        arguments.member_name,
        "--federate-type",
        arguments.federate_type,
    ]
    for flag, value in (
        ("--rti-address", arguments.rti_address),
        ("--configuration-name", arguments.configuration_name),
        ("--owner-configuration-name", arguments.owner_configuration_name),
        ("--member-configuration-name", arguments.member_configuration_name),
        ("--additional-settings", arguments.additional_settings),
        ("--federation-name", arguments.federation_name),
    ):
        if value:
            command.extend([flag, value])
    for path in inputs["additional_fom"]:
        command.extend(["--additional-fom", str(path)])
    for binding in inputs["scenario_foms"]:
        command.extend(["--scenario-fom", binding])
    for dimension in inputs["ddm_dimensions"]:
        command.extend(["--ddm-dimension", dimension])
    for dimension in inputs["three_dimensions"]:
        command.extend(["--three-dimensional-dimension", dimension])
    for path in inputs["invalid_fom"]:
        command.extend(["--invalid-fom", str(path)])
    for path in inputs["standard_invalid_fom"]:
        command.extend(["--standard-invalid-fom", str(path)])
    for scenario in selected:
        command.extend(["--scenario", scenario["runner_id"]])
    command.extend(
        ["--service-report-directory", str(inputs["service_report_directory"])]
    )
    if arguments.connection_loss_marker:
        command.extend(["--connection-loss-marker", arguments.connection_loss_marker])
    if arguments.connection_loss_server_managed:
        command.append("--connection-loss-server-managed")
    if results is not None:
        command.extend(["--results", str(results)])
    if junit is not None:
        command.extend(["--junit", str(junit)])
    return command


def direct_scenario_chunks(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    selected: Sequence[CppTckScenario],
    results: Path | None,
    junit: Path | None,
) -> list[list[CppTckScenario]]:
    """Partition a direct run when its child-process command line is large."""
    if not selected:
        return []
    full_command = [str(executable)] + direct_arguments(
        arguments,
        inputs,
        selected,
        results,
        junit,
    )
    if command_length(full_command) <= DIRECT_COMMAND_LENGTH_LIMIT:
        return [selected]

    chunks: list[list[CppTckScenario]] = []
    current: list[CppTckScenario] = []
    for scenario in selected:
        candidate = current + [scenario]
        candidate_command = [str(executable)] + direct_arguments(
            arguments,
            inputs,
            candidate,
            results,
            junit,
        )
        if current and command_length(candidate_command) > DIRECT_COMMAND_LENGTH_LIMIT:
            chunks.append(current)
            current = [scenario]
            candidate_command = [str(executable)] + direct_arguments(
                arguments,
                inputs,
                current,
                results,
                junit,
            )
        else:
            current = candidate
        if command_length(candidate_command) > DIRECT_COMMAND_LENGTH_LIMIT:
            raise ValueError(
                "a single C++ TCK scenario command exceeds the direct "
                f"command-line budget of {DIRECT_COMMAND_LENGTH_LIMIT} bytes"
            )
    if current:
        chunks.append(current)
    return chunks


CONNECTION_LOSS_SCENARIO = "cpp-tck.connection-loss-cleanup"
CONNECTION_LOSS_SCENARIOS = (
    CONNECTION_LOSS_SCENARIO,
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
)
FEDERATE_HEARTBEAT_SCENARIO = "cpp-tck.federate-heartbeat-configuration"
FEDERATE_RECONNECT_TIMEOUT_SCENARIO = "cpp-tck.federate-reconnect-timeout"
FEDERATE_HEARTBEAT_TIMEOUT_RECOVERY_SCENARIO = (
    "cpp-tck.federate-heartbeat-timeout-recovery"
)
FEDERATE_MISSING_RTI_MESSAGE_TIMEOUT_SCENARIO = (
    "cpp-tck.federate-missing-rti-message-timeout-recovers"
)
FEDERATE_IDLE_HEARTBEAT_SCENARIO = (
    "cpp-tck.federate-idle-heartbeat-preserves-session"
)
FEDERATE_SESSION_CARDINALITY_SCENARIO = (
    "cpp-tck.one-transport-connection-per-federate-session"
)
PUBLIC_TRANSPORT_NEW_SESSION_INTEROP_SCENARIO = (
    "cpp-tck.transport-public-new-session-interoperability"
)
FEDERATE_CALLBACK_DIRECTION_SCENARIO = (
    "cpp-tck.callback-controls-object-discovery-transport-direction"
)
FEDERATE_CALLBACK_SERIAL_PROCESSING_SCENARIO = (
    "cpp-tck.evoked-callback-no-concurrency"
)
INVALID_TRANSPORT_SESSION_METADATA_SCENARIO = (
    "cpp-tck.reject-invalid-transport-session-metadata"
)
WEBSOCKET_TRANSPORT_SCENARIO = "cpp-tck.websocket-transport-support"
TLS_ENCRYPTION_ONLY_SCENARIO = "cpp-tck.tls13-encryption-only-mode"
TLS13_TRANSPORT_SUPPORT_SCENARIO = "cpp-tck.tls13-transport-support"
TLS_SERVER_VALIDATION_SCENARIOS = (
    "cpp-tck.tls13-server-certificate-validation",
    "cpp-tck.tls13-server-certificate-validation-rejects-untrusted",
)
TLS_DEFAULT_PORT_SCENARIO = "cpp-tck.tls13-default-port-support"
TLS_ALTERNATE_ADDRESS_PORT_SCENARIO = (
    "cpp-tck.tls13-alternate-address-port-configuration"
)
SECURE_WEBSOCKET_TRANSPORT_SCENARIO = (
    "cpp-tck.secure-websocket-transport-support"
)
TLS_PROCESS_TRANSPORT_SCENARIOS = (
    TLS13_TRANSPORT_SUPPORT_SCENARIO,
    *TLS_SERVER_VALIDATION_SCENARIOS,
    TLS_DEFAULT_PORT_SCENARIO,
    TLS_ALTERNATE_ADDRESS_PORT_SCENARIO,
    SECURE_WEBSOCKET_TRANSPORT_SCENARIO,
)
MESSAGE_HISTORY_RECOVERY_SCENARIOS = (
    "cpp-tck.connection-fault-join-response-replay",
    "cpp-tck.connection-fault-federate-request-replay",
    "cpp-tck.connection-fault-rti-closed-resume-fails",
    "cpp-tck.connection-fault-resume-history-boundary-fails",
    "cpp-tck.connection-fault-registration-response-replay",
    "cpp-tck.connection-fault-create-federation-response-replay",
    "cpp-tck.connection-fault-reservation-response-replay",
    "cpp-tck.connection-fault-delete-object-response-replay",
    "cpp-tck.connection-fault-attribute-update-response-replay",
    "cpp-tck.connection-fault-send-interaction-response-replay",
    "cpp-tck.connection-fault-time-regulation-response-replay",
    "cpp-tck.connection-fault-time-constrained-response-replay",
    "cpp-tck.connection-fault-time-advance-request-response-replay",
    "cpp-tck.connection-fault-time-advance-request-available-response-replay",
    "cpp-tck.connection-fault-next-message-request-response-replay",
    "cpp-tck.connection-fault-next-message-request-available-response-replay",
    "cpp-tck.connection-fault-inactive-session-purge",
)
PUBLIC_HANDLE_DECODING_SCENARIOS = (
    "cpp-tck.public-handle-decoding",
    "cpp-tck.public-handle-decoding-contract",
)
PORTABLE_DISPATCH_EXACT_SCENARIOS = (
    "java-tck.factory-discovery",
    "cpp-tck.rti-ambassador-factory-contract",
    "java-tck.logical-time-factory",
    "cpp-tck.variable-length-data-contract",
    "cpp-tck.logical-time-contract",
    "cpp-tck.federation-supplied-custom-tradt",
    "cpp-tck.logical-time-factory-factory-contract",
    "cpp-tck.logical-time-data-elements-contract",
    "cpp-tck.exception-hierarchy-contract",
    "cpp-tck.enum-contract",
    "cpp-tck.handle-and-collection-contract",
    "cpp-tck.data-element-contract",
    "cpp-tck.basic-data-elements-contract",
    "cpp-tck.basic-data-element-encode-decode-contract",
    "cpp-tck.basic-data-element-value-operations-contract",
    "cpp-tck.complex-data-element-constituent-access",
    "cpp-tck.composite-data-elements-contract",
    "cpp-tck.configuration-and-authorization-contract",
    AUTHORIZER_CONNECT_DECISION_SCENARIO,
    AUTHORIZER_UNRECOGNIZED_CREDENTIALS_SCENARIO,
    AUTHORIZER_DISABLED_CREDENTIALS_SCENARIO,
    AUTHORIZER_FEDERATION_DECISION_SCENARIO,
    AUTHORIZER_DESTROY_DECISION_SCENARIO,
    AUTHORIZER_JOIN_DECISION_SCENARIO,
    AUTHORIZER_NO_CREDENTIALS_SCENARIO,
    AUTHORIZER_RID_CONFIGURATION_SCENARIO,
    AUTHORIZER_SINGLE_SERVICE_SCENARIO,
    "cpp-tck.runtime-identity-contract",
    "cpp-tck.authorizer-factory-factory-contract",
    "cpp-tck.null-federate-ambassador-contract",
    "java-tck.overloads-and-exceptions",
    "cpp-tck.connection-callback-contract",
    "cpp-tck.callback-reentrancy",
    "cpp-tck.callback-reentrancy-contract",
    "java-tck.malformed-inputs",
    "cpp-tck.malformed-inputs-contract",
    "java-tck.federation-membership",
    "cpp-tck.federation-lifecycle-contract",
    FEDERATE_RESIGNED_FORCED_DEPARTURE_SCENARIO,
    "cpp-tck.unnamed-join-overload",
    "cpp-tck.unnamed-join-overload-contract",
    "cpp-tck.federation-list-services",
    "cpp-tck.federation-list-services-contract",
    "cpp-tck.federate-lookup-lifecycle",
    "cpp-tck.federate-lookup-lifecycle-contract",
    "cpp-tck.explicit-mim-creation",
    "cpp-tck.explicit-mim-creation-contract",
    "cpp-tck.federation-mom-current-fdd",
    "cpp-tck.federation-mom-current-fdd-contract",
    "cpp-tck.federation-mom-content-reports",
    "cpp-tck.federation-mom-content-reports-contract",
    "cpp-tck.service-report-order-transportation-lookups",
    "cpp-tck.service-report-order-transportation-lookups-contract",
    "cpp-tck.service-report-order-transportation-lookup-failures",
    "cpp-tck.service-report-order-transportation-lookup-failures-contract",
    "cpp-tck.service-report-federate-object-class-lookups",
    "cpp-tck.service-report-federate-object-class-lookups-contract",
    "cpp-tck.service-report-federate-object-class-lookup-failures",
    "cpp-tck.service-report-federate-object-class-lookup-failures-contract",
    "cpp-tck.service-report-interaction-parameter-lookups",
    "cpp-tck.service-report-interaction-parameter-lookups-contract",
    "cpp-tck.service-report-interaction-parameter-lookup-failures",
    "cpp-tck.service-report-interaction-parameter-lookup-failures-contract",
    "cpp-tck.service-report-interaction",
    "cpp-tck.service-report-interaction-contract",
    "cpp-tck.service-report-next-message-request-available-boundary",
    "cpp-tck.service-report-query-galt-return-value",
    "cpp-tck.service-report-receive-order-interaction",
    "cpp-tck.service-report-receive-order-interaction-contract",
    "cpp-tck.service-report-timestamped-directed-interaction",
    "cpp-tck.service-report-timestamped-directed-interaction-contract",
    "cpp-tck.service-report-object-attribute-update-rate-lookups",
    "cpp-tck.service-report-object-attribute-update-rate-lookups-contract",
    "cpp-tck.service-report-object-attribute-update-rate-lookup-failures",
    "cpp-tck.service-report-object-attribute-update-rate-lookup-failures-contract",
    "cpp-tck.automatic-resign-directive-delete-objects",
    "cpp-tck.automatic-resign-directive-delete-objects-contract",
    "cpp-tck.mom-transportation-type-change-request",
    "cpp-tck.mom-transportation-type-change-request-contract",
    "cpp-tck.joined-federate-mom-registered-object-count",
    "cpp-tck.joined-federate-mom-registered-object-count-contract",
    "cpp-tck.joined-federate-mom-object-instances-that-can-be-deleted-report",
    "cpp-tck.joined-federate-mom-object-instances-that-can-be-deleted-report-contract",
    "cpp-tck.joined-federate-mom-object-instances-updated-report",
    "cpp-tck.joined-federate-mom-object-instances-updated-report-contract",
    "cpp-tck.joined-federate-mom-object-instances-updated-timestamped-report",
    "cpp-tck.joined-federate-mom-object-instances-updated-timestamped-report-contract",
    "cpp-tck.joined-federate-mom-object-instances-updated-multi-class-report",
    "cpp-tck.joined-federate-mom-object-instances-updated-multi-class-report-contract",
    "cpp-tck.joined-federate-mom-object-instances-updated-null-report",
    "cpp-tck.joined-federate-mom-object-instances-updated-null-report-contract",
    "cpp-tck.joined-federate-mom-object-instances-reflected-null-report",
    "cpp-tck.joined-federate-mom-object-instances-reflected-null-report-contract",
    "cpp-tck.joined-federate-mom-object-instances-reflected-report",
    "cpp-tck.joined-federate-mom-object-instances-reflected-report-contract",
    "cpp-tck.joined-federate-mom-object-instances-reflected-timestamped-report",
    "cpp-tck.joined-federate-mom-object-instances-reflected-timestamped-report-contract",
    "cpp-tck.joined-federate-mom-object-instances-reflected-multi-class-report",
    "cpp-tck.joined-federate-mom-object-instances-reflected-multi-class-report-contract",
    "cpp-tck.joined-federate-mom-deletable-object-count",
    "cpp-tck.joined-federate-mom-deletable-object-count-contract",
    "cpp-tck.receive-order-attribute-update",
    "cpp-tck.receive-order-attribute-update-contract",
    "cpp-tck.receive-order-interaction",
    "cpp-tck.receive-order-interaction-contract",
    "cpp-tck.receive-order-object-removal",
    "cpp-tck.receive-order-object-removal-contract",
    "cpp-tck.federation-restore-abort",
    "cpp-tck.federation-restore-abort-contract",
    "cpp-tck.federation-restore-work-item-ownership-assumption",
    "cpp-tck.federation-restore-work-item-ownership-assumption-contract",
    "cpp-tck.pending-negotiated-ownership-package-filesystem-restore",
    "cpp-tck.service-report-file-creation-failure",
    "cpp-tck.service-report-file-connect-failure",
    "cpp-tck.ownership-acquisition-if-available",
    "cpp-tck.ownership-acquisition-if-available-contract",
    "cpp-tck.attribute-ownership-acquisition-cancellation",
    "cpp-tck.attribute-ownership-acquisition-cancellation-contract",
    "cpp-tck.timestamped-directed-interaction-retraction",
    "cpp-tck.timestamped-directed-interaction-retraction-contract",
    "cpp-tck.timestamped-directed-interaction-retraction-fanout",
    "cpp-tck.timestamped-directed-interaction-retraction-fanout-contract",
    "cpp-tck.modify-lookahead",
    "cpp-tck.modify-lookahead-contract",
    "cpp-tck.transportation-type-change",
    "cpp-tck.transportation-type-change-contract",
    "cpp-tck.order-type-change",
    "cpp-tck.order-type-change-contract",
    "cpp-tck.transport-order",
    "cpp-tck.transport-order-contract",
    "java-tck.transport-order",
    "cpp-tck.standard-order-and-transportation-lookups",
    "cpp-tck.standard-order-and-transportation-lookups-contract",
    "java-tck.synchronization",
    "cpp-tck.synchronization-points",
    "cpp-tck.synchronization-point-contract",
    "cpp-tck.unconditional-attribute-ownership-divestiture",
    "cpp-tck.unconditional-attribute-ownership-divestiture-contract",
    "cpp-tck.auto-provide-disabled-discovery-only",
    "cpp-tck.auto-provide-disabled-discovery-only-contract",
    "cpp-tck.auto-provide-disabled-explicit-request",
    "cpp-tck.auto-provide-disabled-explicit-request-contract",
    "cpp-tck.federation-auto-provide-mom-switch",
    "cpp-tck.federation-auto-provide-mom-switch-contract",
    "cpp-tck.federate-service-reporting-mom-switch",
    "cpp-tck.federate-service-reporting-mom-switch-contract",
    "cpp-tck.federate-exception-reporting-mom-switch",
    "cpp-tck.federate-exception-reporting-mom-switch-contract",
    "cpp-tck.federate-exception-report-delivery",
    "cpp-tck.federate-exception-report-delivery-contract",
    "cpp-tck.federate-mom-exception-report-delivery",
    "cpp-tck.federate-mom-exception-report-delivery-contract",
    "cpp-tck.federate-mom-exception-missing-parameter",
    "cpp-tck.federate-mom-exception-missing-parameter-contract",
    "cpp-tck.federation-mom-exception-missing-fom-module-indicator",
    "cpp-tck.federation-mom-exception-missing-fom-module-indicator-contract",
    "cpp-tck.federate-mom-fom-module-content-report",
    "cpp-tck.federate-mom-fom-module-content-report-contract",
    "cpp-tck.federate-mom-object-instance-information",
    "cpp-tck.federate-mom-object-instance-information-contract",
    "cpp-tck.federate-mom-publication-query",
    "cpp-tck.federate-mom-publication-query-contract",
    "cpp-tck.federate-mom-multiple-directed-publication-query",
    "cpp-tck.federate-mom-multiple-directed-publication-query-contract",
    "cpp-tck.federate-mom-multiple-directed-publication-partial-unpublish-query",
    "cpp-tck.federate-mom-multiple-directed-publication-partial-unpublish-query-contract",
    "cpp-tck.federate-mom-exception-report-service-precondition",
    "cpp-tck.federate-mom-exception-report-service-precondition-contract",
    "cpp-tck.federate-send-service-reports-to-file-mom-switch",
    "cpp-tck.federate-send-service-reports-to-file-mom-switch-contract",
    "cpp-tck.federate-automatic-resign-action-mom-switch",
    "cpp-tck.federate-automatic-resign-action-mom-switch-contract",
    "cpp-tck.object-registration-service-boundaries",
    "cpp-tck.object-registration-service-boundaries-contract",
    "cpp-tck.object-deletion-service-boundaries",
    "cpp-tck.object-deletion-service-boundaries-contract",
    "cpp-tck.attribute-update-service-boundaries",
    "cpp-tck.attribute-update-service-boundaries-contract",
    "cpp-tck.interaction-service-boundaries",
    "cpp-tck.interaction-service-boundaries-contract",
    "cpp-tck.attribute-value-request-service-boundaries",
    "cpp-tck.attribute-value-request-service-boundaries-contract",
    "cpp-tck.connection-service-boundaries",
    "cpp-tck.connection-service-boundaries-contract",
    "cpp-tck.ownership-service-boundaries",
    "cpp-tck.ownership-service-boundaries-contract",
    "cpp-tck.custom-transportation-directed-interaction-delivery",
    "cpp-tck.custom-transportation-directed-interaction-delivery-contract",
    "cpp-tck.federation-save-restore-interlocks",
    "cpp-tck.federation-save-restore-interlocks-contract",
    "cpp-tck.allow-relaxed-ddm",
    "cpp-tck.allow-relaxed-ddm-contract",
    "cpp-tck.ownership-transfer-regional-update",
    "cpp-tck.ownership-transfer-regional-update-contract",
)
# portable_tck.cpp routes these families through a dedicated top-level handler;
# keep them out of the ordinary multi-scenario command so that handler does
# not discard the other IDs in that command.
PORTABLE_DISPATCH_PREFIXES = (
    "cpp-tck.delay-subscription-evaluation-",
    "cpp-tck.timed-",
    "cpp-tck.regional-",
    "cpp-tck.timestamped-regional-",
    "cpp-tck.default-region-",
    "cpp-tck.passive-regional-",
    "cpp-tck.multi-region-",
    "cpp-tck.zero-dimensional-",
    "cpp-tck.ownership-transfer-",
)
CUSTOM_TRANSPORTATION_TIMESTAMPED_REGIONAL_INTERACTION_SCENARIOS = (
    "cpp-tck.custom-transportation-timestamped-regional-interaction-delivery",
    "cpp-tck.custom-transportation-timestamped-regional-interaction-delivery-contract",
)
CUSTOM_TRANSPORTATION_ATTRIBUTE_SCENARIOS = (
    "cpp-tck.custom-transportation-attribute-delivery",
    "cpp-tck.custom-transportation-attribute-delivery-contract",
)
CUSTOM_TRANSPORTATION_INTERACTION_SCENARIOS = (
    "cpp-tck.custom-transportation-interaction-delivery",
    "cpp-tck.custom-transportation-interaction-delivery-contract",
)
CUSTOM_TRANSPORTATION_TIMESTAMPED_DELIVERY_SCENARIOS = (
    "cpp-tck.custom-transportation-timestamped-delivery",
    "cpp-tck.custom-transportation-timestamped-delivery-contract",
)
CUSTOM_TRANSPORTATION_TIMESTAMPED_ATTRIBUTE_SCENARIOS = (
    "cpp-tck.custom-transportation-timestamped-attribute-delivery",
    "cpp-tck.custom-transportation-timestamped-attribute-delivery-contract",
)
CUSTOM_TRANSPORTATION_TIMESTAMPED_ATTRIBUTE_ALTERNATE_ADVANCES_SCENARIOS = (
    "cpp-tck.custom-transportation-timestamped-attribute-alternate-advances",
    "cpp-tck.custom-transportation-timestamped-attribute-alternate-advances-contract",
)
CUSTOM_TRANSPORTATION_TIMESTAMPED_INTERACTION_ALTERNATE_ADVANCES_SCENARIOS = (
    "cpp-tck.custom-transportation-timestamped-interaction-alternate-advances",
    "cpp-tck.custom-transportation-timestamped-interaction-alternate-advances-contract",
)
CUSTOM_TRANSPORTATION_TIMESTAMPED_DIRECTED_DELIVERY_SCENARIOS = (
    "cpp-tck.custom-transportation-timestamped-directed-delivery",
    "cpp-tck.custom-transportation-timestamped-directed-delivery-contract",
)
CUSTOM_TRANSPORTATION_TIMESTAMPED_DIRECTED_INTERACTION_ALTERNATE_ADVANCES_SCENARIOS = (
    "cpp-tck.custom-transportation-timestamped-directed-interaction-alternate-advances",
    "cpp-tck.custom-transportation-timestamped-directed-interaction-alternate-advances-contract",
)
CONNECTION_LOSS_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_connection_loss.py"
)
MESSAGE_HISTORY_RECOVERY_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_message_history_recovery.py"
)
FEDERATE_HEARTBEAT_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_federate_heartbeat.py"
)
FEDERATE_HEARTBEAT_TIMEOUT_RECOVERY_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_federate_heartbeat_timeout_recovery.py"
)
FEDERATE_RECONNECT_TIMEOUT_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_federate_reconnect_timeout.py"
)
FEDERATE_MISSING_RTI_MESSAGE_TIMEOUT_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_federate_missing_rti_message_timeout.py"
)
FEDERATE_IDLE_HEARTBEAT_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_federate_idle_heartbeat.py"
)
FEDERATE_SESSION_CARDINALITY_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_transport_session_cardinality.py"
)
INVALID_TRANSPORT_SESSION_METADATA_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_invalid_transport_session_metadata.py"
)
WEBSOCKET_BINARY_FRAMES_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_websocket_binary_frames.py"
)
TLS_ENCRYPTION_ONLY_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_tls_encryption_only.py"
)
TLS_SERVER_VALIDATION_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_tls_server_validation.py"
)
OWNERSHIP_SERVICE_REPORT_SCENARIOS = (
    "cpp-tck.service-report-query-attribute-ownership",
    "cpp-tck.service-report-query-attribute-ownership-contract",
    "cpp-tck.service-report-cancel-attribute-ownership-acquisition",
    "cpp-tck.service-report-cancel-attribute-ownership-acquisition-contract",
    "cpp-tck.service-report-confirm-divestiture",
    "cpp-tck.service-report-confirm-divestiture-contract",
)
OWNERSHIP_SERVICE_REPORT_ADAPTER = (
    ROOT
    / "packages"
    / "hla-rti-cpp-tck"
    / "adapters"
    / "current-process"
    / "run_confirm_divestiture.py"
)


def is_connection_loss_scenario(scenario_id: str) -> bool:
    return scenario_id in CONNECTION_LOSS_SCENARIOS


def is_message_history_recovery_scenario(scenario_id: str) -> bool:
    return scenario_id in MESSAGE_HISTORY_RECOVERY_SCENARIOS


def is_federate_process_fixture_scenario(scenario_id: str) -> bool:
    return scenario_id in {
        FEDERATE_HEARTBEAT_SCENARIO,
        FEDERATE_RECONNECT_TIMEOUT_SCENARIO,
        FEDERATE_HEARTBEAT_TIMEOUT_RECOVERY_SCENARIO,
        FEDERATE_MISSING_RTI_MESSAGE_TIMEOUT_SCENARIO,
        FEDERATE_IDLE_HEARTBEAT_SCENARIO,
        FEDERATE_SESSION_CARDINALITY_SCENARIO,
        PUBLIC_TRANSPORT_NEW_SESSION_INTEROP_SCENARIO,
        FEDERATE_CALLBACK_DIRECTION_SCENARIO,
        INVALID_TRANSPORT_SESSION_METADATA_SCENARIO,
        WEBSOCKET_TRANSPORT_SCENARIO,
        TLS_ENCRYPTION_ONLY_SCENARIO,
        *TLS_PROCESS_TRANSPORT_SCENARIOS,
    }


def is_ownership_service_report_scenario(scenario_id: str) -> bool:
    return scenario_id in OWNERSHIP_SERVICE_REPORT_SCENARIOS


def is_public_handle_decoding_scenario(scenario_id: str) -> bool:
    return scenario_id in PUBLIC_HANDLE_DECODING_SCENARIOS


def is_portable_dispatch_scenario(scenario_id: str) -> bool:
    return scenario_id in PORTABLE_DISPATCH_EXACT_SCENARIOS or any(
        scenario_id.startswith(prefix) for prefix in PORTABLE_DISPATCH_PREFIXES
    )


def is_custom_transportation_timestamped_regional_interaction_scenario(
    scenario_id: str,
) -> bool:
    return (
        scenario_id in CUSTOM_TRANSPORTATION_TIMESTAMPED_REGIONAL_INTERACTION_SCENARIOS
    )


def is_custom_transportation_attribute_scenario(scenario_id: str) -> bool:
    return scenario_id in CUSTOM_TRANSPORTATION_ATTRIBUTE_SCENARIOS


def is_custom_transportation_interaction_scenario(scenario_id: str) -> bool:
    return scenario_id in CUSTOM_TRANSPORTATION_INTERACTION_SCENARIOS


def is_custom_transportation_timestamped_delivery_scenario(scenario_id: str) -> bool:
    return scenario_id in CUSTOM_TRANSPORTATION_TIMESTAMPED_DELIVERY_SCENARIOS


def is_custom_transportation_timestamped_attribute_scenario(scenario_id: str) -> bool:
    return scenario_id in CUSTOM_TRANSPORTATION_TIMESTAMPED_ATTRIBUTE_SCENARIOS


def is_custom_transportation_timestamped_attribute_alternate_advances_scenario(
    scenario_id: str,
) -> bool:
    return (
        scenario_id
        in CUSTOM_TRANSPORTATION_TIMESTAMPED_ATTRIBUTE_ALTERNATE_ADVANCES_SCENARIOS
    )


def is_custom_transportation_timestamped_interaction_alternate_advances_scenario(
    scenario_id: str,
) -> bool:
    return (
        scenario_id
        in CUSTOM_TRANSPORTATION_TIMESTAMPED_INTERACTION_ALTERNATE_ADVANCES_SCENARIOS
    )


def is_custom_transportation_timestamped_directed_delivery_scenario(
    scenario_id: str,
) -> bool:
    return scenario_id in CUSTOM_TRANSPORTATION_TIMESTAMPED_DIRECTED_DELIVERY_SCENARIOS


def is_custom_transportation_timestamped_directed_interaction_alternate_advances_scenario(
    scenario_id: str,
) -> bool:
    return (
        scenario_id
        in CUSTOM_TRANSPORTATION_TIMESTAMPED_DIRECTED_INTERACTION_ALTERNATE_ADVANCES_SCENARIOS
    )


def run_executable_direct(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    selected: Sequence[CppTckScenario],
    results: Path | None,
    junit: Path | None,
) -> None:
    # The portable C++ launcher dispatches by scanning every --scenario value
    # and selecting the first specialized family it recognizes.  Mixing
    # families in one child process therefore drops the other IDs from the
    # evidence without failing the process.  Keep each direct evidence child
    # to one catalog scenario so the merged result is complete and portable.
    if len(selected) <= 1:
        child_arguments = argparse.Namespace(**vars(arguments))
        if selected:
            child_arguments.callback_model = callback_model_argument_for_scenario(
                arguments, selected[0]
            )
        if (
            len(selected) == 1
            and is_portable_dispatch_scenario(selected[0]["id"])
            and (results is not None or junit is not None)
        ):
            run_portable_dispatch_direct(
                child_arguments,
                inputs,
                executable,
                selected[0],
                results,
                junit,
            )
            return
        command = [str(executable)] + direct_arguments(
            child_arguments,
            inputs,
            selected,
            results,
            junit,
        )
        run_command(command, cwd=ROOT, env=direct_run_environment(inputs))
        return

    print(
        f"Direct run split into {len(selected)} child-process scenarios",
        flush=True,
    )
    with tempfile.TemporaryDirectory(
        prefix="cpp-tck-direct-",
        dir=inputs["build_directory"],
    ) as temporary_directory:
        temporary_root = Path(temporary_directory)
        result_parts: list[Path] = []
        junit_parts: list[Path] = []
        failed_scenarios: list[tuple[str, subprocess.CalledProcessError]] = []
        missing_evidence: list[str] = []
        for index, scenario in enumerate(selected):
            child_arguments = argparse.Namespace(**vars(arguments))
            child_arguments.callback_model = callback_model_argument_for_scenario(
                arguments, scenario
            )
            chunk_results = (
                temporary_root / f"chunk-{index}.json" if results is not None else None
            )
            chunk_junit = (
                temporary_root / f"chunk-{index}.xml" if junit is not None else None
            )
            command = [str(executable)] + direct_arguments(
                child_arguments,
                inputs,
                [scenario],
                chunk_results,
                chunk_junit,
            )
            try:
                run_command(command, cwd=ROOT, env=direct_run_environment(inputs))
            except subprocess.CalledProcessError as error:
                failed_scenarios.append((scenario["id"], error))
            if chunk_results is not None and chunk_results.is_file():
                result_parts.append(chunk_results)
            elif chunk_results is not None:
                missing_evidence.append(f"{scenario['id']} (JSON)")
            if chunk_junit is not None and chunk_junit.is_file():
                junit_parts.append(chunk_junit)
            elif chunk_junit is not None:
                missing_evidence.append(f"{scenario['id']} (JUnit)")
        if results is not None and result_parts:
            merge_json_evidence_parts(result_parts, results)
        if junit is not None and junit_parts:
            merge_junit_evidence_parts(junit_parts, junit)

        if failed_scenarios or missing_evidence:
            details = [
                f"{scenario_id} (exit {error.returncode})"
                for scenario_id, error in failed_scenarios
            ]
            if missing_evidence:
                details.append("missing evidence for " + ", ".join(missing_evidence))
            preserved = []
            if results is not None and result_parts:
                preserved.append(f"JSON: {results}")
            if junit is not None and junit_parts:
                preserved.append(f"JUnit: {junit}")
            evidence_note = (
                "; preserved " + " and ".join(preserved)
                if preserved
                else "; no evidence was produced"
            )
            raise ValueError(
                "direct scenario run did not complete cleanly: "
                + "; ".join(details)
                + evidence_note
            )


def run_connection_loss_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    scenario_id: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(CONNECTION_LOSS_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.connection_loss_fixture,
        "--scenario",
        scenario_id,
        "--callback-model",
        arguments.callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-ms",
        str(arguments.timeout_ms),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    optional_arguments = (
        ("--fom-path", arguments.connection_loss_fom),
        ("--mim-fom", str(inputs["mim_fom"])),
        ("--time-implementation", arguments.time_implementation),
        ("--federation-name", arguments.connection_loss_federation_name),
        ("--owner-name", arguments.connection_loss_owner_name),
        ("--member-name", arguments.connection_loss_member_name),
        ("--federate-type", arguments.connection_loss_federate_type),
        (
            "--owner-configuration-name",
            arguments.connection_loss_owner_configuration_name,
        ),
        (
            "--member-configuration-name",
            arguments.connection_loss_member_configuration_name,
        ),
        ("--configuration-name", arguments.connection_loss_configuration_name),
        ("--additional-settings", arguments.connection_loss_additional_settings),
        ("--service-report-directory", str(inputs["service_report_directory"])),
        ("--interaction-class", arguments.connection_loss_interaction_class),
        (
            "--cutoff-interaction-class",
            arguments.connection_loss_cutoff_interaction_class,
        ),
        ("--object-class", arguments.connection_loss_object_class),
        ("--attribute", arguments.connection_loss_attribute),
    )
    for flag, value in optional_arguments:
        if value:
            command.extend([flag, value])
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_connection_loss_check(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    scenario_ids: Sequence[str],
) -> None:
    with tempfile.TemporaryDirectory(
        prefix="cpp-tck-connection-loss-",
        dir=inputs["build_directory"],
    ) as temporary_directory:
        temporary_root = Path(temporary_directory)
        for index, scenario_id in enumerate(scenario_ids):
            run_connection_loss_adapter(
                arguments,
                inputs,
                executable,
                scenario_id,
                temporary_root / f"connection-loss-{index}.json",
                temporary_root / f"connection-loss-{index}.xml",
            )


def run_message_history_recovery_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    scenario_id: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(MESSAGE_HISTORY_RECOVERY_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.message_history_recovery_fixture,
        "--scenario",
        scenario_id,
        "--callback-model",
        arguments.callback_model,
        "--provider-id",
        arguments.provider_id,
        "--fom-path",
        str(inputs["fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--object-class",
        arguments.object_class,
        "--attribute",
        arguments.attribute,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_message_history_recovery_check(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    scenario_ids: Sequence[str],
) -> None:
    with tempfile.TemporaryDirectory(
        prefix="cpp-tck-message-history-recovery-",
        dir=inputs["build_directory"],
    ) as temporary_directory:
        temporary_root = Path(temporary_directory)
        for index, scenario_id in enumerate(scenario_ids):
            run_message_history_recovery_adapter(
                arguments,
                inputs,
                executable,
                scenario_id,
                temporary_root / f"message-history-{index}.json",
                temporary_root / f"message-history-{index}.xml",
            )


def run_federate_heartbeat_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    callback_model: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(FEDERATE_HEARTBEAT_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.federate_heartbeat_fixture,
        "--fom-path",
        str(inputs["fom"]),
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_federate_heartbeat_timeout_recovery_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    callback_model: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(FEDERATE_HEARTBEAT_TIMEOUT_RECOVERY_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.federate_heartbeat_fixture,
        "--fom-path",
        str(inputs["fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_federate_reconnect_timeout_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    callback_model: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(FEDERATE_RECONNECT_TIMEOUT_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.federate_heartbeat_fixture,
        "--fom-path",
        str(inputs["fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_federate_idle_heartbeat_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    callback_model: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(FEDERATE_IDLE_HEARTBEAT_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.federate_heartbeat_fixture,
        "--fom-path",
        str(inputs["fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_transport_session_cardinality_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    callback_model: str,
    results: Path,
    junit: Path,
    scenario_id: str = FEDERATE_SESSION_CARDINALITY_SCENARIO,
    require_call_callback_directions: bool = False,
    require_federate_heartbeat_response_pairing: bool = False,
    require_callback_response_correlation: bool = False,
    expected_connections: int = 2,
    minimum_callback_request_count: int = 1,
    require_serial_callback_request_processing: bool = False,
) -> None:
    command = [
        sys.executable,
        str(FEDERATE_SESSION_CARDINALITY_ADAPTER),
        "--scenario",
        scenario_id,
        "--expected-connections",
        str(expected_connections),
        "--minimum-callback-request-count",
        str(minimum_callback_request_count),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.federate_heartbeat_fixture,
        "--fom-path",
        str(inputs["fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    if require_call_callback_directions:
        command.append("--require-call-callback-directions")
    if require_federate_heartbeat_response_pairing:
        command.append("--require-federate-heartbeat-response-pairing")
    if require_callback_response_correlation:
        command.append("--require-callback-response-correlation")
    if require_serial_callback_request_processing:
        command.append("--require-serial-callback-request-processing")
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_invalid_transport_session_metadata_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    callback_model: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(INVALID_TRANSPORT_SESSION_METADATA_ADAPTER),
        "--tck-executable",
        str(executable),
        "--fom-path",
        str(inputs["fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_websocket_binary_frames_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    callback_model: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(WEBSOCKET_BINARY_FRAMES_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.federate_heartbeat_fixture,
        "--fom-path",
        str(inputs["fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_tls_encryption_only_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    callback_model: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(TLS_ENCRYPTION_ONLY_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.federate_heartbeat_fixture,
        "--fom-path",
        str(inputs["fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_tls_server_validation_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    scenario_id: str,
    callback_model: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(TLS_SERVER_VALIDATION_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.federate_heartbeat_fixture,
        "--fom-path",
        str(inputs["fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--scenario",
        scenario_id,
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_federate_missing_rti_message_timeout_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    callback_model: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(FEDERATE_MISSING_RTI_MESSAGE_TIMEOUT_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.federate_heartbeat_fixture,
        "--fom-path",
        str(inputs["fom"]),
        "--mim-fom",
        str(inputs["mim_fom"]),
        "--time-implementation",
        arguments.time_implementation,
        "--callback-model",
        callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-s",
        str(max(arguments.timeout_ms / 1000.0, 1.0)),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    run_command(command, cwd=ROOT, env=direct_run_environment(inputs))


def run_federate_process_fixture_check(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    scenario_ids: Sequence[str],
) -> None:
    with tempfile.TemporaryDirectory(
        prefix="cpp-tck-federate-heartbeat-",
        dir=inputs["build_directory"],
    ) as temporary_directory:
        temporary_root = Path(temporary_directory)
        models = (
            STANDARD_CALLBACK_MODELS
            if arguments.callback_model == "both"
            else (arguments.callback_model,)
        )
        for index, scenario_id in enumerate(scenario_ids):
            if not is_federate_process_fixture_scenario(scenario_id):
                continue
            scenario_models = (
                ("evoked",)
                if scenario_id == FEDERATE_MISSING_RTI_MESSAGE_TIMEOUT_SCENARIO
                else models
            )
            for model_index, callback_model in enumerate(scenario_models):
                results = temporary_root / f"federate-heartbeat-{index}-{model_index}.json"
                junit = temporary_root / f"federate-heartbeat-{index}-{model_index}.xml"
                if scenario_id == WEBSOCKET_TRANSPORT_SCENARIO:
                    run_websocket_binary_frames_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                    )
                elif scenario_id == TLS_ENCRYPTION_ONLY_SCENARIO:
                    run_tls_encryption_only_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                    )
                elif scenario_id in TLS_PROCESS_TRANSPORT_SCENARIOS:
                    run_tls_server_validation_adapter(
                        arguments,
                        inputs,
                        executable,
                        scenario_id,
                        callback_model,
                        results,
                        junit,
                    )
                elif scenario_id == FEDERATE_SESSION_CARDINALITY_SCENARIO:
                    run_transport_session_cardinality_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                        require_federate_heartbeat_response_pairing=True,
                    )
                elif scenario_id == PUBLIC_TRANSPORT_NEW_SESSION_INTEROP_SCENARIO:
                    run_transport_session_cardinality_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                        scenario_id,
                        expected_connections=1,
                        require_federate_heartbeat_response_pairing=True,
                    )
                elif scenario_id == FEDERATE_CALLBACK_DIRECTION_SCENARIO:
                    run_transport_session_cardinality_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                        scenario_id,
                        True,
                        require_callback_response_correlation=True,
                    )
                elif scenario_id == FEDERATE_CALLBACK_SERIAL_PROCESSING_SCENARIO:
                    run_transport_session_cardinality_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                        scenario_id,
                        require_callback_response_correlation=True,
                        expected_connections=1,
                        minimum_callback_request_count=2,
                        require_serial_callback_request_processing=True,
                    )
                elif scenario_id == INVALID_TRANSPORT_SESSION_METADATA_SCENARIO:
                    run_invalid_transport_session_metadata_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                    )
                elif scenario_id == FEDERATE_IDLE_HEARTBEAT_SCENARIO:
                    run_federate_idle_heartbeat_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                    )
                elif scenario_id == FEDERATE_MISSING_RTI_MESSAGE_TIMEOUT_SCENARIO:
                    run_federate_missing_rti_message_timeout_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                    )
                elif scenario_id == FEDERATE_HEARTBEAT_TIMEOUT_RECOVERY_SCENARIO:
                    run_federate_heartbeat_timeout_recovery_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                    )
                elif scenario_id == FEDERATE_RECONNECT_TIMEOUT_SCENARIO:
                    run_federate_reconnect_timeout_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                    )
                else:
                    run_federate_heartbeat_adapter(
                        arguments,
                        inputs,
                        executable,
                        callback_model,
                        results,
                        junit,
                    )


def run_ownership_service_report_adapter(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    scenario_id: str,
    results: Path,
    junit: Path,
) -> None:
    command = [
        sys.executable,
        str(OWNERSHIP_SERVICE_REPORT_ADAPTER),
        "--tck-executable",
        str(executable),
        "--process-fixture",
        arguments.ownership_service_report_fixture,
        "--scenario",
        scenario_id,
        "--callback-model",
        arguments.callback_model,
        "--provider-id",
        arguments.provider_id,
        "--timeout-ms",
        str(arguments.timeout_ms),
        "--results",
        str(results),
        "--junit",
        str(junit),
    ]
    optional_arguments = (
        ("--fom-path", str(inputs["multi_attribute_fom"])),
        ("--mim-fom", str(inputs["mim_fom"])),
        ("--time-implementation", arguments.time_implementation),
        ("--federation-name", arguments.federation_name),
        ("--owner-name", arguments.owner_name),
        ("--member-name", arguments.member_name),
        ("--federate-type", arguments.federate_type),
        ("--owner-configuration-name", arguments.owner_configuration_name),
        ("--member-configuration-name", arguments.member_configuration_name),
        ("--configuration-name", arguments.configuration_name),
        ("--additional-settings", arguments.additional_settings),
        ("--object-class", arguments.multi_attribute_object_class),
        ("--attribute", arguments.multi_attribute_first),
        ("--secondary-attribute", arguments.multi_attribute_second),
    )
    for flag, value in optional_arguments:
        if value:
            command.extend([flag, value])
    run_command(command, cwd=ROOT)


def run_ownership_service_report_check(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    scenario_ids: Sequence[str],
) -> None:
    with tempfile.TemporaryDirectory(
        prefix="cpp-tck-ownership-service-report-",
        dir=inputs["build_directory"],
    ) as temporary_directory:
        temporary_root = Path(temporary_directory)
        for index, scenario_id in enumerate(scenario_ids):
            run_ownership_service_report_adapter(
                arguments,
                inputs,
                executable,
                scenario_id,
                temporary_root / f"ownership-service-report-{index}.json",
                temporary_root / f"ownership-service-report-{index}.xml",
            )


def merge_json_evidence_parts(parts: Iterable[Path], output: Path) -> None:
    paths = list(parts)
    if not paths:
        raise ValueError("cannot merge empty JSON evidence")
    payload = json.loads(paths[0].read_text(encoding="utf-8"))
    for part in paths[1:]:
        next_payload = json.loads(part.read_text(encoding="utf-8"))
        payload["results"] = list(payload.get("results", [])) + list(
            next_payload.get("results", [])
        )
        payload["callback_model"] = next_payload.get(
            "callback_model", payload.get("callback_model")
        )
        existing_faults = payload.get("transport_fault_evidence")
        next_faults = next_payload.get("transport_fault_evidence")
        if existing_faults is None and isinstance(next_faults, dict):
            payload["transport_fault_evidence"] = dict(next_faults)
        elif isinstance(existing_faults, dict) and isinstance(next_faults, dict):
            conflicts = set(existing_faults).intersection(next_faults)
            if conflicts:
                raise ValueError(
                    "duplicate transport fault evidence for "
                    + ", ".join(sorted(conflicts))
                )
            existing_faults.update(next_faults)
    output.write_text(
        json.dumps(payload, indent=2, sort_keys=True) + "\n",
        encoding="utf-8",
    )


def validate_direct_evidence(
    results: Path,
    selected: Sequence[CppTckScenario],
    callback_model: str,
) -> None:
    payload = json.loads(results.read_text(encoding="utf-8"))
    expected = {
        (scenario["id"], model)
        for scenario in selected
        for model in callback_models_for_run(callback_model, scenario)
    }
    observed = {
        (result.get("id"), result.get("callback_model"))
        for result in payload.get("results", [])
    }
    missing = sorted(expected - observed)
    if missing:
        preview = ", ".join(
            f"{scenario_id}/{model}" for scenario_id, model in missing[:12]
        )
        suffix = "" if len(missing) <= 12 else f" (+{len(missing) - 12} more)"
        raise ValueError(
            "direct evidence is missing selected scenario/callback results: "
            + preview
            + suffix
        )


def annotate_cpp_api_evidence(
    results: Path,
    selected: Sequence[CppTckScenario],
) -> None:
    """Identify the implemented API and catalog method mappings in TCK evidence.

    The per-scenario methods come from the scenario catalog. They describe the
    intended API mapping; they are not a dynamic trace of methods called.
    """
    payload = json.loads(results.read_text(encoding="utf-8"))
    if not isinstance(payload, dict):
        raise TypeError("direct C++ TCK evidence must be a JSON object")
    payload["standard"] = CPP_TCK_STANDARD
    payload["api_language"] = CPP_API_LANGUAGE
    payload["api_profile"] = CPP_API_PROFILE
    payload["scenario_api_methods"] = {
        scenario["runner_id"]: list(scenario["api_methods"])
        for scenario in selected
    }
    payload["scenario_api_methods_source"] = CPP_API_METHOD_MAPPING_SOURCE
    results.write_text(
        json.dumps(payload, indent=2, sort_keys=True) + "\n",
        encoding="utf-8",
    )


def callback_models_for_run(
    requested_callback_model: str,
    scenario: CppTckScenario,
) -> tuple[str, ...]:
    requested = (
        STANDARD_CALLBACK_MODELS
        if requested_callback_model == "both"
        else (requested_callback_model,)
    )
    declared = callback_models_for_scenario(scenario)
    return tuple(model for model in requested if model in declared)


def callback_model_argument_for_scenario(
    arguments: argparse.Namespace,
    scenario: CppTckScenario,
) -> str:
    models = callback_models_for_run(arguments.callback_model, scenario)
    if not models:
        raise ValueError(
            f"{scenario['id']} has no evidence lane for callback model "
            f"{arguments.callback_model}"
        )
    return "both" if models == STANDARD_CALLBACK_MODELS else models[0]


def runtime_library_search_variable() -> str:
    if os.name == "nt":
        return "PATH"
    if sys.platform == "darwin":
        return "DYLD_LIBRARY_PATH"
    return "LD_LIBRARY_PATH"


def prepend_runtime_library_directory(
    environment: MutableMapping[str, str], directory: Path
) -> None:
    variable = runtime_library_search_variable()
    existing = environment.get(variable)
    environment[variable] = os.pathsep.join(
        [str(directory), *([existing] if existing else [])]
    )


def direct_run_environment(
    inputs: ResolvedInputs,
    *,
    base_environment: Mapping[str, str] | None = None,
) -> MutableMapping[str, str]:
    """Add the selected package's runtime directory for direct child runs.

    CTest receives this path from the package adapter's test properties. The
    direct-evidence subprocess must receive the equivalent DLL/shared-library
    search path when it bypasses CTest.
    """
    environment: MutableMapping[str, str] = dict(
        os.environ if base_environment is None else base_environment
    )
    runtime_directory = Path(inputs["package_prefix"]) / (
        "bin" if os.name == "nt" else "lib"
    )
    prepend_runtime_library_directory(environment, runtime_directory)
    return environment


def custom_authorizer_provider_library(
    build_directory: Path,
    configuration: str,
) -> Path:
    """Read the CMake-generated custom-authorizer plugin target path."""
    manifest = (
        build_directory
        / f"portable-tck-authorizer-provider-{configuration}.txt"
    )
    if not manifest.is_file():
        raise ValueError(
            "custom-authorizer TCK provider path manifest is missing; "
            "configure the shared current-package adapter first: "
            f"{manifest}"
        )
    library = Path(manifest.read_text(encoding="utf-8").strip())
    if not library.is_file():
        raise ValueError(
            "custom-authorizer TCK provider has not been built: "
            f"{library}"
        )
    return library


def custom_fedtime_provider_library(
    build_directory: Path,
    configuration: str,
) -> Path:
    """Read the CMake-generated custom-federation-time provider path."""
    manifest = build_directory / f"portable-tck-fedtime-provider-{configuration}.txt"
    if not manifest.is_file():
        raise ValueError(
            "custom-federation-time TCK provider path manifest is missing; "
            "configure the shared current-package adapter first: "
            f"{manifest}"
        )
    library = Path(manifest.read_text(encoding="utf-8").strip())
    if not library.is_file():
        raise ValueError(
            "custom-federation-time TCK provider has not been built: "
            f"{library}"
        )
    return library


def run_portable_dispatch_direct(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    executable: Path,
    scenario: CppTckScenario,
    results: Path | None,
    junit: Path | None,
) -> None:
    """Capture portable-dispatch evidence from its checked success line.

    These C++ scenarios do not implement the result-file switches used by the
    specialized Python adapters. Their evidence is the child process exiting
    successfully and printing the exact scenario/callback success marker.
    """
    callback_models = (
        ("evoked", "immediate")
        if arguments.callback_model == "both"
        else (arguments.callback_model,)
    )
    child_environment = direct_run_environment(inputs)
    if scenario["id"] == "cpp-tck.federation-supplied-custom-tradt":
        provider_library = custom_fedtime_provider_library(
            inputs["build_directory"],
            arguments.configuration,
        )
        child_environment["UMBRA_FEDTIME_PROVIDER_LIBRARY"] = str(
            provider_library
        )
        prepend_runtime_library_directory(child_environment, provider_library.parent)
    if scenario["id"] in {
        AUTHORIZER_FACTORY_FACTORY_RUNTIME_SELECTION_SCENARIO,
        AUTHORIZER_FEDERATION_DECISION_SCENARIO,
        AUTHORIZER_DESTROY_DECISION_SCENARIO,
        AUTHORIZER_JOIN_DECISION_SCENARIO,
        AUTHORIZER_NO_CREDENTIALS_SCENARIO,
        AUTHORIZER_RID_CONFIGURATION_SCENARIO,
        AUTHORIZER_SINGLE_SERVICE_SCENARIO,
    }:
        child_environment["UMBRA_AUTHORIZER_PROVIDER_LIBRARY"] = str(
            custom_authorizer_provider_library(
                inputs["build_directory"],
                arguments.configuration,
            )
        )
    runner_id = scenario["runner_id"]
    with tempfile.TemporaryDirectory(
        prefix="cpp-tck-portable-dispatch-evidence-",
        dir=inputs["build_directory"],
    ) as temporary_directory:
        temporary_root = Path(temporary_directory)
        result_parts: list[Path] = []
        junit_parts: list[Path] = []
        for index, callback_model in enumerate(callback_models):
            child_arguments = argparse.Namespace(**vars(arguments))
            child_arguments.callback_model = callback_model
            child_command_arguments = direct_arguments(
                child_arguments,
                inputs,
                [scenario],
                None,
                None,
            )
            if scenario["id"] in {
                AUTHORIZER_CONNECT_DECISION_SCENARIO,
                AUTHORIZER_UNRECOGNIZED_CREDENTIALS_SCENARIO,
                AUTHORIZER_FACTORY_FACTORY_RUNTIME_SELECTION_SCENARIO,
            }:
                command = [
                    sys.executable,
                    str(AUTHORIZER_CONNECT_DECISION_ADAPTER),
                    str(executable),
                    "--",
                    *child_command_arguments,
                ]
            elif scenario["id"] == AUTHORIZER_DISABLED_CREDENTIALS_SCENARIO:
                command = [
                    sys.executable,
                    str(AUTHORIZER_DISABLED_CREDENTIALS_ADAPTER),
                    str(executable),
                    "--",
                    *child_command_arguments,
                ]
            elif scenario["id"] in {
                AUTHORIZER_RID_CONFIGURATION_SCENARIO,
                AUTHORIZER_SINGLE_SERVICE_SCENARIO,
            }:
                command = [
                    sys.executable,
                    str(AUTHORIZER_RID_CONFIGURATION_ADAPTER),
                    str(executable),
                    "--",
                    *child_command_arguments,
                ]
            elif scenario["id"] in {
                AUTHORIZER_FEDERATION_DECISION_SCENARIO,
                AUTHORIZER_DESTROY_DECISION_SCENARIO,
                AUTHORIZER_JOIN_DECISION_SCENARIO,
                AUTHORIZER_NO_CREDENTIALS_SCENARIO,
            }:
                service_names = {
                    AUTHORIZER_FEDERATION_DECISION_SCENARIO: "TckFederationGate",
                    AUTHORIZER_DESTROY_DECISION_SCENARIO: "TckDestroyGate",
                    AUTHORIZER_JOIN_DECISION_SCENARIO: "TckJoinGate",
                    AUTHORIZER_NO_CREDENTIALS_SCENARIO: "TckNoCredentialsGate",
                }
                service_name = service_names[scenario["id"]]
                command = [
                    sys.executable,
                    str(AUTHORIZER_FEDERATION_DECISION_ADAPTER),
                    str(executable),
                    service_name,
                    "--",
                    *child_command_arguments,
                ]
            elif scenario["id"] == FEDERATE_RESIGNED_FORCED_DEPARTURE_SCENARIO:
                if not arguments.federate_resignation_fixture:
                    raise ValueError(
                        "the forced Federate Resigned scenario requires "
                        "--federate-resignation-fixture"
                    )
                provider_directory = Path(inputs["package_prefix"]) / (
                    "bin" if os.name == "nt" else "lib"
                )
                command = [
                    sys.executable,
                    str(FEDERATE_RESIGNED_FORCED_DEPARTURE_ADAPTER),
                    "--tck-executable",
                    str(executable),
                    "--process-fixture",
                    arguments.federate_resignation_fixture,
                    "--provider-bin",
                    str(provider_directory),
                    "--",
                    *child_command_arguments,
                ]
            else:
                command = [str(executable), *child_command_arguments]
            if (
                command_length(command) > DIRECT_COMMAND_LENGTH_LIMIT
                and "--common-arguments-file" not in command
            ):
                separator = command.index("--") if "--" in command else None
                argument_start = separator + 1 if separator is not None else 1
                tck_arguments = command[argument_start:]
                if any("\n" in value or "\r" in value for value in tck_arguments):
                    raise ValueError(
                        "long portable TCK arguments cannot contain newline characters"
                    )
                argument_file = temporary_root / f"common-arguments-{index}.txt"
                argument_file.write_text(
                    "".join(f"{value}\n" for value in tck_arguments),
                    encoding="utf-8",
                    newline="\n",
                )
                if separator is None:
                    command = [
                        command[0],
                        "--common-arguments-file",
                        str(argument_file),
                    ]
                else:
                    command = [
                        *command[: separator + 1],
                        "--common-arguments-file",
                        str(argument_file),
                    ]
            print(f"+ {command_text(command)}", flush=True)
            completed = subprocess.run(
                command,
                cwd=ROOT,
                env=child_environment,
                text=True,
                capture_output=True,
                check=False,
            )
            if completed.stdout:
                print(completed.stdout, end="", flush=True)
            if completed.stderr:
                print(completed.stderr, end="", file=sys.stderr, flush=True)
            if completed.returncode != 0:
                raise ValueError(
                    f"portable C++ TCK scenario {runner_id}/{callback_model} "
                    f"exited {completed.returncode}"
                )
            success_marker = f"passed {runner_id} [{callback_model}]"
            if success_marker not in completed.stdout.splitlines():
                raise ValueError(
                    f"portable C++ TCK scenario {runner_id}/{callback_model} "
                    "did not emit its exact success marker"
                )

            if results is not None:
                result_part = temporary_root / f"result-{index}.json"
                result_part.write_text(
                    json.dumps(
                        {
                            "kind": "hla-rti-cpp-tck-evidence",
                            "callback_model": callback_model,
                            "results": [
                                {
                                    "id": runner_id,
                                    "callback_model": callback_model,
                                    "status": "passed",
                                }
                            ],
                        },
                        indent=2,
                        sort_keys=True,
                    )
                    + "\n",
                    encoding="utf-8",
                )
                result_parts.append(result_part)

            if junit is not None:
                junit_part = temporary_root / f"junit-{index}.xml"
                suite = ET.Element(
                    "testsuite",
                    name="portable-cpp-tck",
                    tests="1",
                    failures="0",
                    errors="0",
                    skipped="0",
                    time="0",
                )
                ET.SubElement(
                    suite,
                    "testcase",
                    classname=runner_id,
                    name=f"{runner_id} [{callback_model}]",
                    time="0",
                )
                ET.ElementTree(suite).write(
                    junit_part,
                    encoding="utf-8",
                    xml_declaration=True,
                )
                junit_parts.append(junit_part)

        if results is not None:
            merge_json_evidence_parts(result_parts, results)
            validate_direct_evidence(results, [scenario], arguments.callback_model)
        if junit is not None:
            merge_junit_evidence_parts(junit_parts, junit)


def merge_json_evidence(
    base: Path | None,
    connection_loss: Path,
    output: Path,
) -> None:
    parts = [connection_loss] if base is None else [base, connection_loss]
    merge_json_evidence_parts(parts, output)


def merge_junit_evidence_parts(parts: Iterable[Path], output: Path) -> None:
    roots = []
    for part in parts:
        roots.append(ET.parse(part).getroot())
    if not roots:
        raise ValueError("cannot merge empty JUnit evidence")
    merged = ET.Element("testsuite")
    totals = {name: 0 for name in ("tests", "failures", "errors", "skipped")}
    total_time = 0.0
    for root in roots:
        suites = [root] if root.tag == "testsuite" else list(root)
        for suite in suites:
            for name in totals:
                try:
                    totals[name] += int(suite.attrib.get(name, "0"))
                except ValueError:
                    pass
            try:
                total_time += float(suite.attrib.get("time", "0"))
            except ValueError:
                pass
            for child in list(suite):
                merged.append(child)
    merged.attrib.update({name: str(value) for name, value in totals.items()})
    merged.set("time", str(total_time))
    ET.ElementTree(merged).write(output, encoding="utf-8", xml_declaration=True)


def merge_junit_evidence(
    base: Path | None,
    connection_loss: Path,
    output: Path,
) -> None:
    parts = [connection_loss] if base is None else [base, connection_loss]
    merge_junit_evidence_parts(parts, output)


def run_direct(
    arguments: argparse.Namespace,
    inputs: ResolvedInputs,
    catalog: CppTckCatalog,
) -> DirectRunSummary:
    selected = select_scenarios(arguments, catalog)
    results = (
        resolve_path(arguments.results, must_exist=False, label="results output")
        if arguments.results
        else None
    )
    junit = (
        resolve_path(arguments.junit, must_exist=False, label="JUnit output")
        if arguments.junit
        else None
    )
    for output in (results, junit):
        if output is not None:
            output.parent.mkdir(parents=True, exist_ok=True)
    executable = find_executable(inputs["build_directory"], arguments.configuration)
    connection_loss_selected = [
        scenario for scenario in selected if is_connection_loss_scenario(scenario["id"])
    ]
    message_history_recovery_selected = [
        scenario
        for scenario in selected
        if is_message_history_recovery_scenario(scenario["id"])
    ]
    public_handle_decoding_selected = [
        scenario
        for scenario in selected
        if is_public_handle_decoding_scenario(scenario["id"])
    ]
    custom_transportation_timestamped_regional_interaction_selected = [
        scenario
        for scenario in selected
        if is_custom_transportation_timestamped_regional_interaction_scenario(
            scenario["id"]
        )
    ]
    custom_transportation_attribute_selected = [
        scenario
        for scenario in selected
        if is_custom_transportation_attribute_scenario(scenario["id"])
    ]
    custom_transportation_interaction_selected = [
        scenario
        for scenario in selected
        if is_custom_transportation_interaction_scenario(scenario["id"])
    ]
    custom_transportation_timestamped_delivery_selected = [
        scenario
        for scenario in selected
        if is_custom_transportation_timestamped_delivery_scenario(scenario["id"])
    ]
    custom_transportation_timestamped_attribute_selected = [
        scenario
        for scenario in selected
        if is_custom_transportation_timestamped_attribute_scenario(scenario["id"])
    ]
    custom_transportation_timestamped_attribute_alternate_advances_selected = [
        scenario
        for scenario in selected
        if is_custom_transportation_timestamped_attribute_alternate_advances_scenario(
            scenario["id"]
        )
    ]
    custom_transportation_timestamped_interaction_alternate_advances_selected = [
        scenario
        for scenario in selected
        if is_custom_transportation_timestamped_interaction_alternate_advances_scenario(
            scenario["id"]
        )
    ]
    custom_transportation_timestamped_directed_delivery_selected = [
        scenario
        for scenario in selected
        if is_custom_transportation_timestamped_directed_delivery_scenario(
            scenario["id"]
        )
    ]
    custom_transportation_timestamped_directed_interaction_alternate_advances_selected = [
        scenario
        for scenario in selected
        if is_custom_transportation_timestamped_directed_interaction_alternate_advances_scenario(
            scenario["id"]
        )
    ]
    managed_connection_loss_selected = (
        connection_loss_selected if arguments.connection_loss_fixture else []
    )
    managed_message_history_recovery_selected = (
        message_history_recovery_selected
        if arguments.message_history_recovery_fixture
        else []
    )
    managed_federate_heartbeat_selected = [
        scenario
        for scenario in selected
        if arguments.federate_heartbeat_fixture
        and is_federate_process_fixture_scenario(scenario["id"])
    ]
    managed_ownership_service_report_selected = [
        scenario
        for scenario in selected
        if arguments.ownership_service_report_fixture
        and is_ownership_service_report_scenario(scenario["id"])
    ]
    portable_dispatch_selected = [
        scenario
        for scenario in selected
        if is_portable_dispatch_scenario(scenario["id"])
        and not (
            arguments.connection_loss_fixture
            and is_connection_loss_scenario(scenario["id"])
        )
        and not (
            arguments.message_history_recovery_fixture
            and is_message_history_recovery_scenario(scenario["id"])
        )
        and not (
            arguments.federate_heartbeat_fixture
            and is_federate_process_fixture_scenario(scenario["id"])
        )
        and not (
            arguments.ownership_service_report_fixture
            and is_ownership_service_report_scenario(scenario["id"])
        )
    ]
    special_selected = (
        public_handle_decoding_selected
        + custom_transportation_attribute_selected
        + custom_transportation_interaction_selected
        + custom_transportation_timestamped_delivery_selected
        + custom_transportation_timestamped_attribute_selected
        + custom_transportation_timestamped_attribute_alternate_advances_selected
        + custom_transportation_timestamped_interaction_alternate_advances_selected
        + custom_transportation_timestamped_directed_delivery_selected
        + custom_transportation_timestamped_directed_interaction_alternate_advances_selected
        + custom_transportation_timestamped_regional_interaction_selected
        + portable_dispatch_selected
        + managed_connection_loss_selected
        + managed_message_history_recovery_selected
        + managed_federate_heartbeat_selected
        + managed_ownership_service_report_selected
    )
    if special_selected:
        special_ids = {scenario["id"] for scenario in special_selected}
        direct_selected = [
            scenario for scenario in selected if scenario["id"] not in special_ids
        ]
        with tempfile.TemporaryDirectory(
            prefix="cpp-tck-special-slices-",
            dir=inputs["build_directory"],
        ) as temporary_directory:
            temporary_root = Path(temporary_directory)
            base_results = (
                temporary_root / "base.json"
                if results is not None and direct_selected
                else None
            )
            base_junit = (
                temporary_root / "base.xml"
                if junit is not None and direct_selected
                else None
            )
            public_results_parts: list[Path] = []
            public_junit_parts: list[Path] = []
            for index, scenario in enumerate(public_handle_decoding_selected):
                public_results = temporary_root / f"public-handle-decoding-{index}.json"
                public_junit = temporary_root / f"public-handle-decoding-{index}.xml"
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    public_results if results is not None else None,
                    public_junit if junit is not None else None,
                )
                if results is not None:
                    public_results_parts.append(public_results)
                if junit is not None:
                    public_junit_parts.append(public_junit)
            custom_transportation_attribute_results_parts: list[Path] = []
            custom_transportation_attribute_junit_parts: list[Path] = []
            for index, scenario in enumerate(custom_transportation_attribute_selected):
                custom_results = temporary_root / (
                    f"custom-transportation-attribute-{index}.json"
                )
                custom_junit = temporary_root / (
                    f"custom-transportation-attribute-{index}.xml"
                )
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    custom_results if results is not None else None,
                    custom_junit if junit is not None else None,
                )
                if results is not None:
                    custom_transportation_attribute_results_parts.append(custom_results)
                if junit is not None:
                    custom_transportation_attribute_junit_parts.append(custom_junit)
            custom_transportation_interaction_results_parts: list[Path] = []
            custom_transportation_interaction_junit_parts: list[Path] = []
            for index, scenario in enumerate(
                custom_transportation_interaction_selected
            ):
                custom_results = temporary_root / (
                    f"custom-transportation-interaction-{index}.json"
                )
                custom_junit = temporary_root / (
                    f"custom-transportation-interaction-{index}.xml"
                )
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    custom_results if results is not None else None,
                    custom_junit if junit is not None else None,
                )
                if results is not None:
                    custom_transportation_interaction_results_parts.append(
                        custom_results
                    )
                if junit is not None:
                    custom_transportation_interaction_junit_parts.append(custom_junit)
            custom_transportation_timestamped_delivery_results_parts: list[Path] = []
            custom_transportation_timestamped_delivery_junit_parts: list[Path] = []
            for index, scenario in enumerate(
                custom_transportation_timestamped_delivery_selected
            ):
                custom_results = temporary_root / (
                    f"custom-transportation-timestamped-delivery-{index}.json"
                )
                custom_junit = temporary_root / (
                    f"custom-transportation-timestamped-delivery-{index}.xml"
                )
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    custom_results if results is not None else None,
                    custom_junit if junit is not None else None,
                )
                if results is not None:
                    custom_transportation_timestamped_delivery_results_parts.append(
                        custom_results
                    )
                if junit is not None:
                    custom_transportation_timestamped_delivery_junit_parts.append(
                        custom_junit
                    )
            custom_transportation_timestamped_attribute_results_parts: list[Path] = []
            custom_transportation_timestamped_attribute_junit_parts: list[Path] = []
            for index, scenario in enumerate(
                custom_transportation_timestamped_attribute_selected
            ):
                custom_results = temporary_root / (
                    f"custom-transportation-timestamped-attribute-{index}.json"
                )
                custom_junit = temporary_root / (
                    f"custom-transportation-timestamped-attribute-{index}.xml"
                )
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    custom_results if results is not None else None,
                    custom_junit if junit is not None else None,
                )
                if results is not None:
                    custom_transportation_timestamped_attribute_results_parts.append(
                        custom_results
                    )
                if junit is not None:
                    custom_transportation_timestamped_attribute_junit_parts.append(
                        custom_junit
                    )
            custom_transportation_timestamped_attribute_alternate_advances_results_parts: list[
                Path
            ] = []
            custom_transportation_timestamped_attribute_alternate_advances_junit_parts: list[
                Path
            ] = []
            for index, scenario in enumerate(
                custom_transportation_timestamped_attribute_alternate_advances_selected
            ):
                custom_results = temporary_root / (
                    f"custom-transportation-timestamped-attribute-alternate-advances-{index}.json"
                )
                custom_junit = temporary_root / (
                    f"custom-transportation-timestamped-attribute-alternate-advances-{index}.xml"
                )
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    custom_results if results is not None else None,
                    custom_junit if junit is not None else None,
                )
                if results is not None:
                    custom_transportation_timestamped_attribute_alternate_advances_results_parts.append(
                        custom_results
                    )
                if junit is not None:
                    custom_transportation_timestamped_attribute_alternate_advances_junit_parts.append(
                        custom_junit
                    )
            custom_transportation_timestamped_interaction_alternate_advances_results_parts: list[
                Path
            ] = []
            custom_transportation_timestamped_interaction_alternate_advances_junit_parts: list[
                Path
            ] = []
            for index, scenario in enumerate(
                custom_transportation_timestamped_interaction_alternate_advances_selected
            ):
                custom_results = temporary_root / (
                    f"custom-transportation-timestamped-interaction-alternate-advances-{index}.json"
                )
                custom_junit = temporary_root / (
                    f"custom-transportation-timestamped-interaction-alternate-advances-{index}.xml"
                )
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    custom_results if results is not None else None,
                    custom_junit if junit is not None else None,
                )
                if results is not None:
                    custom_transportation_timestamped_interaction_alternate_advances_results_parts.append(
                        custom_results
                    )
                if junit is not None:
                    custom_transportation_timestamped_interaction_alternate_advances_junit_parts.append(
                        custom_junit
                    )
            custom_transportation_timestamped_directed_delivery_results_parts: list[
                Path
            ] = []
            custom_transportation_timestamped_directed_delivery_junit_parts: list[
                Path
            ] = []
            for index, scenario in enumerate(
                custom_transportation_timestamped_directed_delivery_selected
            ):
                custom_results = temporary_root / (
                    f"custom-transportation-timestamped-directed-delivery-{index}.json"
                )
                custom_junit = temporary_root / (
                    f"custom-transportation-timestamped-directed-delivery-{index}.xml"
                )
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    custom_results if results is not None else None,
                    custom_junit if junit is not None else None,
                )
                if results is not None:
                    custom_transportation_timestamped_directed_delivery_results_parts.append(
                        custom_results
                    )
                if junit is not None:
                    custom_transportation_timestamped_directed_delivery_junit_parts.append(
                        custom_junit
                    )
            custom_transportation_timestamped_directed_interaction_alternate_advances_results_parts: list[
                Path
            ] = []
            custom_transportation_timestamped_directed_interaction_alternate_advances_junit_parts: list[
                Path
            ] = []
            for index, scenario in enumerate(
                custom_transportation_timestamped_directed_interaction_alternate_advances_selected
            ):
                custom_results = temporary_root / (
                    f"custom-transportation-timestamped-directed-interaction-alternate-advances-{index}.json"
                )
                custom_junit = temporary_root / (
                    f"custom-transportation-timestamped-directed-interaction-alternate-advances-{index}.xml"
                )
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    custom_results if results is not None else None,
                    custom_junit if junit is not None else None,
                )
                if results is not None:
                    custom_transportation_timestamped_directed_interaction_alternate_advances_results_parts.append(
                        custom_results
                    )
                if junit is not None:
                    custom_transportation_timestamped_directed_interaction_alternate_advances_junit_parts.append(
                        custom_junit
                    )
            custom_transportation_timestamped_regional_interaction_results_parts: list[
                Path
            ] = []
            custom_transportation_timestamped_regional_interaction_junit_parts: list[
                Path
            ] = []
            for index, scenario in enumerate(
                custom_transportation_timestamped_regional_interaction_selected
            ):
                custom_results = temporary_root / (
                    f"custom-transportation-timestamped-regional-interaction-{index}.json"
                )
                custom_junit = temporary_root / (
                    f"custom-transportation-timestamped-regional-interaction-{index}.xml"
                )
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    custom_results if results is not None else None,
                    custom_junit if junit is not None else None,
                )
                if results is not None:
                    custom_transportation_timestamped_regional_interaction_results_parts.append(
                        custom_results
                    )
                if junit is not None:
                    custom_transportation_timestamped_regional_interaction_junit_parts.append(
                        custom_junit
                    )
            portable_dispatch_results_parts: list[Path] = []
            portable_dispatch_junit_parts: list[Path] = []
            for index, scenario in enumerate(portable_dispatch_selected):
                portable_results = temporary_root / f"portable-dispatch-{index}.json"
                portable_junit = temporary_root / f"portable-dispatch-{index}.xml"
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    [scenario],
                    portable_results if results is not None else None,
                    portable_junit if junit is not None else None,
                )
                if results is not None:
                    portable_dispatch_results_parts.append(portable_results)
                if junit is not None:
                    portable_dispatch_junit_parts.append(portable_junit)
            loss_results_parts: list[Path] = []
            loss_junit_parts: list[Path] = []
            if direct_selected:
                run_executable_direct(
                    arguments,
                    inputs,
                    executable,
                    direct_selected,
                    base_results,
                    base_junit,
                )
            for index, scenario in enumerate(managed_connection_loss_selected):
                loss_results = temporary_root / f"connection-loss-{index}.json"
                loss_junit = temporary_root / f"connection-loss-{index}.xml"
                run_connection_loss_adapter(
                    arguments,
                    inputs,
                    executable,
                    scenario["id"],
                    loss_results,
                    loss_junit,
                )
                loss_results_parts.append(loss_results)
                loss_junit_parts.append(loss_junit)
            message_history_results_parts: list[Path] = []
            message_history_junit_parts: list[Path] = []
            for index, scenario in enumerate(
                managed_message_history_recovery_selected
            ):
                message_history_results = temporary_root / (
                    f"message-history-{index}.json"
                )
                message_history_junit = temporary_root / (
                    f"message-history-{index}.xml"
                )
                run_message_history_recovery_adapter(
                    arguments,
                    inputs,
                    executable,
                    scenario["id"],
                    message_history_results,
                    message_history_junit,
                )
                message_history_results_parts.append(message_history_results)
                message_history_junit_parts.append(message_history_junit)
            federate_heartbeat_results_parts: list[Path] = []
            federate_heartbeat_junit_parts: list[Path] = []
            for index, scenario in enumerate(managed_federate_heartbeat_selected):
                models = callback_models_for_run(
                    arguments.callback_model, scenario
                )
                for model_index, callback_model in enumerate(models):
                    heartbeat_results = temporary_root / (
                        f"federate-heartbeat-{index}-{model_index}.json"
                    )
                    heartbeat_junit = temporary_root / (
                        f"federate-heartbeat-{index}-{model_index}.xml"
                    )
                    if scenario["id"] == WEBSOCKET_TRANSPORT_SCENARIO:
                        run_websocket_binary_frames_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                        )
                    elif scenario["id"] == TLS_ENCRYPTION_ONLY_SCENARIO:
                        run_tls_encryption_only_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                        )
                    elif scenario["id"] in TLS_PROCESS_TRANSPORT_SCENARIOS:
                        run_tls_server_validation_adapter(
                            arguments,
                            inputs,
                            executable,
                            scenario["id"],
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                        )
                    elif scenario["id"] == FEDERATE_SESSION_CARDINALITY_SCENARIO:
                        run_transport_session_cardinality_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                            require_federate_heartbeat_response_pairing=True,
                        )
                    elif scenario["id"] == PUBLIC_TRANSPORT_NEW_SESSION_INTEROP_SCENARIO:
                        run_transport_session_cardinality_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                            scenario["id"],
                            expected_connections=1,
                            require_federate_heartbeat_response_pairing=True,
                        )
                    elif scenario["id"] == FEDERATE_CALLBACK_DIRECTION_SCENARIO:
                        run_transport_session_cardinality_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                            scenario["id"],
                            True,
                            require_callback_response_correlation=True,
                        )
                    elif scenario["id"] == FEDERATE_CALLBACK_SERIAL_PROCESSING_SCENARIO:
                        run_transport_session_cardinality_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                            scenario["id"],
                            require_callback_response_correlation=True,
                            expected_connections=1,
                            minimum_callback_request_count=2,
                            require_serial_callback_request_processing=True,
                        )
                    elif scenario["id"] == INVALID_TRANSPORT_SESSION_METADATA_SCENARIO:
                        run_invalid_transport_session_metadata_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                        )
                    elif scenario["id"] == FEDERATE_IDLE_HEARTBEAT_SCENARIO:
                        run_federate_idle_heartbeat_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                        )
                    elif scenario["id"] == FEDERATE_MISSING_RTI_MESSAGE_TIMEOUT_SCENARIO:
                        run_federate_missing_rti_message_timeout_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                        )
                    elif scenario["id"] == FEDERATE_HEARTBEAT_TIMEOUT_RECOVERY_SCENARIO:
                        run_federate_heartbeat_timeout_recovery_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                        )
                    elif scenario["id"] == FEDERATE_RECONNECT_TIMEOUT_SCENARIO:
                        run_federate_reconnect_timeout_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                        )
                    else:
                        run_federate_heartbeat_adapter(
                            arguments,
                            inputs,
                            executable,
                            callback_model,
                            heartbeat_results,
                            heartbeat_junit,
                        )
                    federate_heartbeat_results_parts.append(heartbeat_results)
                    federate_heartbeat_junit_parts.append(heartbeat_junit)
            ownership_service_report_results_parts: list[Path] = []
            ownership_service_report_junit_parts: list[Path] = []
            for index, scenario in enumerate(managed_ownership_service_report_selected):
                service_results = (
                    temporary_root / f"ownership-service-report-{index}.json"
                )
                service_junit = temporary_root / f"ownership-service-report-{index}.xml"
                run_ownership_service_report_adapter(
                    arguments,
                    inputs,
                    executable,
                    scenario["id"],
                    service_results,
                    service_junit,
                )
                ownership_service_report_results_parts.append(service_results)
                ownership_service_report_junit_parts.append(service_junit)
            if results is not None:
                json_parts = (
                    ([base_results] if base_results is not None else [])
                    + public_results_parts
                    + custom_transportation_attribute_results_parts
                    + (custom_transportation_interaction_results_parts)
                    + (custom_transportation_timestamped_delivery_results_parts)
                    + (custom_transportation_timestamped_attribute_results_parts)
                    + (
                        custom_transportation_timestamped_attribute_alternate_advances_results_parts
                    )
                    + (
                        custom_transportation_timestamped_interaction_alternate_advances_results_parts
                    )
                    + (
                        custom_transportation_timestamped_directed_delivery_results_parts
                    )
                    + (
                        custom_transportation_timestamped_directed_interaction_alternate_advances_results_parts
                    )
                    + (
                        custom_transportation_timestamped_regional_interaction_results_parts
                    )
                    + portable_dispatch_results_parts
                    + loss_results_parts
                    + message_history_results_parts
                    + federate_heartbeat_results_parts
                    + (ownership_service_report_results_parts)
                )
                merge_json_evidence_parts(json_parts, results)
            if junit is not None:
                junit_parts = (
                    ([base_junit] if base_junit is not None else [])
                    + public_junit_parts
                    + custom_transportation_attribute_junit_parts
                    + (custom_transportation_interaction_junit_parts)
                    + (custom_transportation_timestamped_delivery_junit_parts)
                    + (custom_transportation_timestamped_attribute_junit_parts)
                    + (
                        custom_transportation_timestamped_attribute_alternate_advances_junit_parts
                    )
                    + (
                        custom_transportation_timestamped_interaction_alternate_advances_junit_parts
                    )
                    + (custom_transportation_timestamped_directed_delivery_junit_parts)
                    + (
                        custom_transportation_timestamped_directed_interaction_alternate_advances_junit_parts
                    )
                    + (
                        custom_transportation_timestamped_regional_interaction_junit_parts
                    )
                    + portable_dispatch_junit_parts
                    + loss_junit_parts
                    + message_history_junit_parts
                    + federate_heartbeat_junit_parts
                    + (ownership_service_report_junit_parts)
                )
                merge_junit_evidence_parts(junit_parts, junit)
    else:
        run_executable_direct(arguments, inputs, executable, selected, results, junit)
    if results is not None:
        validate_direct_evidence(results, selected, arguments.callback_model)
        annotate_cpp_api_evidence(results, selected)
    return {
        "executable": str(executable),
        "scenario_count": len(selected),
        "scenario_ids": [scenario["id"] for scenario in selected],
        "callback_model": arguments.callback_model,
        "results": str(results) if results is not None else None,
        "junit": str(junit) if junit is not None else None,
    }


def main() -> int:
    parser = build_parser()
    try:
        arguments = load_arguments(parser)
        inputs = resolve_inputs(arguments)
        catalog_path = resolve_path(DEFAULT_CATALOG, must_exist=True, label="catalog")
        catalog = load_catalog(catalog_path)
        selected = select_scenarios(arguments, catalog)
        if not arguments.skip_configure:
            configure(arguments, inputs)
        configured_package = verify_configured_package(inputs)
        if not arguments.skip_build:
            build(arguments, inputs)
        ctest_ran = False
        if not arguments.skip_ctest:
            ctest_selected = ctest_registered_scenarios(arguments, selected)
            if ctest_selected:
                run_ctest(arguments, inputs, ctest_selected)
                ctest_ran = True
            elif selected:
                print(
                    "CTest skipped: selected scenarios require external adapter "
                    "fixtures and have no entries in the portable CTest matrix."
                )
            if (
                arguments.connection_loss_fixture
                and not (arguments.results or arguments.junit)
                and any(
                    is_connection_loss_scenario(scenario["id"]) for scenario in selected
                )
            ):
                run_connection_loss_check(
                    arguments,
                    inputs,
                    find_executable(inputs["build_directory"], arguments.configuration),
                    [
                        scenario["id"]
                        for scenario in selected
                        if is_connection_loss_scenario(scenario["id"])
                    ],
                )
            if (
                arguments.ownership_service_report_fixture
                and not (arguments.results or arguments.junit)
                and any(
                    is_ownership_service_report_scenario(scenario["id"])
                    for scenario in selected
                )
            ):
                run_ownership_service_report_check(
                    arguments,
                    inputs,
                    find_executable(inputs["build_directory"], arguments.configuration),
                    [
                        scenario["id"]
                        for scenario in selected
                        if is_ownership_service_report_scenario(scenario["id"])
                    ],
                )
            if (
                arguments.message_history_recovery_fixture
                and not (arguments.results or arguments.junit)
                and any(
                    is_message_history_recovery_scenario(scenario["id"])
                    for scenario in selected
                )
            ):
                run_message_history_recovery_check(
                    arguments,
                    inputs,
                    find_executable(inputs["build_directory"], arguments.configuration),
                    [
                        scenario["id"]
                        for scenario in selected
                        if is_message_history_recovery_scenario(scenario["id"])
                    ],
                )
            if (
                arguments.federate_heartbeat_fixture
                and not (arguments.results or arguments.junit)
                and any(
                    is_federate_process_fixture_scenario(scenario["id"])
                    for scenario in selected
                )
            ):
                run_federate_process_fixture_check(
                    arguments,
                    inputs,
                    find_executable(inputs["build_directory"], arguments.configuration),
                    [
                        scenario["id"]
                        for scenario in selected
                        if is_federate_process_fixture_scenario(scenario["id"])
                    ],
                )
        direct_summary = None
        if arguments.results or arguments.junit:
            direct_summary = run_direct(arguments, inputs, catalog)
        summary = {
            "valid": True,
            "adapter": str(ADAPTER),
            "package_prefix": str(inputs["package_prefix"]),
            "configured_package": {
                key: str(value) for key, value in configured_package.items()
            },
            "build_directory": str(inputs["build_directory"]),
            "scenario_set": arguments.scenario_set,
            "configured_scenario_count": len(
                [
                    scenario
                    for scenario in catalog["scenarios"]
                    if scenario["default_status"] != "unsupported"
                    and (
                        arguments.scenario_set == "all"
                        or scenario["promotion"] == "promoted"
                    )
                ]
            ),
            "direct_scenario_count": len(selected)
            if (arguments.results or arguments.junit)
            else 0,
            "ctest": ctest_ran,
            "direct": direct_summary,
        }
        print(json.dumps(summary, indent=2, sort_keys=True))
        return 0
    except (
        OSError,
        ValueError,
        json.JSONDecodeError,
        subprocess.CalledProcessError,
    ) as error:
        if isinstance(error, subprocess.CalledProcessError):
            message = f"command failed with exit code {error.returncode}: {command_text(error.cmd)}"
        else:
            message = str(error)
        print(
            json.dumps({"valid": False, "findings": [message]}, indent=2),
            file=sys.stderr,
        )
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
