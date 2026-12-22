#!/usr/bin/env python3
"""Build a deterministic Vortex-compatible runtime ZIP from runtime/<version>/.

Runtime layout requirements:
  * archive root contains only Stalker2/;
  * exactly the expected mod files (no sources, logs, old binaries, nested ZIPs);
  * PDAWarm.dll is PE32+ x64 with the expected exports;
  * Lua/config files are non-empty and carry the expected structure.

Also supports --stage-dir to materialize the staged directory contents for
GitHub Actions artifact upload (uploaded as a directory so the downloaded
artifact ZIP itself has Stalker2/ at the root).
"""
from __future__ import annotations

import argparse
import shutil
import sys
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from verify_baseline import (  # noqa: E402
    EXPECTED_EXPORTS,
    EXPECTED_FILES,
    check_pe,
    sha256_file,
    validate_runtime_tree,
)

FIXED_ZIP_TIME = (2026, 1, 1, 0, 0, 0)


def build_zip(runtime_dir: Path, out_path: Path) -> tuple[int, str]:
    out_path.parent.mkdir(parents=True, exist_ok=True)
    if out_path.exists():
        out_path.unlink()
    files = sorted(p for p in runtime_dir.rglob("*") if p.is_file())
    with zipfile.ZipFile(out_path, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as zf:
        for path in files:
            rel = path.relative_to(runtime_dir).as_posix()
            info = zipfile.ZipInfo(rel, date_time=FIXED_ZIP_TIME)
            info.compress_type = zipfile.ZIP_DEFLATED
            info.external_attr = 0o100644 << 16
            info.create_system = 3
            zf.writestr(info, path.read_bytes(), compresslevel=9)
    # Re-open and validate the produced archive.
    with zipfile.ZipFile(out_path) as zf:
        names = zf.namelist()
        if sorted(names) != sorted(EXPECTED_FILES):
            raise SystemExit(f"produced archive entry mismatch: {sorted(names)}")
        for name in names:
            if not name.startswith("Stalker2/"):
                raise SystemExit(f"entry outside Stalker2/: {name}")
            if zf.read(name) != (runtime_dir / name).read_bytes():
                raise SystemExit(f"content mismatch in produced archive: {name}")
    return out_path.stat().st_size, sha256_file(out_path)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--runtime", required=True, help="runtime directory, e.g. runtime/1.1")
    parser.add_argument("--version", required=True, help="version/stage label, e.g. 1.1")
    parser.add_argument("--out", required=True, help="output ZIP path")
    parser.add_argument("--stage-dir", help="optional stage directory to populate with runtime contents")
    args = parser.parse_args()

    runtime_dir = Path(args.runtime)
    if not runtime_dir.is_absolute():
        runtime_dir = Path.cwd() / runtime_dir
    runtime_dir = runtime_dir.resolve()
    errors = validate_runtime_tree(runtime_dir)
    if errors:
        print("PACKAGE: FAIL")
        for err in errors:
            print(f"  ERROR: {err}")
        return 1

    # Content checks.
    lua_path = runtime_dir / EXPECTED_FILES[1]
    dll_path = runtime_dir / EXPECTED_FILES[2]
    cfg_path = runtime_dir / EXPECTED_FILES[3]
    enabled_path = runtime_dir / EXPECTED_FILES[0]
    if enabled_path.stat().st_size != 0:
        print("PACKAGE: FAIL: enabled.txt must be an empty marker file")
        return 1
    if lua_path.stat().st_size < 1000 or "PDA-LIFE" not in lua_path.read_text(encoding="utf-8", errors="replace"):
        print("PACKAGE: FAIL: main.lua is empty or missing PDA-LIFE marker")
        return 1
    cfg = cfg_path.read_text(encoding="utf-8", errors="replace")
    for key in ("AutoShadow", "ShadowSeconds", "Diagnostics"):
        if key not in cfg:
            print(f"PACKAGE: FAIL: ShadowConfig.txt missing {key}")
            return 1
    pe_errors = check_pe(dll_path, EXPECTED_EXPORTS, ["PDA_SHADOW"])
    if pe_errors:
        print("PACKAGE: FAIL")
        for err in pe_errors:
            print(f"  ERROR: {err}")
        return 1

    out_path = Path(args.out)
    if not out_path.is_absolute():
        out_path = Path.cwd() / out_path
    size, digest = build_zip(runtime_dir, out_path)
    print(f"PACKAGE: PASS runtime={runtime_dir}")
    print(f"  zip: {out_path} size={size} sha256={digest}")

    if args.stage_dir:
        stage = Path(args.stage_dir)
        if not stage.is_absolute():
            stage = Path.cwd() / stage
        if stage.exists():
            shutil.rmtree(stage)
        for rel in EXPECTED_FILES:
            dst = stage / rel
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(runtime_dir / rel, dst)
        staged = sorted(p.relative_to(stage).as_posix() for p in stage.rglob("*") if p.is_file())
        if staged != sorted(EXPECTED_FILES):
            print(f"PACKAGE: FAIL: staged contents mismatch: {staged}")
            return 1
        print(f"  stage: {stage} (files={len(staged)}, root=Stalker2/)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
