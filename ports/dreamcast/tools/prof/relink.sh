#!/bin/sh
# Relink a snapshot of the lead's build with replaced platform objects (before/after numbers for platform patches)
# WITHOUT touching build/. The link line is the Makefile's own: its variables (OBJS, VU1_OBJS, VU0_OBJS, GAME_WRAPS,
# KOS_LDFLAGS with the COLD linker script) are printed by make from a copy of the Makefile in a scratch directory
# whose src/ is a symlink to the port's (the port root is never made in).
#
#   tools/prof/relink.sh snap DIR            copy build/{obj,game objs,cold.ld,aica/sndfi_gen.o,vmu/*.o,config.stamp} to DIR
#   tools/prof/relink.sh link DIR OUT.elf [OVERRIDE_DIR]   (OVERRIDE_DIR/game/obj/<path>.o: game objects likewise)
#        OVERRIDE_DIR/<path>.o replaces DIR/obj/<path>.o (e.g. OVERRIDE_DIR/platform/dc_stackguard.o); writes OUT.elf
#        and, for COLD=1 snapshots, OUT.cold (the .cold section = the disc's COLD.BIN of this ELF)
#        Every input must exist in the snapshot or OVERRIDE_DIR (checked before linking).
# Whole-game link: run under  MEMGUARD_EXCL=gamelink tools/memguard.sh 2500 tools/prof/relink.sh link ...
set -e
cd "$(dirname "$0")/../.."
P=$(pwd)
. ./env.sh >/dev/null 2>&1
cmd=$1; D=$2
case "$cmd" in
snap)
  if pgrep -f 'tools/gamel[i]nk\.py' >/dev/null; then echo "relink: gamelink is running; retry when the build has finished" >&2; exit 1; fi
  rm -rf "$D"; mkdir -p "$D/game" "$D/aica"
  cp -a build/obj "$D/obj"
  cp -a build/game/obj "$D/game/obj"
  cp -a build/game/objs.list build/game/stubs.o build/game/fnptr.o build/game/wide_ind.o build/game/syms.ld "$D/game/"
  cp -a build/cold.ld "$D/" 2>/dev/null || true
  cp -a build/aica/sndfi_gen.o "$D/aica/"
  # other generated objects outside build/obj named by the link line (b21+: vmu/vmuicon_gen.o)
  for g in build/vmu/*.o; do [ -f "$g" ] && { mkdir -p "$D/vmu"; cp -a "$g" "$D/vmu/"; }; done
  cp -a build/config.stamp "$D/"
  cp -a Makefile "$D/Makefile"
  cp -a build/unleashed.elf "$D/lead.elf"
  sed "s#$P/build/game/obj/#$P/$D/game/obj/#g; s#^build/game/obj/#$P/$D/game/obj/#" "$D/game/objs.list" > "$D/game/objs.snap.list"
  if grep -q "$P/build/game/obj/\|^build/game/obj/" "$D/game/objs.snap.list"; then echo "relink: objs.list rewrite failed" >&2; exit 1; fi
  echo "relink: snapshot $D ($(cat "$D/config.stamp"))"
  ;;
link)
  OUT=$3; OV=$4
  T=$(mktemp -d "${TMPDIR:-/tmp}/relink.XXXXXX")
  # the snapshot's Makefile (link line of the snapshot's build); RELINK_MAKEFILE for snapshots taken before it was
  # saved (e.g. `git show <build commit>:ports/dreamcast/Makefile`); the tree's only as a last resort
  MK=${RELINK_MAKEFILE:-$D/Makefile}; [ -f "$MK" ] || MK=Makefile
  echo "relink: link line from $MK"
  ln -s "$P/src" "$T/src"; cp "$MK" "$T/Makefile"
  printf '\nprint-link:\n\t@echo "OBJS=$(OBJS)"; echo "VU1=$(VU1_OBJS)"; echo "VU0=$(VU0_OBJS)"; echo "WRAPS=$(GAME_WRAPS)"; echo "LDF=$(KOS_LDFLAGS)"\n' >> "$T/Makefile"
  VARS=$(cat "$D/config.stamp")
  # shellcheck disable=SC2086
  make -s -C "$T" -f Makefile $VARS print-link > "$T/vars.txt"
  get() { sed -n "s/^$1=//p" "$T/vars.txt"; }
  OBJS=""; for o in $(get OBJS) $(get VU1) $(get VU0); do
    r=${o#build/obj/}
    if [ "$r" != "$o" ] && [ -n "$OV" ] && [ -f "$OV/$r" ]; then OBJS="$OBJS $OV/$r"; echo "relink: override $r"
    elif [ "$r" != "$o" ]; then OBJS="$OBJS $D/obj/$r"
    else OBJS="$OBJS $D/${o#build/}"; fi
  done
  for o in $OBJS; do [ -f "$o" ] || { echo "relink: missing input $o (snapshot older than the link line?)" >&2; exit 1; }; done
  WR=""; for w in $(get WRAPS); do WR="$WR -Wl,--wrap=$w"; done
  LDF=$(get LDF)
  # cold.ld names game and VU1 objects by path (ld opens a named file that is not already an input): point them at
  # the snapshot, or ld loads build/'s copies as well (multiple definitions)
  if grep -q 'COLD=1' "$D/config.stamp"; then
    sed "s#\"$P/build/game/obj/#\"$P/$D/game/obj/#; s#\"build/obj/vu1/#\"$D/obj/vu1/#" "$D/cold.ld" > "$T/cold.ld"
    if grep -q "\"$P/build/\|\"build/" "$T/cold.ld"; then echo "relink: cold.ld rewrite incomplete" >&2; exit 1; fi
    LDF=$(echo "$LDF" | sed "s#$KOS_BASE/utils/ldscripts/shlelf.xc#$T/cold.ld#")
  fi
  # game objects: OVERRIDE_DIR/game/obj/<path>.o replaces the snapshot's game/obj/<path>.o (objs list and cold.ld)
  GL="$D/game/objs.snap.list"
  if [ -n "$OV" ] && [ -d "$OV/game/obj" ]; then
    python3 - "$P/$D/game/obj/" "$(cd "$OV" && pwd)/game/obj/" "$GL" "$T" <<'EOF'
import os, sys
snap, ov, gl, t = sys.argv[1:]
rel = [os.path.relpath(os.path.join(r, f), ov) for r, _, fs in os.walk(ov) for f in fs if f.endswith('.o')]
lst = open(gl).read().split('\n'); idx = {l: k for k, l in enumerate(lst)}
for r in rel:
    if snap + r not in idx: sys.exit('relink: game override not in the snapshot: ' + r)
    lst[idx[snap + r]] = ov + r
open(os.path.join(t, 'objs.list'), 'w').write('\n'.join(lst))
cl = os.path.join(t, 'cold.ld')
if os.path.exists(cl):
    s = open(cl).read()
    for r in rel: s = s.replace('"' + snap + r + '"', '"' + ov + r + '"')
    open(cl, 'w').write(s)
print('relink: %d game objects overridden' % len(rel))
EOF
    GL="$T/objs.list"
  fi
  # shellcheck disable=SC2086
  KOS_LDFLAGS="$LDF" kos-c++ -o "$OUT" $OBJS @"$GL" "$D/game/stubs.o" "$D/game/fnptr.o" \
    "$D/game/wide_ind.o" "$D/game/syms.ld" $WR
  if grep -q 'COLD=1' "$D/config.stamp"; then sh-elf-objcopy -O binary -j .cold "$OUT" "${OUT%.elf}.cold"; fi
  rm -rf "$T"
  echo "relink: $OUT"
  ;;
*) sed -n '2,12p' "$0"; exit 2;;
esac
