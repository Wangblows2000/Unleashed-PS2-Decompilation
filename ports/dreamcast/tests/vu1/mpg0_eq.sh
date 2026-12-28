#!/bin/bash
# tests/vu1/mpg0_eq.sh [dc_vu1.c]: host test of the VU0 program uploads (mpg0, text cut out of the source): micro memory's map after each of 400,000 uploads equal to that of the version before
# pk0 (here as ref_mpg0): programs that overlap or not, from the image or from a buffer whose words change, unknown words, parts of programs.  Controls (must FAIL): BREAK=at, BREAK=image, BREAK=clear.
set -e
cd "$(dirname "$0")/../.."; S=${1:-src/platform/dc_vu1.c}; T=$(mktemp -d); trap 'rm -r "${T:?}"' EXIT
{ cat <<'C'
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SEG_NONE 0xFFFFu
#define DC_STAT(x) x
#define printf(...) ((void)0)
typedef struct { uint32_t key; uint16_t addr, num; } dc_vu1_prog_t;
static dc_vu1_prog_t dc_vu0_progs[6]; static unsigned dc_vu0_nprogs = 6; static uint32_t pk_bad;
static struct { uint32_t mpg, mpg_unknown, last_unknown_key; } dc_vu0_stats;
static uint32_t image[1 << 14]; static int pk_image(const uint32_t *w) { return (uintptr_t)w - (uintptr_t)image < sizeof image; }
static uint16_t ref_at[512];
C
sed -n '/^static uint32_t hash_chunk(/,/^}/p; /^static uint16_t seg_at0/p; /^static int find_prog0(/,/^}/p; /^static struct { .* pk0\[/p; /^static void mpg0(/,/^}/p' $S
cat <<'C'
static void ref_mpg0(uint32_t imm, const uint32_t *w, uint32_t nwords) {
    uint32_t n = nwords / 2, addr = imm & 0x1FF;
    for (uint32_t k = 0; k < n; k++) {
        uint16_t s = ref_at[(addr + k) & 0x1FF];
        if (s == SEG_NONE) continue;
        const dc_vu1_prog_t *p = &dc_vu0_progs[s];
        for (uint32_t j = 0; j < p->num; j++) if (ref_at[(p->addr + j) & 0x1FF] == s) ref_at[(p->addr + j) & 0x1FF] = SEG_NONE;
    }
    int idx = find_prog0(hash_chunk(imm & 0xFFFF, w, nwords));
    if (idx < 0) return;
    for (uint32_t k = 0; k < n; k++) ref_at[(addr + k) & 0x1FF] = (uint16_t)idx;
}
#undef printf
int main(void) {
    static const uint16_t A[6][2] = { { 0, 256 }, { 256, 45 }, { 200, 80 }, { 0, 256 }, { 490, 40 }, { 301, 100 } };
    static uint32_t buf[1024]; const uint32_t *w[6]; uint32_t bad = 0, there = 0, unknown = 0; srand(5);
    memset(seg_at0, 0xFF, sizeof seg_at0); memset(ref_at, 0xFF, sizeof ref_at);
    for (uint32_t i = 0; i < sizeof image / 4; i++) image[i] = (uint32_t)rand() * 2654435761u;
    for (int i = 0; i < 6; i++) { w[i] = image + 1024 * i + 2 * i; dc_vu0_progs[i] = (dc_vu1_prog_t){ hash_chunk(A[i][0], w[i], 2u * A[i][1]), A[i][0], A[i][1] }; }
    for (int t = 0; t < 400000; t++) {
        const int i = rand() % 4 ? rand() % 2 : rand() % 6, k = rand() % 20; uint32_t imm = A[i][0], n = 2u * A[i][1]; const uint32_t *p = w[i];
        if (k == 0) { memcpy(buf, p, 4 * n); p = buf; }                              /* from a buffer */
        else if (k == 1) { memcpy(buf, p, 4 * n); buf[(uint32_t)rand() % n] ^= 1u << rand() % 32; p = buf; }     /* other words there */
        else if (k == 2) n = 2 * (1 + (uint32_t)rand() % (n / 2));                    /* a part */
        else if (k == 3) imm = (uint32_t)rand() & 0x1FF;                              /* elsewhere */
        there += seg_at0[imm & 0x1FF] == i;
        mpg0(imm, p, n); ref_mpg0(imm, p, n); bad += memcmp(seg_at0, ref_at, sizeof ref_at) != 0;
    }
    unknown = dc_vu0_stats.mpg_unknown; bad += pk_bad;
    printf("MPG0: 400000 uploads, %u there already, %u unknown, %u differ: %s\n", there, unknown, bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
C
} > $T/t.c
case "$BREAK" in at) sed -i 's/ & (pk0\[j\].at == at)//' $T/t.c;; image) sed -i 's/if (pk_image(w)) { pk0/{ pk0/' $T/t.c;; clear) sed -i 's/i < p->num; i++) if (seg/i < p->num - 1; i++) if (seg/' $T/t.c;; esac
gcc -O1 -g -Wall -Wno-unused -fsanitize=address,undefined -o $T/t $T/t.c && $T/t
