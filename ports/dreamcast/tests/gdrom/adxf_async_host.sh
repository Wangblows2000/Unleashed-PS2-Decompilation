#!/bin/sh
# Host test of opens and reads with the entry's header still on its way (tests/gdrom/adxf_async_host.c), then its controls. From ports/dreamcast.
T=$(mktemp -d "${TMPDIR:-/dev/shm}/adxfasync.XXXXXX") || exit 1
trap 'rm -rf "$T"' EXIT INT TERM
S=${ADXF:-src/platform/cri_adxf_dc.c}; P=src/platform
mkdir "$T/kos"; for h in thread mutex cond sem timer; do echo '#include "kos_shim.h"' > "$T/kos/$h.h"; done
python3 tests/gdrom/mk_lz_afs.py "$T" > "$T/mk" || { cat "$T/mk"; exit 1; }
b() { cp "$1" "$T/src.c" && sed -i "s|\"../mem/|\"$PWD/src/mem/|; /^typedef char rf_ctx_fits/d" "$T/src.c" &&   # (the page re-read's context has 64-bit pointers here; not run)
    cc -O1 -g -fsanitize=address,undefined -fno-sanitize=alignment -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast -D_arch_dreamcast -I"$T" -Itests/gdrom -I$P \
       "$T/src.c" $P/dc_inflate.c $P/dc_lzs.c tests/gdrom/adxf_async_host.c -lpthread -o "$T/t"; }
r() { ASAN_OPTIONS=detect_leaks=0 taskset -c "${CPU:-0}" timeout "${L:-300}" "$T/t" "$T" "$1"; }
b "$S" && r 1 | grep -v '^ADXF:' && r 1 > /dev/null && r 0 | grep -v '^ADXF:' && r 0 > /dev/null || { echo "adxf_async: FAIL"; exit 1; }
ctl() {   # name, sed expression
    sed "$2" "$S" > "$T/c.c"; cmp -s "$S" "$T/c.c" && { echo "control $1: nothing changed"; exit 1; }
    b "$T/c.c" 2>/dev/null || { echo "control $1: does not compile"; exit 1; }
    if L=60 r 1 > "$T/o" 2>&1; then echo "control $1: NOT caught"; exit 1; else echo "control $1: caught or stands still ($(grep -c BAD "$T/o") x, $(grep -m1 -E 'BAD|ERROR|error' "$T/o" | cut -c1-90))"; fi
}
ctl "size queries wait" 's/if (f->open_pend \&\& f->full) return f->full;//'
ctl "ReadNw waits" 's/if (!f->full || f->no_ra) wait_open(f);/wait_open(f);/'
ctl "the job does not wait for the header" 's/if (f->open_pend) wait_hdr(f);//'
ctl "a failed header is not looked at" 's/if (f->open_err) finish(f, ADXF_STAT_ERROR);$/if (0) ;/'
ctl "stored entries inflated" 's/else if (f->zsize) run_z(f);/else run_z(f);/'
ctl "high size bits lost" 's/pt->ent\[i\]\[1\] |= u >> 12 << 24;//'
echo "adxf_async: all controls caught"
