#!/bin/sh
# Byte attribution of mips2c output constructs on the code-size sample (308 units, build-sh4/csz/list.txt).
# Each variant is a directory of translated units under $O (default build-sh4/csz4):
#   base     tools/prof/csz_m2c.py output of the tree translator (MIPS2C_TRACE=1, MIPS2C_ARGSP=sel)
#   <patch>  csz_m2c.py output of a patched translator (e.g. p1 = mips2c_cmp32.patch), prepared by the caller
#   sed variants made here from base (NOT behaviour-preserving; each removes one construct to price it):
#     zext     (u64)(s64)(s32) -> (u64)(u32): price of the sign extension of 32-bit results
#     resolve  mips_resolve[_w](r_jt) call -> plain cast: price of the run-time resolve call per indirect call
#     nof      8+8-argument calls pass no float arguments: price of f12..f19 marshalling (incl. keeping them live)
#     args4    8+8-argument calls pass a0..a3 only: price of the float AND stack (t0..t3) arguments
#   name=src:zext  sed zext variant of another prepared dir (e.g. p1zext=p1:zext)
# Compiled with gamelink's translated-unit flags, CSZ_JOBS (default 2) jobs, niced, under memguard; prints .text per
# variant over the units it holds (base summed over the same units).
# usage (from ports/dreamcast): nice -n 10 tools/memguard.sh 1500 sh tools/prof/csz_attr.sh [VARIANT ...]
set -e
cd "$(dirname "$0")/../.."
. ./env.sh >/dev/null 2>&1
O=${CSZ_OUT:-build-sh4/csz4}; [ $# -gt 0 ] || set -- base zext resolve
V=""
for spec in "$@"; do
  v=${spec%%=*}; V="$V $v"
  [ -d $O/$v ] && continue   # an existing variant dir is kept (delete it to regenerate; may hold a unit subset)
  case $spec in
    *=*:zext) s=${spec#*=}; s=${s%:zext}; mkdir -p $O/$v
              for f in $O/$s/*.cpp; do sed 's/(u64)(s64)(s32)/(u64)(u32)/g' $f > $O/$v/$(basename $f); done;;
    zext) mkdir -p $O/zext; for f in $O/base/*.cpp; do sed 's/(u64)(s64)(s32)/(u64)(u32)/g' $f > $O/zext/$(basename $f); done;;
    nof|args4)   # price of the universal-ABI argument marshalling at 8+8 call sites (full masks, MIPS_FN, PTMF)
             T8='u32, u32, u32, u32, u32, u32, u32, u32'; F8='f32, f32, f32, f32, f32, f32, f32, f32'
             FA=', f12, f13, f14, f15, f16, f17, f18, f19'; IA=', (u32)r_t0, (u32)r_t1, (u32)r_t2, (u32)r_t3'
             if [ $v = nof ]; then TT="$T8"; DA="$FA"; else TT='u32, u32, u32, u32'; DA="$IA$FA"; fi
             mkdir -p $O/$v
             for f in $O/base/*.cpp; do
               sed -e "s/($T8, $F8)/($TT)/g" -e "s/u32, $T8, $F8)/u32, $TT)/g" -e "s/$DA)/)/g" $f > $O/$v/$(basename $f)
             done;;
    resolve) mkdir -p $O/resolve
             for f in $O/base/*.cpp; do
               sed -e 's/mips_resolve((u32)r_jt)/((void *)(uintptr_t)(u32)r_jt)/g' \
                   -e 's/mips_resolve_w((u32)r_jt, [^)]*)/((void *)(uintptr_t)(u32)r_jt)/g' $f > $O/resolve/$(basename $f)
             done;;
  esac
  [ -d $O/$v ] || { echo "csz_attr: no variant dir $O/$v"; exit 1; }
done
F="-c -Os -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -w -Isrc/game/include -I../../include"
for v in $V; do
  mkdir -p $O/o_$v
  ls $O/$v | xargs -P ${CSZ_JOBS:-2} -I{} sh -c "[ -f $O/o_$v/{}.o ] || kos-c++ $F $O/$v/{} -o $O/o_$v/{}.o 2>/dev/null || true"
done
for v in $V; do
  t=0; n=0; tb=0
  for f in $O/o_base/*.o; do
    b=$(basename $f); [ -f $O/o_$v/$b ] || continue
    t=$((t + $(sh-elf-size $O/o_$v/$b | awk 'NR==2{print $1}'))); tb=$((tb + $(sh-elf-size $f | awk 'NR==2{print $1}'))); n=$((n+1))
  done
  echo "csz_attr: $v $n units $t B (base on the same units $tb B, delta $((t - tb)) B)"
done
