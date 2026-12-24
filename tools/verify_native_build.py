#!/usr/bin/env python3
"""Verify a built PDA Native Core 1.2 Alpha 3 stage (PE x64, exports, imports,
version marker, dynamic-only strings, Vortex-compatible stage layouts).
CI stage mirrors may contain an optional empty unique Vortex combo marker
Stalker2/Binaries/Win64/PDAReadyComboMarker.pak (PDAR-029/PDAR-031); the
marker is accepted only at that exact path and only when empty."""
from __future__ import annotations

import struct
import sys
from pathlib import Path

REQUIRED_CORE_EXPORTS = sorted([
    "PDA_Start", "PDA_StartWithEdition", "PDA_Status",
    "PDA_LuaShadowTest3", "PDA_LuaShadowTest5", "PDA_LuaShadowAbort",
])
EXPECTED_ASI = [
    "Stalker2/Binaries/Win64/PDAReadyASI.asi",
    "Stalker2/Binaries/Win64/PDANativeCore.dll",
    "Stalker2/Binaries/Win64/PDAShadowConfig.txt",
]
EXPECTED_UE4SS = [
    "Stalker2/Binaries/Win64/PDANativeCore.dll",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/enabled.txt",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/PDABootstrap.dll",
    "Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt",
]


def parse_pe(path: Path) -> dict:
    data = path.read_bytes()
    if len(data) < 0x40 or data[:2] != b"MZ":
        raise ValueError("missing MZ")
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe:pe + 4] != b"PE\x00\x00":
        raise ValueError("missing PE signature")
    machine, nsec, _ts, _psym, _nsym, opt_size, _chars = struct.unpack_from("<HHIIIHH", data, pe + 4)
    opt = pe + 24
    magic = struct.unpack_from("<H", data, opt)[0]
    if magic != 0x20B:
        raise ValueError("not PE32+")
    exp_rva, exp_size = struct.unpack_from("<II", data, opt + 112)
    imp_rva, imp_size = struct.unpack_from("<II", data, opt + 120)
    secs = []
    sec_off = opt + opt_size
    for i in range(nsec):
        off = sec_off + i * 40
        vsize, vaddr, rsize, rptr = struct.unpack_from("<IIII", data, off + 8)
        secs.append((vaddr, max(vsize, rsize), rptr, rsize))

    def r2o(rva: int) -> int:
        for va, sz, rp, rs in secs:
            if va <= rva < va + sz and rva - va < rs:
                return rp + rva - va
        raise ValueError(f"RVA 0x{rva:X} out of sections")

    def cstr(off: int) -> str:
        end = data.index(b"\x00", off)
        return data[off:end].decode("ascii", "replace")

    exports = []
    if exp_rva:
        eo = r2o(exp_rva)
        n_names = struct.unpack_from("<I", data, eo + 24)[0]
        names_rva = struct.unpack_from("<I", data, eo + 32)[0]
        names_off = r2o(names_rva)
        for i in range(n_names):
            nr = struct.unpack_from("<I", data, names_off + i * 4)[0]
            exports.append(cstr(r2o(nr)))
    imports = []
    if imp_rva:
        io = r2o(imp_rva)
        idx = 0
        while True:
            orig_thunk, _ts, _fwd, name_rva, first_thunk = struct.unpack_from(
                "<IIIII", data, io + idx * 20
            )
            if not orig_thunk and not name_rva and not first_thunk:
                break
            imports.append(cstr(r2o(name_rva)) if name_rva else "?")
            idx += 1
            if idx > 64:
                break
    return {
        "machine": machine,
        "magic": magic,
        "exports": sorted(exports),
        "imports": imports,
        "data": data,
    }


def ssp_guard_call_count(pe: dict) -> int:
    """Count direct calls to the self-contained __security_check_cookie body
    (expected byte signature: load cookie, cmp RCX, fail-fast int 0x29)."""
    data = pe["data"]
    pe_off = struct.unpack_from("<I", data, 0x3C)[0]
    nsec = struct.unpack_from("<H", data, pe_off + 6)[0]
    opt_size = struct.unpack_from("<H", data, pe_off + 20)[0]
    sec_off = pe_off + 24 + opt_size
    text = None
    for i in range(nsec):
        off = sec_off + i * 40
        name = data[off:off + 8].rstrip(b"\x00")
        if name != b".text":
            continue
        _vs, va, rs, rp = struct.unpack_from("<IIII", data, off + 8)
        text = (va, data[rp:rp + rs])
        break
    if text is None:
        return 0
    va, t = text
    guard_rvas = []
    for i in range(max(0, len(t) - 20)):
        if (t[i:i + 3] == b"\x48\x8b\x05"
                and t[i + 7:i + 17] == b"\x48\x39\xc1\x74\x08\xb9\x02\x00\x00\x00"
                and t[i + 17:i + 21] == b"\xcd\x29\xcc\xc3"):
            guard_rvas.append(va + i)
    if not guard_rvas:
        return 0
    guard = set(guard_rvas)
    calls = 0
    for i in range(max(0, len(t) - 5)):
        if t[i] != 0xE8:
            continue
        rel = struct.unpack_from("<i", t, i + 1)[0]
        if va + i + 5 + rel in guard:
            calls += 1
    return calls


def main() -> int:
    root = Path(sys.argv[1] if len(sys.argv) > 1 else "dist/native")
    errors: list[str] = []
    ok: list[str] = []

    def need(cond: bool, msg: str) -> None:
        if cond:
            ok.append(msg)
        else:
            errors.append(msg)

    core_path = root / "win64" / "PDANativeCore.dll"
    asi_path = root / "win64" / "PDAReadyASI.asi"
    boot_path = root / "win64" / "PDABootstrap.dll"
    for p in (core_path, asi_path, boot_path):
        need(p.is_file() and p.stat().st_size > 0, f"exists non-empty: {p}")
    if errors:
        for e in errors:
            print("FAIL:", e)
        return 1
    core = parse_pe(core_path)
    asi = parse_pe(asi_path)
    boot = parse_pe(boot_path)
    need(core["machine"] == 0x8664, "PDANativeCore is x64")
    need(asi["machine"] == 0x8664, "PDAReadyASI is x64")
    need(boot["machine"] == 0x8664, "PDABootstrap is x64")
    need(core["exports"] == sorted(REQUIRED_CORE_EXPORTS),
         f"core exports exact: {core['exports']}")
    for label, pe_obj in (("PDANativeCore.dll", core), ("PDAReadyASI.asi", asi), ("PDABootstrap.dll", boot)):
        ssp_calls = ssp_guard_call_count(pe_obj)
        need(ssp_calls >= 1,
             f"{label} has SSP guard routine and {ssp_calls} direct check call(s)")
    need("luaopen_PDABootstrap" in boot["exports"], "PDABootstrap exports luaopen_PDABootstrap")
    need("PDANativeCore.dll" in asi["imports"], "PDAReadyASI imports PDANativeCore.dll")
    blob = core["data"]
    for token in [b"PDA Native Core 1.2 Alpha 3", b"PDA_DISCOVERY_OK", b"PDA_ADAPTER=",
                  b"PDA_READY; unified native core", b"PDA_REFLECTION_NAMES_OK",
                  b"PDA_REFLECT_FUNCTION", b"PDA_ASSET_REGISTRY_OK", b"PDA_ASSET_LOADED",
                  b"SHADOW_QUEUED seconds=", b"SHADOW_REFUSE ", b"PDA_SHADOW_ABORTED",
                  b"PDA_DIAG state=", b"PDA_PREWARM_DEFER schedule_reject",
                  b"PDA_TICK_SLOT_REJECT count=", b"PDA_TICK_TIMEOUT_INFLIGHT",
                  b"PDA_CONFIG_PATH_REJECT", b"SHADOW_CONFLICT_SCHEDULE_TIMEOUT_EXIT_GAME",
                  b"PDA_DIAG_VIEW event=", b"PDA_DIAG_OPENVIEWS count=",
                  b"PDA_PERF event=", b"PDA_CONTEXT_LOST", b"PDA_SHADOW_SKIP real_open",
                  b"AUTO_SKIP existing_pda"]:
        need(token in blob, f"core marker: {token.decode()}")
    for forbidden in [b"PROFILE_SELECTED_GOG", b"PROFILE_SELECTED_STEAM", b"PROFILE_OK_SHA256",
                      b"BCryptOpenAlgorithmProvider"]:
        need(forbidden not in blob, f"no hardcoded EXE profile/bcrypt gate: {forbidden.decode()}")

    # Stage layouts (root Stalker2/ only, exact expected files, no sources/logs/zips).
    # An optional empty unique Vortex combo marker is allowed (PDAR-029/PDAR-031).
    combo_marker = "Stalker2/Binaries/Win64/PDAReadyComboMarker.pak"
    for stage_name, expected in (("stage-asi", EXPECTED_ASI), ("stage-ue4ss", EXPECTED_UE4SS)):
        stage = root / stage_name
        actual = sorted(p.relative_to(stage).as_posix() for p in stage.rglob("*") if p.is_file())
        expected_with_marker = sorted(expected + [combo_marker])
        need(actual == sorted(expected) or actual == expected_with_marker,
             f"{stage_name} exact layout (optional empty combo marker): {actual}")
        need(all(a.startswith("Stalker2/") for a in actual), f"{stage_name} root is Stalker2/")
        need(all(a.lower().endswith((".dll", ".asi", ".lua", ".txt")) or a == combo_marker for a in actual),
             f"{stage_name} only runtime files")
        if combo_marker in actual:
            marker = stage / combo_marker
            need(marker.is_file() and marker.stat().st_size == 0,
                 f"{stage_name} combo marker is empty")
    core_asi = root / "stage-asi/Stalker2/Binaries/Win64/PDANativeCore.dll"
    core_ue = root / "stage-ue4ss/Stalker2/Binaries/Win64/PDANativeCore.dll"
    need(core_asi.is_file() and core_ue.is_file() and core_asi.read_bytes() == core_ue.read_bytes(),
         "shared core DLL byte-identical in ASI and UE4SS editions")
    enabled = root / "stage-ue4ss/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/enabled.txt"
    need(enabled.is_file() and enabled.stat().st_size == 0, "UE4SS enabled.txt is empty marker")
    lua = (root / "stage-ue4ss/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua").read_text(encoding="utf-8")
    need('require, "PDABootstrap"' in lua or "require, 'PDABootstrap'" in lua,
         "UE4SS thin main.lua requires PDABootstrap")
    need("RegisterConsoleCommandHandler" in lua and "PDA_LuaShadowTest3" in lua
         and "PDA_LuaShadowTest5" in lua and "PDA_LuaShadowAbort" in lua,
         "UE4SS thin main.lua bridges console commands to native exports only")
    need("LoopAsync" not in lua and "ExecuteInGameThread" not in lua and "StaticFindObject" not in lua
         and "NotifyOnNewObject" not in lua and "LoadAsset" not in lua,
         "UE4SS thin main.lua has no Lua polling/engine/shadow logic")
    cfg = (root / "stage-ue4ss/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt").read_text(encoding="utf-8")
    for key in ("AutoShadow=1", "ShadowSeconds=3", "Diagnostics=0"):
        need(key in cfg.splitlines(), f"config contains {key}")

    if errors:
        print("NATIVE BUILD VERIFY: FAIL")
        for e in errors:
            print("  ERROR:", e)
        return 1
    print("NATIVE BUILD VERIFY: PASS")
    for line in ok:
        print("  OK:", line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
