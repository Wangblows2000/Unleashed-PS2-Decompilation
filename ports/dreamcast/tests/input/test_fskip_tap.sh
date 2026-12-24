#!/bin/sh
# Host check of the Frame Skip row's pad input (src/platform/dc_fskip_menu.c). The control (reads the pad directly) must FAIL.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/test_fskip_tap.XXXXXX); trap 'rm -rf $T' EXIT
bld() { gcc -O1 -w -Isrc/platform -Isrc/mem -DFSKIP_SRC="\"$1\"" -o $2 tests/input/test_fskip_tap.c; }
bld "$(pwd)/src/platform/dc_fskip_menu.c" $T/t; $T/t
sed 's/= dc_rpc_pad_told()/= pad_direct()/; s,"../mem/dc_csdarena.h","dc_csdarena.h",' src/platform/dc_fskip_menu.c > $T/m.c
grep -q 'pad_direct()' $T/m.c || { echo "test_fskip_tap: control did not apply"; exit 1; }
bld "$(pwd)/$T/m.c" $T/n
if $T/n > $T/out; then echo "test_fskip_tap: control (pad read directly) passed: the test is blind"; exit 1; fi
grep -q '^test_fskip_tap: FAIL tap' $T/out && echo "test_fskip_tap: control (pad read directly) FAILs as required"
