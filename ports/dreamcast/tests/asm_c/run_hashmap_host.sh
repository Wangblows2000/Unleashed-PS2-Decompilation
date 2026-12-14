#!/bin/sh
# run_hashmap_host.sh MASKS OUT: translate the u64-keyed map of the original binary (insert 0x5496A0, find 0x5495C0
# and their closure) with the tree mips2c and MASKS (tests/asm_c/closure_host.py), compile it for the host
# (closure_rt.cpp) and run tests/asm_c/hashmap_host.cpp (edge keys sharing their low word; 64-bit values).
cd "$(dirname "$0")/../.." || exit 2
M=$(cd "$(dirname $1)" && pwd)/$(basename $1); O=$2
rm -rf $O/u $O/asm; mkdir -p $O/o
~/src/venv/bin/python tests/asm_c/closure_host.py $M $O func_005496A0 func_005495C0 || exit 2
F="-O1 -w -fno-strict-aliasing -fwrapv -Itests/asm_c"
rm -f $O/o/*.o
ls $O/u/*.cpp | xargs -P 2 -I{} sh -c "g++ $F -c {} -o $O/o/\$(basename {} .cpp).o" || exit 2
g++ $F -c $O/tab.cpp -o $O/o/tab.o && g++ $F -c tests/asm_c/closure_rt.cpp -o $O/closure_rt.o \
  && g++ $F -c tests/asm_c/hashmap_host.cpp -o $O/hashmap_host.o \
  && g++ -no-pie -Wl,-Ttext-segment=0x40000000 -o $O/hashmap_host $O/o/*.o $O/closure_rt.o $O/hashmap_host.o || exit 2
$O/hashmap_host $M
