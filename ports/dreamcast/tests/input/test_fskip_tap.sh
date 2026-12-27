#!/bin/sh
# Host check of the Frame Skip row (src/platform/dc_fskip_menu.c): pad input, a loaded save, a new save record. The controls (the pad read
# directly; the setting taken over from the setter's calls only, as on disc 8682dc014) must FAIL.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/test_fskip_tap.XXXXXX); trap 'rm -rf $T' EXIT
bld() { gcc -O1 -w -Isrc/platform -Isrc/mem -DFSKIP_SRC="\"$1\"" -o $2 tests/input/test_fskip_tap.c; }
bld "$(pwd)/src/platform/dc_fskip_menu.c" $T/t; $T/t
ctl() { # NAME PATTERN SED WANT
sed "$3; s,\"../mem/dc_csdarena.h\",\"dc_csdarena.h\"," src/platform/dc_fskip_menu.c > $T/m.c
grep -q "$2" $T/m.c || { echo "test_fskip_tap: control $1 did not apply"; exit 1; }
bld "$(pwd)/$T/m.c" $T/n
if $T/n > $T/out; then echo "test_fskip_tap: control ($1) passed: the test is blind"; exit 1; fi
grep -q "^test_fskip_tap: FAIL $4" $T/out && echo "test_fskip_tap: control ($1) FAILs as required"; }
ctl "pad read directly" 'pad_direct()' 's/= dc_rpc_pad_told()/= pad_direct()/' tap
ctl "setter only" 'fs_apply((int8_t)a1); return' 's/if (v != fs_seen) fs_apply(v);//; s/return __real_func_0047DB50(FS_PASS);/fs_apply((int8_t)a1); return __real_func_0047DB50(FS_PASS);/' load
