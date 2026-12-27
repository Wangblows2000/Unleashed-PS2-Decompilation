#!/bin/sh
# host_rdpiece.c against rd_piece / rd_adxf of src/aica/cri_adxt_dc.c, then controls. From ports/dreamcast.
d=$(mktemp -d) || exit 1; trap 'rm -rf "$d"' EXIT
sed -n '/^static int slot_changed/,/^typedef struct { aica_ast_t/p' src/aica/cri_adxt_dc.c | sed '$d' > "$d/all.inc"
t() { sed "$1" "$d/all.inc" > "$d/rd.inc"; cc -O1 -g -fsanitize=address,undefined -Wall -I"$d" tests/aica/host_rdpiece.c -o "$d/t" && "$d/t"; }
t '' || exit 1
c() { if t "$2" > "$d/o"; then echo "control $1: NOT caught"; exit 1; else echo "control $1: caught ($(grep -m1 BAD "$d/o"))"; fi; }
c "no silence" 's/memset(s->cache, 0x80, s->c_max);//'
c "every bad piece takes all tries" 's/s->bad || //'
c "a Stop waits, of this stream or another" 's/if (slot_changed()) {.*//'
c "only its own Stop ends the pauses" 's/i < NSLOT; i++) if/i < 1; i++) if/'
