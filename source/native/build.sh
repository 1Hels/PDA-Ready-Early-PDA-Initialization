#!/usr/bin/env bash
# Cross-build PDA Native Core 1.2 Alpha 1 and both thin loader editions.
# Requires: clang + lld-link (LLVM), runs on Linux CI and Git Bash.
set -euo pipefail
cd "$(dirname "$0")"
OUT="${1:-../../dist/native}"
mkdir -p "$OUT"
OUT="$(cd "$OUT" && pwd)"
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT
CFLAGS="-target x86_64-pc-windows-msvc -O2 -ffreestanding -fstack-protector-strong -fno-builtin -funwind-tables -fms-extensions -DPDA_NO_CRT -Wall -Wextra -Werror"
# Freestanding system-less DLLs (/nodefaultlib) have no CRT stack-cookie runtime;
# win_support.s provides a self-contained __security_cookie and
# __security_check_cookie (fail-fast on mismatch) for clang's MSVC SSP ABI.
# Explicit bounds validation remains required in all native code (see README).

for name in kernel32 user32 ntdll PDANativeCore; do
    lld-link /lib "/def:$name.def" /machine:x64 "/out:$WORK/$name.lib"
done

clang $CFLAGS -c pda_policy.c -o "$WORK/pda_policy.obj"
clang $CFLAGS -c pda_core.c -o "$WORK/pda_core.obj"
clang $CFLAGS -fno-stack-protector -c pda_security.c -o "$WORK/pda_security.obj"
for ssp_src in pda_core pda_asi_loader pda_ue4ss_loader; do
    clang $CFLAGS -S "$ssp_src.c" -o "$WORK/$ssp_src.s"
    grep -q '__security_cookie' "$WORK/$ssp_src.s"
    grep -q '__security_check_cookie' "$WORK/$ssp_src.s"
done
clang $CFLAGS -fno-stack-protector -S pda_security.c -o "$WORK/pda_security.s"
if grep -q '__security_check_cookie' "$WORK/pda_security.s"; then
    echo "pda_security.c must not be stack-protected" >&2
    exit 1
fi
clang -target x86_64-pc-windows-msvc -c win_support.s -o "$WORK/win_support.obj"

mkdir -p "$OUT/win64"
rm -f "$OUT/win64/PDANativeCore.dll" "$OUT/win64/PDAReadyASI.asi" "$OUT/win64/PDABootstrap.dll"
lld-link /dll /Brepro /entry:DllMain /nodefaultlib /machine:x64 /dynamicbase /nxcompat \
    "/out:$OUT/win64/PDANativeCore.dll" \
    "$WORK/pda_core.obj" "$WORK/pda_policy.obj" "$WORK/pda_security.obj" "$WORK/win_support.obj" \
    "$WORK/kernel32.lib" "$WORK/user32.lib" "$WORK/ntdll.lib"

clang $CFLAGS -c pda_asi_loader.c -o "$WORK/asi_loader.obj"
lld-link /dll /Brepro /entry:DllMain /nodefaultlib /machine:x64 /dynamicbase /nxcompat \
    "/out:$OUT/win64/PDAReadyASI.asi" \
    "$WORK/asi_loader.obj" "$WORK/pda_security.obj" "$WORK/win_support.obj" \
    "$WORK/PDANativeCore.lib" "$WORK/kernel32.lib" "$WORK/ntdll.lib"

clang $CFLAGS -c pda_ue4ss_loader.c -o "$WORK/ue4ss_loader.obj"
lld-link /dll /Brepro /entry:DllMain /nodefaultlib /machine:x64 /dynamicbase /nxcompat \
    "/out:$OUT/win64/PDABootstrap.dll" \
    "$WORK/ue4ss_loader.obj" "$WORK/pda_security.obj" "$WORK/win_support.obj" "$WORK/kernel32.lib" "$WORK/ntdll.lib"

STAGE_ASI="$OUT/stage-asi"
STAGE_UE4SS="$OUT/stage-ue4ss"
rm -rf "$STAGE_ASI" "$STAGE_UE4SS"
mkdir -p "$STAGE_ASI/Stalker2/Binaries/Win64"
cp "$OUT/win64/PDAReadyASI.asi" "$OUT/win64/PDANativeCore.dll" PDAShadowConfig.txt "$STAGE_ASI/Stalker2/Binaries/Win64/"
WIN_UE="$STAGE_UE4SS/Stalker2/Binaries/Win64"
MOD="$WIN_UE/ue4ss/Mods/PDALifecycleProbe"
mkdir -p "$MOD/Scripts"
cp "$OUT/win64/PDANativeCore.dll" "$WIN_UE/PDANativeCore.dll"
: > "$MOD/enabled.txt"
cp ue4ss_main.lua "$MOD/Scripts/main.lua"
cp "$OUT/win64/PDABootstrap.dll" "$MOD/Scripts/PDABootstrap.dll"
cp PDAShadowConfig.txt "$MOD/Scripts/ShadowConfig.txt"
cmp "$STAGE_ASI/Stalker2/Binaries/Win64/PDANativeCore.dll" "$WIN_UE/PDANativeCore.dll"
echo "NATIVE BUILD OK: $OUT"
