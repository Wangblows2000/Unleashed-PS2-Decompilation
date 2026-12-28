#!/bin/bash
# tests/sh4/skin_cu2.sh: colours that need no lights (dc_strip.c flat, fill, cu, cu_two: cut out of the source) against dc_skin_c for both layers and dc_lit_c, on the interpreter: colour
# matrices equal, one element apart, without light columns, constants from 0 to beyond a byte, words differing in the alpha or in the colour.
# Controls (must FAIL): copied under unequal matrices, copied where the colour bits differ, one light factor not looked at, a constant cut off one step too low (FTRC itself saturates: without the bound nothing changes here, only on the host)
set -e
cd "$(dirname "$0")/../.."; O=$(mktemp -d); trap 'rm -r "${O:?}"' EXIT; export PATH=$PATH:/opt/toolchains/sh-elf/bin; S=src/platform/dc_strip.c
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
echo 'void *memcpy(void *d, const void *s, unsigned n) { char *a = d; const char *b = s; while (n--) *a++ = *b++; return d; }' > $O/mc.c
sed -n '/^AI uint32_t flat(/,/^}/p; /^AI uint32_t flat_lane(/p; /^AI uint32_t flat_word(/,/^}/p; /^AI void fill(/p; /^AI uint32_t same_c(/,/^}/p; /^AI void cu(/,/^}/p; /^NI void cu_two(/,/^}/p' $S > $O/cut.inc
[ $(grep -c '^[AN]I ' $O/cut.inc) = 7 ]
run() { sh-elf-gcc -ml -m4-single -O2 -w -fno-builtin -I$O -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start -o $O/t.elf tests/sh4/skin_cu2.c tests/sh4/bare.c $O/mc.c src/platform/dc_skin_sh4.c src/platform/dc_strip_sh4.c -lgcc; nice $O/sh4run -a $O/t.elf; }
run
cp $O/cut.inc $O/ok; bad() { sed "$1" $O/ok > $O/cut.inc; ! cmp -s $O/ok $O/cut.inc; run; }
bad 's/^    for (uint32_t i = 0; i < 16; i++) d |= .*//'
bad 's/d = x << 8;/d = 0;/'
bad 's/ | c\[10\])/)/'
bad 's/0x7FFFFFFFu/0x7E7FFFFFu/'
