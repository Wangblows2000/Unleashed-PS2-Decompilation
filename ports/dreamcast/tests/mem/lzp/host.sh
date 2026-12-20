#!/bin/sh
# Host test of the COLD.BIN page codec: tests/mem/lzp/host.sh [PLAIN_COLD.BIN] [OUT]
# Packs a synthetic image (tests/mem/lzp/host.c gen: in-place hazards) and, if given, the real COLD.BIN with
# src/mem/tools/coldlz.c, then reads every page back through src/mem/dc_lzp.c (ASan + UBSan, exactly 64 KiB frames).
# Mutants of the reader and the packer must FAIL: the test sees each fault.
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../../.." && pwd); cd "$PORT"
REAL=${1:+$(realpath "$1")}; O=${2:-build-tests/lzp}; mkdir -p $O; O=$(realpath $O)
SAN="-fsanitize=address,undefined -fno-sanitize-recover=all -g"; export ASAN_OPTIONS=detect_leaks=0
build() {   # build TAG READER_SRC PACKER_SRC
  cc -O2 -Wall -Wextra -o $O/coldlz_$1 $3
  cc -O1 $SAN -Wall -Wextra -I$T/inc -o $O/host_$1 $T/host.c $2
}
run() {     # run TAG -> 0 = every image read back exactly
  rr=0
  for img in $O/synth.bin $REAL; do
    $O/coldlz_$1 $img $O/img_$1.clz > $O/pack_$1.txt 2>&1 || { rr=1; continue; }
    $O/host_$1 check $img $O/img_$1.clz > $O/check_$1.txt 2>&1 || rr=1
  done
  return $rr
}
build ok src/mem/dc_lzp.c src/mem/tools/coldlz.c
$O/host_ok gen $O/synth.bin
r=0
if run ok; then
  for img in $O/synth.bin $REAL; do
    $O/coldlz_ok $img $O/show.clz | sed 's/^/  /'
    $O/host_ok check $img $O/show.clz | grep -v '^cold: lzp' | sed 's/^/  /'
  done
  echo "lzp host: PASS"
else
  grep -v '^cold: lzp' $O/check_ok.txt | head; cat $O/pack_ok.txt; echo "lzp host: FAIL"; r=1
fi
# every file the codec includes by a quoted path, transitively (src/-relative), so a mutant copy compiles as the original
QDEPS=$(python3 - src/mem/dc_lzp.c src/mem/tools/coldlz.c <<'PY'
import os, re, sys
todo, seen = [os.path.normpath(f) for f in sys.argv[1:]], set()
while todo:
    f = todo.pop()
    if f in seen or not os.path.exists(f): continue
    seen.add(f)
    todo += [os.path.normpath(os.path.join(os.path.dirname(f), m)) for m in re.findall(r'^\s*#\s*include\s+"([^"]+)"', open(f).read(), re.M)]
print(' '.join(sorted(seen)))
PY
)
# mutants: NAME FILE sed-expression (applied to a copy of FILE; the other file stays original)
mut() {
  for f in $QDEPS; do mkdir -p $O/m_$1/$(dirname $f); cp $f $O/m_$1/$f; done
  sed -i "$3" $O/m_$1/$2
  if cmp -s $O/m_$1/$2 $2; then echo "mutant $1: IDENTICAL (sed did not apply)"; r=1; return; fi
  rd=src/mem/dc_lzp.c; pk=src/mem/tools/coldlz.c
  case $2 in *coldlz.c) pk=$O/m_$1/$2;; *) rd=$O/m_$1/$2;; esac
  build $1 $rd $pk 2>/dev/null || { echo "mutant $1: does not compile"; r=1; return; }
  if run $1; then echo "mutant $1: NOT DETECTED"; r=1; else echo "mutant $1: detected"; fi
}
mut noside      src/mem/dc_lzp.c   's/const uint8_t \*stop = side \&\& ilen > DC_LZP_SIDE ? iend - DC_LZP_SIDE : NULL;/const uint8_t *stop = NULL; side = NULL;/'
mut frontread   src/mem/dc_lzp.c   's/rd(f, page_sct(page), nsct, fr + DC_LZP_PAGE - nsct \* 2048, urgent)/rd(f, page_sct(page), nsct, fr, urgent)/'
mut memcpymatch src/mem/dc_lzp.c   's/else if (off >= 2) cpy2(op, m, M);/else if (off >= 2) memcpy(op, m, M);/'
mut notail      src/mem/dc_lzp.c   's/    if (len < DC_LZP_PAGE) memset(fr + len, 0, DC_LZP_PAGE - len);/    ;/'
mut noindexchk  src/mem/dc_lzp.c   's/if (idx\[p\].sct != s || !cs/if (!cs/'
mut stageoff    src/mem/dc_lzp.c   's/b += pn \* 2048; continue; }/continue; }/'
mut noinplace   src/mem/tools/coldlz.c 's/ok = inplace_ok(cbuf, cs, len) \&\& /ok = 1 || /'
mut nopad       src/mem/tools/coldlz.c 's/memcpy(blk\[p\] + cn \* 2048 - cs, cbuf, cs);/memcpy(blk[p], cbuf, cs);/'
[ $r = 0 ] && echo "lzp host test: PASS" || echo "lzp host test: FAIL"
exit $r
