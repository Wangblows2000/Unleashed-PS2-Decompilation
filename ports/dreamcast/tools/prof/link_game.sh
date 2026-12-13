#!/bin/sh
# tools/prof/link_game.sh [snapshot|link|gdi|all]  (default all)
# Profiling build of the game WITHOUT touching build/: copies the lead's compiled objects (read only) into
# build-sh4/snap/, links them with src/prof/dc_prof.c (auto-start constructor) mirroring the Makefile's final
# kos-c++ line plus a link map, and packages build-sh4/gdi with tools/make_gdi.py.
#   PROF_HZ (997), PROF_PERIOD (10000 ms): sample rate / dump window.   SRC (build): object source tree.
#   EXTRA_OBJS: extra objects linked before the game objects (e.g. asm_c replacement experiments).
# All steps under the memory cap:  tools/memguard.sh 2500 tools/prof/link_game.sh all
# Run:  OUT=build-sh4/run RAM32=1 WALL=300 TMO=320 tools/run_flycast.sh build-sh4/gdi/disc.gdi 18000
#       python3 tools/prof/symbolize.py build-sh4/run/serial.txt build-sh4/unleashed_prof.elf --map build-sh4/unleashed_prof.map
set -e
cd "$(dirname "$0")/../.."
. ./env.sh >/dev/null 2>&1
SRC=${SRC:-build}; D=build-sh4; S=$D/snap
step=${1:-all}

if [ "$step" = snapshot ] || [ "$step" = all ]; then
  if pgrep -f "tools/gamelink.py" >/dev/null || pgrep -fx "make.*" >/dev/null; then
    echo "link_game: a build is running in the port; retry when it has finished" >&2; exit 1; fi
  rm -rf "$S"; mkdir -p "$S/game"
  cp -a "$SRC/obj" "$S/obj"
  cp -a "$SRC/game/obj" "$S/game/obj"
  cp -a "$SRC/game/stubs.o" "$SRC/game/fnptr.o" "$SRC/game/syms.ld" "$SRC/game/objs.list" "$SRC/config.stamp" "$S/game/"
  # the data tree for the GDI (make_gdi reads it only); a real copy, the lead's asset stages may replace build/disc
  rm -rf "$D/disc"; cp -a "$SRC/disc_dev" "$D/disc" 2>/dev/null || cp -a "$SRC/disc" "$D/disc"
  rm -rf "$D/disc/PS2_MOV"
  P=$(pwd)
  sed "s#$P/$SRC/game/obj/#$P/$S/game/obj/#g" "$S/game/objs.list" > "$S/game/objs.snap.list"
  if grep -q "$P/$SRC/game/obj/" "$S/game/objs.snap.list"; then echo "link_game: objs.list rewrite failed" >&2; exit 1; fi
  echo "link_game: snapshot of $SRC taken ($(cat "$S/game/config.stamp"))"
fi

if [ "$step" = link ] || [ "$step" = all ]; then
  # build variables of the snapshot (DIAG/WATCH/SQCHECK decide the platform object set and the --wrap list)
  eval "$(sed 's/ /\n/g' "$S/game/config.stamp" | grep -E '^(DIAG|WATCH|SQCHECK)=' | sed "s/=\(.*\)/='\1'/")"
  OBJS=""
  for c in src/*.c src/platform/*.c; do
    case "$c" in src/platform/dc_diag_cd.c) [ "$DIAG" = 1 ] || continue;; esac
    o=$S/obj/${c#src/}; OBJS="$OBJS ${o%.c}.o"
  done
  VU1=$(sed -n 's/^VU1_UNITS *= *//p' Makefile)
  for u in $VU1; do OBJS="$OBJS $S/obj/vu1/$u.o"; done
  for u in vu0_gen_00 vu0_gen_tab; do OBJS="$OBJS $S/obj/vu0/$u.o"; done
  # GAME_WRAPS, evaluated like the Makefile from its own lists
  W="$(sed -n 's/^GAME_WRAPS = \([^$]*\).*/\1/p' Makefile)"
  [ "$DIAG" = 1 ] && W="$W $(sed -n 's/^GAME_WRAPS = [^$]*$(if $(filter 1,$(DIAG)),\(.*\))$/\1/p' Makefile)"
  [ -n "$WATCH" ] && W="$W $(sed -n 's/^WATCH_WRAPS = //p' Makefile)"
  [ -n "$SQCHECK" ] && W="$W $(sed -n 's/^GAME_WRAPS += $(if $(SQCHECK),\(.*\))$/\1/p' Makefile)"
  WR=""; for w in $W; do WR="$WR -Wl,--wrap=$w"; done
  kos-cc -O2 -Wall -Isrc -DDC_PROF_AUTO -DDC_PROF_HZ=${PROF_HZ:-997} -DDC_PROF_PERIOD=${PROF_PERIOD:-10000} \
    -c src/prof/dc_prof.c -o $D/dc_prof.o
  lnk() { kos-c++ -o $D/unleashed_prof.elf $OBJS $D/dc_prof.o $EXTRA_OBJS "$@" @$S/game/objs.snap.list $S/game/stubs.o \
    $S/game/fnptr.o $S/game/syms.ld $WR -Wl,-u,_game_fnptr -Wl,-Map=$D/unleashed_prof.map; }   # -u: keeps .fnptr_build (Makefile)
  # a previous ALLOW_MISSING run leaves build-sh4/missing.o: pass it in EXTRA_OBJS to skip the failing first link
  if ! lnk 2> $D/link.log; then
    # ALLOW_MISSING=1: a snapshot whose link fails only on undefined game functions gets loud traps for them, so the
    # profile can still be taken (a trap hit prints "PROF-MISSING <name>" and stops; the run is then invalid past it)
    [ "${ALLOW_MISSING:-0}" = 1 ] || { grep -m5 "error\|undefined" $D/link.log >&2; exit 1; }
    grep -o "undefined reference to \`[^']*'" $D/link.log | sed "s/.*\`\(.*\)'/\1/" | sort -u > $D/missing.txt
    { echo '#include <stdio.h>'; echo '#include <arch/arch.h>'
      while read -r m; do printf 'void %s(void) { printf("PROF-MISSING %s\\n"); arch_abort(); }\n' "$m" "$m"; done < $D/missing.txt
    } > $D/missing.c
    kos-cc -c $D/missing.c -o $D/missing.o
    lnk $D/missing.o
    echo "link_game: $(wc -l < $D/missing.txt) undefined game functions trapped (build-sh4/missing.txt)"
  fi
  echo "link_game: $D/unleashed_prof.elf (wraps:$W)"
fi

if [ "$step" = gdi ] || [ "$step" = all ]; then
  # code pointers in PSDATA.BIN belong to one link (Makefile PSDATA.BIN rule): patch them for this ELF
  python3 tools/make_psdata.py --z $SRC/psdata.bin $D/disc/PSDATA.BIN --fnptr $D/unleashed_prof.elf
  python3 tools/make_gdi.py $D/unleashed_prof.elf $D/disc $D/gdi
fi
