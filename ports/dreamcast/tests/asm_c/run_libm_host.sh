#!/bin/sh
# run_libm_host.sh MASKS OUT: translate the newlib libm double wrappers 0x67B3C8..0x67B470 (`j __ieee754_*`,
# fp-bit) with the tree mips2c and MASKS (tests/asm_c/closure_host.py), compile them for the host
# (closure_rt.cpp) and run tests/asm_c/libm_host.cpp (results vs the host libm).
cd "$(dirname "$0")/../.." || exit 2
M=$1; O=$2
rm -rf $O/u $O/asm; mkdir -p $O/o
~/src/venv/bin/python tests/asm_c/closure_host.py $M $O func_0067B3C8 func_0067B3E0 func_0067B3F8 func_0067B410 func_0067B428 func_0067B458 func_0067B470 || exit 2
F="-O1 -w -fno-strict-aliasing -fwrapv -Itests/asm_c"
rm -f $O/o/*.o
ls $O/u/*.cpp | xargs -P 2 -I{} sh -c "g++ $F -c {} -o $O/o/\$(basename {} .cpp).o" || exit 2
g++ $F -c $O/tab.cpp -o $O/o/tab.o && g++ $F -c tests/asm_c/closure_rt.cpp -o $O/closure_rt.o \
  && g++ $F -c tests/asm_c/libm_host.cpp -o $O/libm_host.o \
  && g++ -no-pie -Wl,-Ttext-segment=0x40000000 -o $O/libm_host $O/o/*.o $O/closure_rt.o $O/libm_host.o || exit 2
$O/libm_host
