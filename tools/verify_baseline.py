#!/usr/bin/env python3
"""Verify the historical 1.1 baseline archive and extracted runtime files.

Checks:
  * archive size/SHA256 and exact entry list (Stalker2/... root only);
  * extracted runtime/1.1 file list, sizes and SHA256 against MANIFEST.json;
  * Lua/config markers and default config values;
  * PDAWarm.dll is PE32+ x64 with the exact expected export list and marker.

Exit code 0 on success, 1 on any failure.
"""
from __future__ import annotations

import hashlib
import json
import struct
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MANIFEST_PATH = ROOT / "baseline" / "1.1" / "MANIFEST.json"

EXPECTED_EXPORTS = [
    "PDAWarmArm",
    "PDAWarmBegin",
    "PDAWarmCommit",
    "PDAWarmDigit0",
    "PDAWarmDigit1",
    "PDAWarmDigit2",
    "PDAWarmDigit3",
    "PDAWarmDigit4",
    "PDAWarmDigit5",
    "PDAWarmDigit6",
    "PDAWarmDigit7",
    "PDAWarmDigit8",
    "PDAWarmDigit9",
    "PDAWarmDigitA",
    "PDAWarmDigitB",
    "PDAWarmDigitC",
    "PDAWarmDigitD",
    "PDAWarmDigitE",
    "PDAWarmDigitF",
    "PDAWarmProfileStatus",
    "PDAWarmShadowAbort",
    "PDAWarmShadowFallback",
    "PDAWarmShadowPoll",
    "PDAWarmShadowStart3",
    "PDAWarmShadowStart5",
    "PDAWarmShadowStartAuto3",
    "PDAWarmShadowStartAuto5",
    "PDAWarmShadowStatus",
    "PDAWarmVerify",
]

EXPECTED_FILES = [
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/enabled.txt",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/PDAWarm.dll",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt",
]

FORBIDDEN_SUFFIXES = (
    ".c", ".cc", ".cpp", ".h", ".hpp", ".cs", ".rs", ".py", ".ps1", ".bat",
    ".cmd", ".md", ".txt.bak", ".log", ".pdb", ".ilk", ".obj", ".exp", ".lib",
    ".zip", ".7z", ".rar", ".tmp",
)


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def parse_pe(path: Path) -> dict:
    data = path.read_bytes()
    if len(data) < 0x40 or data[:2] != b"MZ":
        raise ValueError("not a PE file (missing MZ)")
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    if data[e_lfanew:e_lfanew + 4] != b"PE\x00\x00":
        raise ValueError("missing PE signature")
    coff = e_lfanew + 4
    machine, n_sections, _timestamp, _psym, _nsym, opt_size, _chars = struct.unpack_from(
        "<HHIIIHH", data, coff
    )
    opt = coff + 20
    magic = struct.unpack_from("<H", data, opt)[0]
    if magic != 0x20B:
        raise ValueError(f"unexpected optional header magic 0x{magic:X}")
    # PE32+ data directory starts at offset 112 in optional header; export table is entry 0.
    export_rva, export_size = struct.unpack_from("<II", data, opt + 112)
    sections = []
    sec_off = opt + opt_size
    for i in range(n_sections):
        off = sec_off + i * 40
        name = data[off:off + 8].rstrip(b"\x00").decode("ascii", "replace")
        vsize, vaddr, raw_size, raw_ptr = struct.unpack_from("<IIII", data, off + 8)
        sections.append((name, vaddr, max(vsize, raw_size), raw_ptr))

    def rva_to_off(rva: int) -> int:
        for _name, vaddr, size, raw_ptr in sections:
            if vaddr <= rva < vaddr + size:
                return raw_ptr + (rva - vaddr)
        raise ValueError(f"RVA 0x{rva:X} is outside sections")

    exports: list[str] = []
    if export_rva and export_size:
        exp_off = rva_to_off(export_rva)
        n_names = struct.unpack_from("<I", data, exp_off + 24)[0]
        names_rva = struct.unpack_from("<I", data, exp_off + 32)[0]
        names_off = rva_to_off(names_rva)
        for i in range(n_names):
            name_rva = struct.unpack_from("<I", data, names_off + i * 4)[0]
            name_off = rva_to_off(name_rva)
            end = data.index(b"\x00", name_off)
            exports.append(data[name_off:end].decode("ascii", "replace"))
    return {
        "machine": machine,
        "magic": magic,
        "sections": [s[0] for s in sections],
        "exports": sorted(exports),
        "strings": data,
    }


def check_pe(path: Path, expected_exports: list[str], required_strings: list[str]) -> list[str]:
    errors: list[str] = []
    try:
        info = parse_pe(path)
    except Exception as exc:  # noqa: BLE001
        return [f"PE parse failed for {path}: {exc}"]
    if info["machine"] != 0x8664:
        errors.append(f"PE machine is 0x{info['machine']:X}, expected 0x8664 (x64)")
    if info["magic"] != 0x20B:
        errors.append("PE optional header is not PE32+")
    if info["exports"] != sorted(expected_exports):
        errors.append(
            "export list mismatch: "
            f"missing={sorted(set(expected_exports) - set(info['exports']))} "
            f"extra={sorted(set(info['exports']) - set(expected_exports))}"
        )
    for token in required_strings:
        if token.encode("ascii") not in info["strings"]:
            errors.append(f"required string not found in DLL: {token!r}")
    return errors


def validate_runtime_tree(runtime_dir: Path, label: str = "runtime") -> list[str]:
    """Validate a runtime directory (e.g. runtime/1.1) for Vortex packaging."""
    errors: list[str] = []
    if not runtime_dir.is_dir():
        return [f"{label}: directory not found: {runtime_dir}"]
    actual = sorted(
        p.relative_to(runtime_dir).as_posix()
        for p in runtime_dir.rglob("*")
        if p.is_file()
    )
    if actual != sorted(EXPECTED_FILES):
        missing = sorted(set(EXPECTED_FILES) - set(actual))
        extra = sorted(set(actual) - set(EXPECTED_FILES))
        errors.append(f"{label}: file set mismatch; missing={missing} extra={extra}")
    for rel in actual:
        low = rel.lower()
        if any(low.endswith(sfx) for sfx in FORBIDDEN_SUFFIXES) and not low.endswith("enabled.txt"):
            errors.append(f"{label}: forbidden file type in runtime tree: {rel}")
        if not rel.startswith("Stalker2/"):
            errors.append(f"{label}: path outside Stalker2/: {rel}")
    return errors


def main() -> int:
    errors: list[str] = []
    ok_lines: list[str] = []
    manifest = json.loads(MANIFEST_PATH.read_text(encoding="utf-8"))

    archive_path = ROOT / manifest["archive"]["path"]
    runtime_dir = ROOT / manifest["runtime_dir"]

    # 1. Archive.
    if not archive_path.is_file():
        errors.append(f"baseline archive missing: {archive_path}")
    else:
        size = archive_path.stat().st_size
        digest = sha256_file(archive_path)
        if size != manifest["archive"]["size"]:
            errors.append(f"archive size {size} != expected {manifest['archive']['size']}")
        if digest != manifest["archive"]["sha256"]:
            errors.append(f"archive sha256 {digest} != expected {manifest['archive']['sha256']}")
        ok_lines.append(f"archive: {archive_path.name} size={size} sha256={digest}")
        try:
            with zipfile.ZipFile(archive_path) as zf:
                names = zf.namelist()
                expected_names = [e["path"] for e in manifest["archive_entries"]]
                if sorted(names) != sorted(expected_names):
                    errors.append(
                        f"archive entries mismatch: {sorted(names)} != {sorted(expected_names)}"
                    )
                for entry in manifest["archive_entries"]:
                    data = zf.read(entry["path"])
                    if len(data) != entry["size"]:
                        errors.append(f"archive entry size mismatch: {entry['path']}")
                    if sha256_bytes(data) != entry["sha256"]:
                        errors.append(f"archive entry sha256 mismatch: {entry['path']}")
            ok_lines.append(f"archive entries: {len(expected_names)} exact")
        except zipfile.BadZipFile as exc:
            errors.append(f"archive is not a valid ZIP: {exc}")

    # 2. Extracted runtime tree.
    errors.extend(validate_runtime_tree(runtime_dir))
    expected_map = {e["path"]: e for e in manifest["archive_entries"]}
    for entry in manifest["archive_entries"]:
        p = runtime_dir / entry["path"]
        if not p.is_file():
            errors.append(f"runtime file missing: {p}")
            continue
        size = p.stat().st_size
        digest = sha256_file(p)
        if size != entry["size"]:
            errors.append(f"runtime size mismatch: {entry['path']} {size} != {entry['size']}")
        if digest != entry["sha256"]:
            errors.append(f"runtime sha256 mismatch: {entry['path']} {digest} != {entry['sha256']}")
    if len(expected_map) == 4:
        ok_lines.append("runtime tree: 4 files match manifest hashes")

    # 3. Content markers.
    lua_rel = "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua"
    cfg_rel = "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt"
    dll_rel = "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/PDAWarm.dll"
    lua_path = runtime_dir / lua_rel
    cfg_path = runtime_dir / cfg_rel
    dll_path = runtime_dir / dll_rel
    if lua_path.is_file():
        lua_text = lua_path.read_text(encoding="utf-8")
        markers = [
            manifest["markers"]["lua_header"],
            'local PREFIX = "[PDA-LIFE 1.1RC1] "',
            'log("START 1.1 RC1;',
        ]
        for marker in markers:
            if marker not in lua_text:
                errors.append(f"main.lua marker missing: {marker!r}")
        for forbidden in ("PDAShadowTest", "PDAShadowTest5", "PDAShadowAbort"):
            if forbidden not in lua_text:
                errors.append(f"console command marker missing in main.lua: {forbidden}")
        ok_lines.append("main.lua: version markers and console commands present")
    if cfg_path.is_file():
        cfg_text = cfg_path.read_text(encoding="utf-8")
        for expected_line in ("AutoShadow=1", "ShadowSeconds=3", "Diagnostics=0"):
            if expected_line not in cfg_text.splitlines():
                errors.append(f"ShadowConfig.txt missing expected line: {expected_line}")
        ok_lines.append("ShadowConfig.txt: AutoShadow=1, ShadowSeconds=3, Diagnostics=0")
    if dll_path.is_file():
        dll_errors = check_pe(
            dll_path,
            manifest["native"]["exports"],
            ["PDA_SHADOW 1.1RC1 ", "PROFILE_SELECTED_GOG", "PROFILE_SELECTED_STEAM"],
        )
        errors.extend(dll_errors)
        if not dll_errors:
            ok_lines.append("PDAWarm.dll: PE32+ x64, 29 exports, version/profile markers present")

    if errors:
        print("BASELINE VERIFY: FAIL")
        for err in errors:
            print(f"  ERROR: {err}")
        return 1
    print("BASELINE VERIFY: PASS")
    for line in ok_lines:
        print(f"  OK: {line}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
