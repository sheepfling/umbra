"""Verify the pinned IEEE 1516.1-2025 Federate Protocol source definitions."""

from __future__ import annotations

import argparse
import hashlib
import io
import json
import sys
from pathlib import Path, PurePosixPath
from zipfile import BadZipFile, ZipFile

REPOSITORY_ROOT = Path(__file__).resolve().parents[1]
COMPONENT_ROOT = REPOSITORY_ROOT / "third_party" / "ieee1516.1-2025"
SOURCE_ROOT = COMPONENT_ROOT / "protobuf"
MANIFEST = SOURCE_ROOT / "manifest.json"
EXPECTED_FILES = {
    "datatypes.proto",
    "FederateAmbassador.proto",
    "RTIambassador.proto",
}
REQUIRED_ATTRIBUTION = "Reprinted with permission from IEEE 1516.1(TM)-2025"


def _sha256(content: bytes) -> str:
    return hashlib.sha256(content).hexdigest()


def _read_manifest() -> tuple[dict[str, object] | None, tuple[str, ...]]:
    try:
        value = json.loads(MANIFEST.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as error:
        return None, (f"cannot read protocol-definition manifest: {error}",)
    if not isinstance(value, dict) or value.get("schema_version") != 1:
        return None, ("protocol-definition manifest must be a schema_version 1 object",)
    imported = value.get("import")
    if not isinstance(imported, dict) or not isinstance(imported.get("files"), list):
        return None, ("protocol-definition manifest import.files must be an array",)

    entries: dict[str, str] = {}
    for entry in imported["files"]:
        if not isinstance(entry, dict):
            return None, (
                "protocol-definition manifest contains a non-object file entry",
            )
        name, digest = entry.get("name"), entry.get("sha256")
        if (
            not isinstance(name, str)
            or PurePosixPath(name).name != name
            or not name.endswith(".proto")
            or not isinstance(digest, str)
            or len(digest) != 64
            or name in entries
        ):
            return None, (
                "protocol-definition manifest contains an invalid or duplicate file entry",
            )
        entries[name] = digest
    if set(entries) != EXPECTED_FILES:
        return None, (
            f"protocol-definition manifest file set does not match IEEE Annex D: expected {sorted(EXPECTED_FILES)}, found {sorted(entries)}",
        )
    value["_file_digests"] = entries
    return value, ()


def _verify_source_tree(source_root: Path, expected: dict[str, str]) -> tuple[str, ...]:
    if not source_root.is_dir():
        return (f"protocol-definition source directory is missing: {source_root}",)
    actual = {
        path.relative_to(source_root).as_posix(): path
        for path in source_root.rglob("*.proto")
        if path.is_file()
    }
    findings = [
        f"unexpected protocol-definition file {name}"
        for name in sorted(actual.keys() - expected.keys())
    ]
    findings.extend(
        f"missing protocol-definition file {name}"
        for name in sorted(expected.keys() - actual.keys())
    )
    for name in sorted(actual.keys() & expected.keys()):
        content = actual[name].read_bytes()
        if _sha256(content) != expected[name]:
            findings.append(f"digest mismatch for {name}")
        if REQUIRED_ATTRIBUTION.encode("ascii") not in content:
            findings.append(f"IEEE attribution is missing from {name}")
    return tuple(findings)


def _verify_upstream_archive(
    archive_root: Path, manifest: dict[str, object], expected: dict[str, str]
) -> tuple[str, ...]:
    upstream = manifest.get("upstream_archive")
    if not isinstance(upstream, dict):
        return ("protocol-definition manifest has no upstream_archive object",)
    outer_name, outer_digest = upstream.get("outer_file"), upstream.get("outer_sha256")
    inner_name, inner_digest = upstream.get("inner_file"), upstream.get("inner_sha256")
    source_prefix = upstream.get("source_prefix")
    if not all(
        isinstance(value, str) and value
        for value in (outer_name, outer_digest, inner_name, inner_digest, source_prefix)
    ):
        return ("protocol-definition upstream_archive record is incomplete",)
    prefix_path = PurePosixPath(source_prefix)
    if (
        prefix_path.is_absolute()
        or ".." in prefix_path.parts
        or not source_prefix.endswith("/")
    ):
        return ("protocol-definition source_prefix is invalid",)

    outer_path = archive_root / outer_name
    try:
        outer_bytes = outer_path.read_bytes()
    except OSError as error:
        return (f"cannot read upstream outer archive {outer_path}: {error}",)
    if _sha256(outer_bytes) != outer_digest:
        return (f"upstream outer archive SHA-256 mismatch: {outer_path}",)

    try:
        with ZipFile(io.BytesIO(outer_bytes)) as outer_zip:
            inner_paths = [
                member
                for member in outer_zip.namelist()
                if PurePosixPath(member).name == inner_name
            ]
            if len(inner_paths) != 1:
                return (
                    f"outer archive must contain exactly one {inner_name}; found {len(inner_paths)}",
                )
            inner_bytes = outer_zip.read(inner_paths[0])
        if _sha256(inner_bytes) != inner_digest:
            return (f"upstream inner archive SHA-256 mismatch: {inner_name}",)

        with ZipFile(io.BytesIO(inner_bytes)) as inner_zip:
            archive_files: dict[str, bytes] = {}
            for member in inner_zip.namelist():
                member_path = PurePosixPath(member)
                if not member.startswith(source_prefix) or not member.endswith(
                    ".proto"
                ):
                    continue
                relative_path = member_path.relative_to(prefix_path).as_posix()
                if relative_path in archive_files:
                    return (
                        f"upstream archive contains duplicate protocol-definition file {relative_path}",
                    )
                archive_files[relative_path] = inner_zip.read(member)
    except (BadZipFile, KeyError, OSError, RuntimeError) as error:
        return (f"cannot inspect upstream nested API archive: {error}",)

    findings = [
        f"upstream archive has unexpected protocol-definition file {name}"
        for name in sorted(archive_files.keys() - expected.keys())
    ]
    findings.extend(
        f"upstream archive is missing protocol-definition file {name}"
        for name in sorted(expected.keys() - archive_files.keys())
    )
    for name in sorted(archive_files.keys() & expected.keys()):
        if _sha256(archive_files[name]) != expected[name]:
            findings.append(f"upstream archive digest mismatch for {name}")
    return tuple(findings)


def verify(
    source_root: Path = SOURCE_ROOT, archive_root: Path | None = None
) -> tuple[str, ...]:
    """Return deterministic findings for the pinned source set and optional ZIP."""
    manifest, manifest_findings = _read_manifest()
    if manifest_findings or manifest is None:
        return manifest_findings
    expected = manifest["_file_digests"]
    assert isinstance(expected, dict)
    findings = list(_verify_source_tree(Path(source_root), expected))
    if archive_root is not None:
        findings.extend(
            _verify_upstream_archive(Path(archive_root), manifest, expected)
        )
    return tuple(findings)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--source-root",
        type=Path,
        default=SOURCE_ROOT,
        help="directory containing the vendored .proto definitions",
    )
    parser.add_argument(
        "--archive-root",
        type=Path,
        help="optional directory containing the licensed upstream outer ZIP",
    )
    args = parser.parse_args()
    findings = verify(args.source_root, args.archive_root)
    if findings:
        print("IEEE Federate Protocol definition integrity: FAIL", file=sys.stderr)
        for finding in findings:
            print(f"- {finding}", file=sys.stderr)
        return 1
    print(
        "IEEE 1516.1-2025 Federate Protocol definitions: PASS (file set and SHA-256 digests)"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
