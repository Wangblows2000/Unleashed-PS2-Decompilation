#!/bin/sh
# Private flycast libretro core with the FPU event probe (fpsem_probe.h), for docs/ABI_AUDIT.md section 17.
# Reuses the objects of the local flycast build (FLYSRC/build-lr, read only); recompiles a patched copy of
# core/hw/sh4/interpr/sh4_interpreter.cpp (probe around every F-line opcode) and shell/libretro/option.cpp
# (FLYCAST_INTERP=1 -> interpreter), relinks into build-abi/fpsem/fly/. Run from ports/dreamcast:
#   sh tools/audit/fpsem/build_flycast.sh
# Use: FLYCAST_DIR=build-abi/fpsem/fly FLYCAST_INTERP=1 FPSEM_OUT=<file> tools/run_flycast.sh <image> <fields>
set -e
FLYSRC=${FLYSRC:-$HOME/src/flycast}; BL=$FLYSRC/build-lr
H=$(pwd)/tools/audit/fpsem; B=${FPSEM_FLY:-$(pwd)/build-abi/fpsem/fly}; mkdir -p $B
MG="$(pwd)/tools/memguard.sh"
I=$FLYSRC/core/hw/sh4/interpr/sh4_interpreter.cpp; O=$FLYSRC/shell/libretro/option.cpp
python3 - "$I" "$O" "$B" <<'PY'
import sys, re
i, o, b = sys.argv[1:4]
t = open(i).read()
old = '''	OpPtr[op](ctx, op);
	sh4cycles.executeCycles(op);'''
new = '''	if (__builtin_expect(fpsem::watch, 0)) fpsem::st(ctx, op);   // fpsem store watch (FPSEM_WATCH)
	if (__builtin_expect(fpsem::on && (op & 0xF000) == 0xF000, 0)) {   // fpsem probe (docs/ABI_AUDIT.md section 17)
		fpsem::pre(ctx, op); OpPtr[op](ctx, op); fpsem::post(ctx, op);
	} else
		OpPtr[op](ctx, op);
	sh4cycles.executeCycles(op);'''
assert t.count(old) == 1, 'sh4_interpreter.cpp: ExecuteOpcode anchor'
t = t.replace(old, new).replace('#include "../sh4_cycles.h"', '#include "../sh4_cycles.h"\n#include "fpsem_probe.h"', 1)
open(b + '/sh4_interpreter.cpp', 'w').write(t)
u = open(o).read()
old = 'Option<bool> DynarecEnabled("", true);'
assert u.count(old) == 1, 'option.cpp: DynarecEnabled anchor'
u = '#include <cstdlib>\n' + u.replace(old, 'Option<bool> DynarecEnabled("", getenv("FLYCAST_INTERP") == nullptr);   // fpsem: interpreter on demand')
open(b + '/option.cpp', 'w').write(u)
PY
F=$BL/CMakeFiles/flycast_libretro.dir/flags.make
DEF=$(sed -n 's/^CXX_DEFINES = //p' $F); INC=$(sed -n 's/^CXX_INCLUDES = //p' $F); FL=$(sed -n 's/^CXX_FLAGS = //p' $F)
for s in sh4_interpreter:$FLYSRC/core/hw/sh4/interpr option:$FLYSRC/shell/libretro; do
  n=${s%%:*}; d=${s#*:}
  eval "$MG 1200 /usr/bin/c++ $DEF $INC $FL -frounding-math -I$H -I$d -c $B/$n.cpp -o $B/$n.cpp.o"
done
L=$(cat $BL/CMakeFiles/flycast_libretro.dir/link.txt)
L=$(echo "$L" | sed -e "s| CMakeFiles/flycast_libretro.dir/core/hw/sh4/interpr/sh4_interpreter.cpp.o | $B/sh4_interpreter.cpp.o |" \
    -e "s| CMakeFiles/flycast_libretro.dir/shell/libretro/option.cpp.o | $B/option.cpp.o |" \
    -e "s|-Wl,--dependency-file=CMakeFiles/flycast_libretro.dir/link.d|-Wl,--dependency-file=$B/link.d|" \
    -e "s| -o flycast_libretro.so | -o $B/flycast_libretro.so |")
echo "$L" | grep -q "$B/sh4_interpreter.cpp.o" && echo "$L" | grep -q "$B/option.cpp.o" && echo "$L" | grep -q " -o $B/flycast_libretro.so " || { echo "build_flycast: link command substitution failed"; exit 1; }
(cd $BL && eval "$MG 1200 $L")
ln -sf ${FLYCAST_HEADLESS:-$HOME/Downloads/saturncast-linux-x64/flycast/flycast-headless} $B/flycast-headless
nm -D $B/flycast_libretro.so >/dev/null 2>&1 || true
strings $B/flycast_libretro.so | grep -q FPSEM_OUT && echo "build_flycast: $B/flycast_libretro.so (probe in)"
