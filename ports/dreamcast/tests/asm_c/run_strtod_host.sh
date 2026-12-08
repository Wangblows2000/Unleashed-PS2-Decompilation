#!/bin/sh
# run_strtod_host.sh MASKS OUT [strtod_host args]: translate the original newlib strtod closure with the tree mips2c and
# MASKS (tests/asm_c/closure_host.py), compile it for the host (closure_rt.cpp) and run tests/asm_c/strtod_host.cpp.
# Default inputs: the decimal numbers of the subtitle timing script load_etc/movie_Subtitle_time_ms00.one (AFS 2265).
cd "$(dirname "$0")/../.." || exit 2
M=$1; O=$2; shift 2
[ $# -eq 0 ] && set -- -f assets/extracted/oneps2/raw/2265_Movie_Subtitle_ms_00.nut
rm -rf $O/u $O/asm; mkdir -p $O/o
~/src/venv/bin/python tests/asm_c/closure_host.py $M $O func_00682FF8 || exit 2
F="-O1 -w -fno-strict-aliasing -fwrapv -Itests/asm_c"
rm -f $O/o/*.o
ls $O/u/*.cpp | xargs -P 2 -I{} sh -c "g++ $F -c {} -o $O/o/\$(basename {} .cpp).o" || exit 2
g++ $F -c $O/tab.cpp -o $O/o/tab.o && g++ $F -c tests/asm_c/closure_rt.cpp -o $O/closure_rt.o \
  && g++ $F -c tests/asm_c/strtod_host.cpp -o $O/strtod_host.o \
  && g++ -no-pie -Wl,-Ttext-segment=0x40000000 -o $O/strtod_host $O/o/*.o $O/closure_rt.o $O/strtod_host.o || exit 2
$O/strtod_host "$@"
