#!/bin/sh
# run_sprintf_host.sh MASKS OUT: translate the original newlib sprintf closure (0x681230 -> _vfprintf_r, libgcc2
# __udivdi3 / __umoddi3, dtoa) with the tree mips2c and MASKS (tests/asm_c/closure_host.py), compile it for the host
# (closure_rt.cpp) and run tests/asm_c/sprintf_host.cpp (integer conversions vs the host snprintf).
cd "$(dirname "$0")/../.." || exit 2
M=$1; O=$2
rm -rf $O/u $O/asm; mkdir -p $O/o
~/src/venv/bin/python tests/asm_c/closure_host.py $M $O func_00681230 || exit 2
F="-O1 -w -fno-strict-aliasing -fwrapv -Itests/asm_c"
rm -f $O/o/*.o
ls $O/u/*.cpp | xargs -P 2 -I{} sh -c "g++ $F -c {} -o $O/o/\$(basename {} .cpp).o" || exit 2
g++ $F -c $O/tab.cpp -o $O/o/tab.o && g++ $F -c tests/asm_c/closure_rt.cpp -o $O/closure_rt.o \
  && g++ $F -c tests/asm_c/sprintf_host.cpp -o $O/sprintf_host.o \
  && g++ -no-pie -Wl,-Ttext-segment=0x40000000 -o $O/sprintf_host $O/o/*.o $O/closure_rt.o $O/sprintf_host.o || exit 2
$O/sprintf_host
