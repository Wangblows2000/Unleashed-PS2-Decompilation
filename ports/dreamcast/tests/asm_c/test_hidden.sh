#!/bin/sh
# Host test of the hidden lists' look-up (src/platform/dc_hidden.c) against the lists the table was made of; changed copies must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_hidden.sh
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/test_hidden.XXXXXX); trap 'rm -rf $T' EXIT
python3 -B tests/asm_c/test_hidden.py $T/cases
build() { gcc -O2 -Wall -Wextra -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000 -DDC_NOSTATS -Isrc/platform -o $2 tests/asm_c/test_hidden.c $1; }
build src/platform/dc_hidden.c $T/t; $T/t $T/cases
neg() {
  sed "$2" src/platform/dc_hidden.c > $T/mut.c
  if cmp -s src/platform/dc_hidden.c $T/mut.c; then echo "test_hidden: control ($1) did not apply"; exit 1; fi
  if build $T/mut.c $T/m && ! $T/m $T/cases > $T/out 2>&1; then echo "test_hidden: control ($1) fails as required"; else echo "test_hidden: control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "cell bit" 's/if (r\[a\].cell\[i >> 5\] >> (i \& 31u) \& 1u) return/return/'
neg "sign of a place" 's/return (uint32_t)(i - ((float)i > v));/return (uint32_t)i;/'
neg "hiders not asked" 's/hd.live = hd.now \&\& hd_live(.*;/hd.live = hd.now != 0;/'
neg "part switched off" 's/ || !B(c + 0x28)//'
neg "part without a model" 's/ || !W(c + 0x194)//'
neg "part freed" 's/W(c + 0x1C) != HD_VTCHIP || //'
neg "part animated" 's/!(W(c + 0x24) \& 3u) \&\& //'
neg "part on a path" 's/(int32_t)W(c + 0x40) < 0 \&\& //'
neg "place kept for another table" 's/hd.now = 0; hd.cx = ~0u; hd.pic/hd.pic/'
neg "other stage's part" 's/(W(c + 0x174) \& 0xFFFFFFu) == hd.name\[1\]/1/'
neg "rings of another table" 's/ \&\& W(r + 4) == hd.check//'
neg "ring that moved" 's/if (i >= rg.n || !rg_at(p, i))/if (i >= rg.n)/'
neg "ring of another class" 's/W(ring + 0x1C) != RG_VT || //'
neg "rings' hiders not asked" 's/rg.live = rg.now \&\& hd_live(.*;/rg.live = rg.now != 0;/'
neg "rings asked late" 's/if (rg.n \&\& !rg_seen()) rg_look(e);//'
neg "rings to skip" 's/i += p\[0\];/i += p[0] + 1u;/'
neg "rings of another view" 's/rg.pic == dc_nncull_pic \&\& W(HD_VIEW + 48) == .*; }/rg.pic == dc_nncull_pic; }/'
neg "larger ring" 's/!(FL(ring + 0x1A4) <= rg.large)/0/'
