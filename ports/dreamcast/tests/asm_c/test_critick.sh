#!/bin/sh
# CRI server ticks only when they have work (src/platform/dc_critick.c) against the original middleware, interpreted
# (tests/asm_c/critick: sim.c, ee.h):
#   sessions: the same API calls with the original vblank waker and with the skip: call results, everything sent to the
#             sound side, stream states and the CRI memory of every frame must be equal
#   states:   a state the skip accepts must be one on which the original tick does nothing
#   mutants:  each condition left out and each step of a skipped tick left out must be caught by one of the two
# usage (from ports/dreamcast): sh tests/asm_c/test_critick.sh   (STATES="a.st b.st": memory images of real runs, mkstate.py;
#   CASES / SEEDS: more of them; MUTANTS=0 leaves the mutants out)
cd "$(dirname "$0")/../.."
S=$(realpath ../../orig/SLUS_218.46 2>/dev/null); [ -n "$S" ] && [ -e "$S" ] || S=$SLUS
[ -e "$S" ] || { echo "test_critick: SKIP (no ../../orig/SLUS_218.46)"; exit 0; }
D=$PWD/tests/asm_c/critick; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; r=0
sed 's/register uint32_t z __asm__("r0") = 0;/uint32_t z = 0;/; s/__asm__ __volatile__("movca.l r0,@%1" : : "z"(z), "r"(d) : "memory");/d[0] = z;/' src/platform/dc_rna.c > $T/rna.c
bld() {   # OUT MAIN CRITICK_SRC
  gcc -O1 -w -fno-strict-aliasing -I$D/host -I$D -Isrc -Isrc/platform -Isrc/aica -DSLUS="\"$S\"" -DRNA_SRC="\"$T/rna.c\"" \
    -DADXT_SRC="\"$PWD/src/aica/cri_adxt_dc.c\"" -DCRITICK_SRC="\"$3\"" $D/$2 -o $T/$1 -lm || exit 1; }
bld ses sessions.c $PWD/src/platform/dc_critick.c; bld st states.c $PWD/src/platform/dc_critick.c
one() {   # BIN SEED FRAMES ORIGINAL: 0 = both modes equal and complete
  $T/$1 1 $2 $3 $T/l1 $4 > $T/o1 2>&1; [ -e $T/ref.$2.$4 ] || $T/ses 0 $2 $3 $T/ref.$2.$4 $4 > $T/o0 2>&1
  cmp -s $T/ref.$2.$4 $T/l1 && tail -1 $T/l1 | grep -q '^end'; }
for x in 0:0 $(for s in ${SEEDS:-1 2 3 4 5 6}; do echo $s:0 $s:1; done); do
  if one ses ${x%:*} 400 ${x#*:}; then echo "session $x equal:$(tail -1 $T/o1 | cut -d: -f2-);$(grep "^slots" $T/o1)"; else echo "session $x DIFFERS: $(tail -1 $T/o1)"; r=1; fi
done
$T/st ${CASES:-3000} $STATES || r=1
# control: slots taken without the notes of the create functions must be seen (sim.c onslot())
if NOHOOK=1 $T/ses 1 1 60 $T/l1 1 > $T/o1 2>&1; then echo "creates without their notes: NOT SEEN"; r=1; else echo "creates without their notes: $(tail -1 $T/o1)"; fi
# control: the create functions run, but leave no note: the stream created last must be missed
sed 's/making++; making_stale = 1;/making++;/; s/making_stale = 1; making--;/making--;/' src/platform/dc_critick.c > $T/nonote.c
if [ $(grep -c 'making_stale = 1;' $T/nonote.c) -ge $(grep -c 'making_stale = 1;' src/platform/dc_critick.c) ]; then echo "control without a note did not apply"; r=1; fi
bld nn sessions.c $T/nonote.c
if $T/nn 1 1 60 $T/l1 1 > $T/o1 2>&1; then echo "a create function without a note: NOT SEEN"; r=1; else echo "a create function without a note: $(tail -1 $T/o1)"; fi
if [ "$MUTANTS" != 0 ]; then
  python3 $D/mutants.py $T/all.c src/platform/dc_critick.c || exit 1
  bld stm states.c $T/all.c; bld sesm sessions.c $T/all.c
  $T/stm ${MCASES:-50000} $STATES > $T/m 2>/dev/null; echo "states catch $(grep KILLED $T/m | sed 's/ (stops)//' | sort -u | wc -l) mutants"
  grep '^ALIVE' $T/m > $T/alive
  # known: caution only. No run tells these from the real one: the state is also seen by another condition, or the servers do
  # nothing then either (a lock held, a pass under way). Without them there would be fewer ticks, never more.
  cat > $T/known <<'K'
zero 0x00784CE8
zero 0x00784D24
zero 0x00784DD8
zero 0x00784DDC
zero 0x00784D20
zero 0x007A2320
zero 0x0078E250
zero 0x0078E684
zero 0x0078D19C
zero 0x00783FF8
zero 0x00791270
adxt status 5
stm 3
adxt b2
rna S8(h + 0x52) != S8(h + 0x53)
rna U16(h + 0x50) == 0x100
rna U16(h + 0x50) == 1)
aixp 2
aixp stm
aixt 2
cdv
stm reading
stm 4B
manual servers
started
K
  echo 'dtx reply' >> $T/known      # not caution: 0x6B8F98 hands the entries on. No session has a reply with entries while all else is idle, the states never make one
  [ -n "$STATES" ] || printf '%s\n' 'dec 3' 'sjd ac' dtr >> $T/known      # caught from memory images of real runs only
  X="0:0 1:0 2:1 3:1 5:1"; k=0
  for x in $X; do MUT=0; export MUT; one sesm ${x%:*} 400 ${x#*:} || { echo "copy 0 differs in session $x"; r=1; }; done      # the unchanged copy
  i=$(python3 -c 'import re,sys; n = re.findall(r"\"([^\"]*)\"", re.search(r"mutname\[\] = \{(.*?)\};", open(sys.argv[1]).read(), re.S)[1]); print(n.index("rna W(h + 0x38) != W(h + 0x3C)"))' $T/all.c)
  MUT=$i; export MUT; if one sesm 1 400 0; then echo "sessions do not see an unsent rate"; r=1; else echo "sessions: an unsent rate left out is caught"; fi
  while read -r _ i n; do
    if grep -qxF "$n" $T/known; then k=$((k + 1)); continue; fi
    MUT=$i; c=; for x in $X; do one sesm ${x%:*} 400 ${x#*:} || { c=$x; break; }; done
    if [ -n "$c" ]; then echo "mutant '$n' caught by session $c"; else echo "mutant '$n' NOT CAUGHT"; r=1; fi
  done < $T/alive
  unset MUT; echo "$k mutants alive, all known"
fi
[ $r = 0 ] && echo "test_critick: PASS" || echo "test_critick: FAIL"; exit $r
