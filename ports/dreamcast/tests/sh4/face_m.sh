#!/bin/sh
# dc_face_m (src/platform/dc_strip_sh4.c) on the SH-4 interpreter against the C loop it stands for; then three faults, each must show.   From ports/dreamcast, after . ./env.sh
set -e
cd "$(dirname "$0")/../.."
O=$(mktemp -d "${TMPDIR:-/tmp}/face_m.XXXXXX"); trap 'rm -rf "$O"' EXIT
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
t() { kos-cc $KOS_CFLAGS -O2 -w -Isrc/platform -Isrc -c $1 -o $O/k.o; kos-cc $KOS_CFLAGS -O2 -w -Isrc/platform -Isrc -c tests/sh4/face_m.c -o $O/t.o; kos-cc $KOS_CFLAGS -w -c tests/sh4/bare.c -o $O/b.o
      sh-elf-gcc -ml -m4-single -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start,--gc-sections -o $O/t.elf $O/t.o $O/k.o $O/b.o -lm -lc -lgcc; $O/sh4run -a $O/t.elf; }
t src/platform/dc_strip_sh4.c
for f in 's/fcmp\/gt	fr8,fr10/fcmp\/gt	fr10,fr8/' 's/fsub	fr14,fr6/fsub	fr13,fr6/' 's/fneg	fr7/nop/'; do
    sed "$f" src/platform/dc_strip_sh4.c > $O/f.c; ! cmp -s $O/f.c src/platform/dc_strip_sh4.c
    if t $O/f.c > $O/l 2>&1 && ! grep -q FAIL $O/l; then echo "FACE_M: fault not seen: $f"; exit 1; fi
done; echo "FACE_M: 3 faults seen"
