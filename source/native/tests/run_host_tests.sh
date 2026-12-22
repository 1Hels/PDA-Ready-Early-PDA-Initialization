#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT
cc -O2 -Wall -Wextra -Werror -std=c11 test_policy.c ../pda_policy.c -o "$WORK/test_policy"
"$WORK/test_policy"
