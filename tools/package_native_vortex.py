#!/usr/bin/env python3
"""Package CI-built native stages into Vortex-compatible test ZIPs.

The Stalker 2 Vortex extension only recognises a UE4SS/combo archive when it
contains a .pak (it then uses the `stalker2heartofchornobyl-ue4sscombo`
installer, which preserves the full `Stalker2/...` tree). Without a .pak marker
the extension falls back to the `scripts` installer and copies only the
`Scripts` subtree, dropping `PDANativeCore.dll` (PDAR-021).

This tool takes staged directories produced by CI/build.sh, validates the exact
runtime layout, adds an empty `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak`
(unique mod-specific filename to avoid file conflicts with other combo mods)
marker and writes deterministic ZIPs with explicit directory entries so both
editions install correctly through Vortex (targetPath = game root).
"""
from __future__ import annotations

import argparse
import hashlib
import sys
import zipfile
from pathlib import Path

FIXED_ZIP_TIME = (2026, 1, 1, 0, 0, 0)
MARKER = "Stalker2/Binaries/Win64/PDAReadyComboMarker.pak"
ASI_FILES = [
    "Stalker2/Binaries/Win64/PDANativeCore.dll",
    "Stalker2/Binaries/Win64/PDAReadyASI.asi",
    "Stalker2/Binaries/Win64/PDAShadowConfig.txt",
]
UE4SS_FILES = [
    "Stalker2/Binaries/Win64/PDANativeCore.dll",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/enabled.txt",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/PDABootstrap.dll",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua",
]


def read_stage(stage_dir: Path, expected: list[str]) -> dict[str, bytes]:
    files: dict[str, bytes] = {}
    for p in sorted(stage_dir.rglob("*")):
        if p.is_file():
            rel = p.relative_to(stage_dir).as_posix()
            files[rel] = p.read_bytes()
    # CI stage mirrors may already carry the empty unique Vortex combo marker
    # (PDAR-029). Accept only an empty marker; write_zip re-adds it canonically.
    if MARKER in files:
        if files[MARKER] != b"":
            raise SystemExit(f"non-empty combo marker in stage: {stage_dir}")
        del files[MARKER]
    if sorted(files) != sorted(expected):
        raise SystemExit(f"stage mismatch in {stage_dir}: {sorted(files)}")
    if not all(rel.startswith("Stalker2/") for rel in files):
        raise SystemExit(f"stage entries outside Stalker2/: {stage_dir}")
    if any(rel.lower().endswith((".c", ".h", ".md", ".log", ".zip", ".pdb")) for rel in files):
        raise SystemExit(f"non-runtime file in stage: {stage_dir}")
    return files


def write_zip(out_path: Path, files: dict[str, bytes]) -> tuple[int, str]:
    """Write deterministic ZIP with explicit directory entries and marker."""
    payload = dict(files)
    payload[MARKER] = b""
    dirs: set[str] = set()
    for name in payload:
        parts = name.split("/")
        for i in range(1, len(parts)):
            dirs.add("/".join(parts[:i]) + "/")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    if out_path.exists():
        out_path.unlink()
    with zipfile.ZipFile(out_path, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as zf:
        for d in sorted(dirs):
            info = zipfile.ZipInfo(d, date_time=FIXED_ZIP_TIME)
            info.compress_type = zipfile.ZIP_STORED
            info.external_attr = (0o040755 << 16) | 0x10
            info.create_system = 3
            zf.writestr(info, b"")
        for rel in sorted(payload):
            info = zipfile.ZipInfo(rel, date_time=FIXED_ZIP_TIME)
            info.compress_type = zipfile.ZIP_DEFLATED
            info.external_attr = 0o100644 << 16
            info.create_system = 3
            zf.writestr(info, payload[rel], compresslevel=9)
    with zipfile.ZipFile(out_path) as zf:
        if zf.testzip() is not None:
            raise SystemExit(f"corrupt ZIP: {out_path}")
        names = zf.namelist()
        files_only = sorted(n for n in names if not n.endswith("/"))
        if files_only != sorted(payload):
            raise SystemExit(f"unexpected ZIP entries: {out_path}")
        if not all(n.startswith("Stalker2/") for n in names):
            raise SystemExit(f"ZIP root is not Stalker2/: {out_path}")
        if zf.read(MARKER) != b"":
            raise SystemExit(f"marker not empty: {out_path}")
    return out_path.stat().st_size, hashlib.sha256(out_path.read_bytes()).hexdigest()


def combo_conditions_ok(zip_path: Path) -> bool:
    """Mirror the Stalker 2 Vortex extension `testUe4ssCombo` conditions."""
    with zipfile.ZipFile(zip_path) as zf:
        names = zf.namelist()
    basenames = [n.rstrip("/").split("/")[-1].lower() for n in names]
    segs = [s.lower() for n in names for s in n.rstrip("/").split("/")]
    has_lua = any(n.lower().endswith(".lua") for n in names)
    has_pak = any(n.lower().endswith(".pak") for n in names)
    has_root = "stalker2" in basenames
    has_binaries = "binaries" in basenames or "binaries" in segs
    return (has_lua or has_binaries) and has_pak and has_root


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--asi-stage", required=True, help="staged ASI root containing Stalker2/")
    ap.add_argument("--ue4ss-stage", required=True, help="staged UE4SS root containing Stalker2/")
    ap.add_argument("--out-dir", required=True)
    ap.add_argument("--version", default="1.2-Alpha3")
    ap.add_argument("--label", default="test3")
    args = ap.parse_args()
    asi_files = read_stage(Path(args.asi_stage), ASI_FILES)
    ue_files = read_stage(Path(args.ue4ss_stage), UE4SS_FILES)
    if asi_files["Stalker2/Binaries/Win64/PDANativeCore.dll"] != ue_files["Stalker2/Binaries/Win64/PDANativeCore.dll"]:
        raise SystemExit("PDANativeCore.dll differs between ASI and UE4SS stages")
    out_dir = Path(args.out_dir)
    for edition, files in (("ASI", asi_files), ("UE4SS", ue_files)):
        out = out_dir / f"PDA-Ready-{args.version}-{edition}-{args.label}.zip"
        size, digest = write_zip(out, files)
        if not combo_conditions_ok(out):
            raise SystemExit(f"Vortex combo installer conditions not met for {out}")
        print(f"VORTEX PACKAGE OK: {out} size={size} sha256={digest} root=Stalker2/")
    return 0


if __name__ == "__main__":
    sys.exit(main())
