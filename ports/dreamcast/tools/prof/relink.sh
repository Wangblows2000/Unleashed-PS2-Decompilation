#!/bin/sh
# Relink a snapshot of the lead's build with replaced platform objects (before/after numbers for platform patches)
# WITHOUT touching build/. The link line is the Makefile's own: its variables (OBJS, VU1_OBJS, VU0_OBJS, GAME_WRAPS,
# KOS_LDFLAGS with the COLD linker script) are printed by make from a copy of the Makefile in a scratch directory
# whose src/ is a symlink to the port's (the port root is never made in).
#
#   tools/prof/relink.sh snap DIR            copy build/{obj,game objs,cold.ld/.objs/.lnk,aica/sndfi_gen.o,vmu/*.o,config.stamp} to DIR
#   tools/prof/relink.sh link DIR OUT.elf [OVERRIDE_DIR]   (OVERRIDE_DIR/game/obj/<path>.o: game objects likewise)
#        OVERRIDE_DIR/<path>.o replaces DIR/obj/<path>.o (e.g. OVERRIDE_DIR/platform/dc_stackguard.o); writes OUT.elf
#        and, for .cold snapshots, OUT.cold (the .cold section = the disc's COLD.BIN of this ELF)
#        Every input must exist in the snapshot or OVERRIDE_DIR (checked before linking). RELINK_EXTRA="a.o b.o": objects
#        added to the link line (a new source file measured on an older snapshot). RELINK_COLD_LD=file: link with that
#        hot/cold split (coldsplit.py output for DIR/game/objs.snap.list) instead of DIR/cold.ld (its .objs and .lnk
#        farm next to it, as coldsplit.py writes them).
#        Game-text markers (Makefile GAMETEXT, b37+: obj/gametext/dc_gametext_{begin,end}.o) go around @objs.list as
#        in GAME_LINK; RELINK_GT="begin.o end.o" supplies them for an older snapshot. RELINK_SRC=dir: a src tree whose
#        globs match the snapshot (default: the port's src/; a link-line object missing from the snapshot whose source
#        is newer than the snapshot is skipped).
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
  cp -a build/cold.ld build/cold.hot.ld build/cold.placed "$D/" 2>/dev/null || true
  # cold.ld places cold game objects through the link farm build/cold.lnk (coldsplit.py); the link step rebuilds it
  # against the snapshot's objects
  [ -f build/cold.objs ] && cp -a build/cold.objs build/cold.lnk "$D/"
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
  ln -s "${RELINK_SRC:-$P/src}" "$T/src"; cp "$MK" "$T/Makefile"
  printf '\nprint-link:\n\t@echo "OBJS=$(OBJS)"; echo "VU1=$(VU1_OBJS)"; echo "VU0=$(VU0_OBJS)"; echo "WRAPS=$(GAME_WRAPS)"; echo "LDF=$(KOS_LDFLAGS)"; echo "GT=$(GAMETEXT)"\n' >> "$T/Makefile"
  VARS=$(cat "$D/config.stamp")
  # shellcheck disable=SC2086
  make -s -C "$T" -f Makefile $VARS print-link > "$T/vars.txt"
  get() { sed -n "s/^$1=//p" "$T/vars.txt"; }
  OBJS=""; for o in $(get OBJS) $(get VU1) $(get VU0); do
    r=${o#build/obj/}
    if [ "$r" != "$o" ] && [ -n "$OV" ] && [ -f "$OV/$r" ]; then OBJS="$OBJS $OV/$r"; echo "relink: override $r"
    elif [ "$r" != "$o" ] && [ ! -f "$D/obj/$r" ] && [ "$P/src/${r%.o}.c" -nt "$D/lead.elf" ]; then
      # the Makefile wildcards the live src/: a source file added after the snapshot is not part of its build
      echo "relink: skip $r (src/${r%.o}.c is newer than the snapshot)"
    elif [ "$r" != "$o" ]; then OBJS="$OBJS $D/obj/$r"
    else OBJS="$OBJS $D/${o#build/}"; fi
  done
  # RELINK_EXTRA: objects added to the link (a new platform file measured against an older snapshot)
  for o in ${RELINK_EXTRA:-}; do OBJS="$OBJS $o"; echo "relink: extra $o"; done
  for o in $OBJS; do [ -f "$o" ] || { echo "relink: missing input $o (snapshot older than the link line?)" >&2; exit 1; }; done
  WR=""; for w in $(get WRAPS); do WR="$WR -Wl,--wrap=$w"; done
  LDF=$(get LDF)
  # cold.ld names game and VU1 objects by path (ld opens a named file that is not already an input): point them at
  # the snapshot, or ld loads build/'s copies as well (multiple definitions)
  if [ -f "$D/cold.ld" ]; then
    # RELINK_COLD_LD: another split of the same objects (tests/mem/coldsplit.py on DIR/game/objs.snap.list, e.g. a
    # changed hot list) instead of the snapshot's cold.ld
    sed "s#\"$P/build/game/obj/#\"$P/$D/game/obj/#; s#\"build/obj/vu1/#\"$D/obj/vu1/#" "${RELINK_COLD_LD:-$D/cold.ld}" > "$T/cold.ld"
    if grep -q "\"$P/build/\|\"build/" "$T/cold.ld"; then echo "relink: cold.ld rewrite incomplete" >&2; exit 1; fi
    HL=${RELINK_COLD_LD:-$D/cold.ld}; HL=${HL%.ld}.hot.ld      # .hotdata, a script in front (Makefile COLD_LDF); a snapshot before 2026-12-24 has none
    if [ -f "$HL" ]; then cp "$HL" "$T/cold.hot.ld"; LDF=$(echo "$LDF" | sed "s#-T$KOS_BASE/utils/ldscripts/shlelf.xc#-Wl,-dT,$T/cold.ld -Wl,-T,$T/cold.hot.ld#")
    else LDF=$(echo "$LDF" | sed "s#$KOS_BASE/utils/ldscripts/shlelf.xc#$T/cold.ld#"); fi
  fi
  # game objects: OVERRIDE_DIR/game/obj/<path>.o replaces the snapshot's game/obj/<path>.o (objs list and cold.ld).
  # Farm cold.ld (coldsplit.py: SORT_BY_NAME over <ld>.lnk/<segment>/*): the link list is <ld>.objs and the farm is
  # rebuilt in the scratch dir, every link pointing at the snapshot's (or the override's) object.
  GL="$D/game/objs.snap.list"; CL=${RELINK_COLD_LD:-$D/cold.ld}
  if [ -f "$D/cold.ld" ] && grep -q '^    SORT_BY_NAME(' "$CL"; then FARM=${CL%.ld}.lnk; COBJS=${CL%.ld}.objs
    [ -d "$FARM" ] && [ -f "$COBJS" ] || { echo "relink: $CL places objects through $FARM + $COBJS (missing)" >&2; exit 1; }
  else FARM=; COBJS=; fi
  if [ -n "$FARM" ] || { [ -n "$OV" ] && [ -d "$OV/game/obj" ]; }; then
    OVA=; [ -n "$OV" ] && [ -d "$OV/game/obj" ] && OVA="$(cd "$OV" && pwd)/game/obj/"
    python3 - "$P/$D/game/obj/" "$OVA" "$GL" "$T" "$P/build/game/obj/" "${FARM:+$(cd "$FARM" && pwd)}" "$COBJS" <<'EOF'
import os, re, sys
snap, ov, gl, t, live, farm, cobjs = sys.argv[1:]
rel = [os.path.relpath(os.path.join(r, f), ov) for r, _, fs in os.walk(ov) for f in fs if f.endswith('.o')] if ov else []
rel_s = set(rel)
def obj(p):   # the snapshot's object for a path in the lead's tree (or the snapshot), the override first
    if p.startswith(live): p = snap + p[len(live):]
    if ov and p.startswith(snap) and p[len(snap):] in rel_s: p = ov + p[len(snap):]
    return p
lst = open(gl).read().split('\n'); idx = {l: k for k, l in enumerate(lst)}
for r in rel:
    if snap + r not in idx: sys.exit('relink: game override not in the snapshot: ' + r)
    lst[idx[snap + r]] = ov + r
if farm:   # link list = <ld>.objs (cold objects named by their link); the farm is rebuilt under the scratch dir
    cl = os.path.join(t, 'cold.ld'); s = open(cl).read()
    named = re.search(r'SORT_BY_NAME\((\S+)/s\d+/\*\)', s).group(1)   # the farm path as the script and .objs spell it
    tf = os.path.join(t, 'cold.lnk')
    for d in os.scandir(farm):
        os.makedirs(os.path.join(tf, d.name))
        for e in os.scandir(d.path): os.symlink(obj(os.readlink(e.path)), os.path.join(tf, d.name, e.name))
    lst = [tf + l[len(named):] if l.startswith(named + '/') else obj(l) for l in open(cobjs).read().split('\n')]
    for l in lst:
        if l and not os.path.exists(l): sys.exit('relink: missing input ' + l)
    open(cl, 'w').write(s.replace(named + '/', tf + '/'))
open(os.path.join(t, 'objs.list'), 'w').write('\n'.join(lst))
cl = os.path.join(t, 'cold.ld')
if os.path.exists(cl) and rel:
    s = open(cl).read()
    for r in rel: s = s.replace('"' + snap + r + '"', '"' + ov + r + '"')
    open(cl, 'w').write(s)
print('relink: %d game objects overridden%s' % (len(rel), ', cold farm rebuilt' if farm else ''))
EOF
    GL="$T/objs.list"
  fi
  # game-text markers around the game objects (GAME_LINK: $(word 1,$(GAMETEXT)) @objs.list $(word 2,$(GAMETEXT)))
  GT=${RELINK_GT:-}
  if [ -z "$GT" ]; then for o in $(get GT); do r=${o#build/obj/}
    if [ -n "$OV" ] && [ -f "$OV/$r" ]; then GT="$GT $OV/$r"; else GT="$GT $D/obj/$r"; fi; done; fi
  for o in $GT; do [ -f "$o" ] || { echo "relink: missing game-text marker $o" >&2; exit 1; }; done
  [ -n "$GT" ] && echo "relink: game-text markers$GT"
  # shellcheck disable=SC2086
  set -- $GT
  KOS_LDFLAGS="$LDF" kos-c++ -o "$OUT" $OBJS ${1:-} @"$GL" ${2:-} "$D/game/stubs.o" "$D/game/fnptr.o" \
    "$D/game/wide_ind.o" "$D/game/syms.ld" $WR
  # the Makefile's check: a wrap nothing calls (vtable-only functions are named func_XXXXXXXX in fnptr.c)
  for w in $(get WRAPS); do echo "___wrap_$w"; done | LC_ALL=C sort -u > "$T/wraps.want"
  MISS=$(sh-elf-nm "$OUT" | awk '{ print $NF }' | LC_ALL=C sort -u | LC_ALL=C comm -23 "$T/wraps.want" -)
  [ -z "$MISS" ] || { echo "relink: GAME_WRAPS nothing calls:" $MISS >&2; rm -f "$OUT"; exit 1; }
  if [ -f "$D/cold.ld" ]; then sh-elf-objcopy -O binary -j .cold "$OUT" "${OUT%.elf}.cold"; fi
  rm -rf "$T"
  echo "relink: $OUT"
  ;;
*) sed -n '2,12p' "$0"; exit 2;;
esac
