/* Host test of the overlay table reader stream() (src/platform/dc_overlay.c, cut out by ovlstream_host.sh). TEST ONLY.
 * Random tables one behind the other, as in a DCO3 image: every record is delivered once, in order, with its bytes; no read past the
 * tables; no step back on the disc between tables read with one buffer. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef struct { uint32_t lba, size; } dc_disc_file;
static struct { dc_disc_file f; } res[2];
static uint8_t file[64 * 2048];
static uint32_t head, back, cmds, lim, csec = ~0u;
static int bad;
static int disc_read(uint32_t lba, uint32_t n, void *buf) {
    const uint32_t s = lba - res[0].f.lba;
    if (!n || s + n > lim || (uintptr_t)buf % 32) { bad++; return -1; }
    if (s < head) back++;
    head = s + n; cmds++; memcpy(buf, file + s * 2048, n * 2048);
    return 0;
}
static int dc_disc_read_bytes(const dc_disc_file *f, uint32_t off, uint32_t len, void *buf) {   /* part of one sector, one-sector cache */
    (void)f;
    if (off % 2048 + len > 2048) { bad++; return -1; }
    if (off / 2048 != csec) { csec = off / 2048; if (csec < head) back++; head = csec + 1; cmds++; }
    memcpy(buf, file + off, len);
    return 0;
}
#include "ovlstream_body.inc"
static uint32_t want, step, got;
static void rec(const uint32_t *p) { if (memcmp(p, file + want, step)) bad++; want += step; got++; }
int main(void) {
    static uint8_t buf[0xC000] __attribute__((aligned(32)));
    uint32_t most = 0;
    for (uint32_t i = 0; i < sizeof file; i++) file[i] = (uint8_t)(rand() >> 7);
    res[0].f.lba = 45000;
    for (int t = 0; t < 200000; t++) {
        static const uint32_t caps[] = { 0x1000, 0x4000, 0xC000 };
        const uint32_t cap = caps[rand() % 3], fn = 2048, nfn = 8 * (rand() % 2300), own = fn + nfn, a = rand() % 300, b = rand() % 3500, mn = own + a * 8;
        lim = (mn + b * 12 + 2047) / 2048; head = back = cmds = 0; keep = 0;
        head = own / 2048 + (own % 2048 != 0); csec = own % 2048 ? own / 2048 : ~0u;      /* the function table was read */
        memset(buf, 0xEE, cap);
        want = own; step = 8; got = 0; if (stream(0, own, a, 8, rec, buf, cap) || got != a) bad++;
        want = mn; step = 12; got = 0; if (stream(0, mn, b, 12, rec, buf, cap) || got != b) bad++;
        if (back || bad) { printf("FAIL %d: cap %u fn %u own %u main %u: bad %d, steps back %u\n", t, cap, nfn, a, b, bad, back); return 1; }
        if (cap == 0x4000 && cmds > most) most = cmds;
    }
    printf("ovlstream: 200000 table pairs ok, at most %u commands with 16 KiB\n", most);
    return 0;
}
