/* Host test: the DTX work area after every DTX packet (src/platform/dc_rna.c dma_one: packet copy-out, reply clear,
 * SJX chunk returns, PS2RNA commands). tests/aica/host_eq.sh builds it from both trees (RNA_SRC). A seeded sequence of
 * EE-side traffic runs through the real RPC / SetDma entry points: packets as the EE's send callbacks write them into
 * eewk (count word, header words, n entries, trailer seq; n sometimes past the maximum), SJX chunk pushes into remote
 * rings (valid and not), PS2RNA play / stop / flush / parameter commands, AICA cursor movement (chunks come back in
 * replies), DTX destroy / re-create. Printed after every packet: a hash of the whole work area (reply and trailer).
 * Two versions must print the same. */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include RNA_SRC

static uint32_t cursor[64], aram = 0x11000;
void aica_sd_init(void) {}
int aica_stream_alloc(void) { static int n; return 48 + (n++ & 15); }
void aica_stream_free(int ch) { (void)ch; }
void aica_stream_start(int ch, uint32_t a, uint32_t ns, uint32_t rate, uint32_t v, int pan, int mono) {
    (void)ch; (void)a; (void)ns; (void)rate; (void)v; (void)pan; (void)mono; }
void aica_stream_go(uint64_t m) { (void)m; }
void aica_xfer(uint32_t a, const void *s, uint32_t n) { (void)a; (void)s; (void)n; }
void aica_stream_update(int ch, uint32_t rate, uint32_t v, int pan, int mono) { (void)ch; (void)rate; (void)v; (void)pan; (void)mono; }
void aica_stream_stop(int ch) { (void)ch; }
uint32_t aica_chan_pos(int ch) { return cursor[ch & 63]; }
int snd_init(void) { return 0; }
uint32_t snd_mem_malloc(size_t n) { uint32_t a = aram; aram += (uint32_t)n; return a; }
void snd_mem_free(uint32_t a) { (void)a; }
uint32_t snd_mem_available(void) { return 1u << 20; }
void snd_sh4_to_aica(void *p, uint32_t n) { (void)p; (void)n; }
void snd_sh4_to_aica_start(void) {}
void snd_sh4_to_aica_stop(void) {}
uint16_t snd_get_pos(unsigned int ch) { return (uint16_t)cursor[ch & 63]; }
int snd_sfx_chn_alloc(void) { return 0; }
void snd_sfx_chn_free(int c) { (void)c; }
void spu_memload(uintptr_t to, void *from, size_t n) { (void)to; (void)from; (void)n; }

static uint64_t rs;
static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }
static uint64_t fnv(const void *p, size_t n) {
    const uint8_t *b = p; uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < n; i++) { h ^= b[i]; h *= 1099511628211ull; }
    return h;
}
static uint32_t rpc1(uint32_t fno, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    uint32_t s[4] = { a, b, c, d }, r[4] = { 0, 0, 0, 0 };
    dc_rna_rpc(fno, s, 16, r, 16);
    return r[0];
}
#define WKLEN 0x880u
#define NRING 4
int main(int argc, char **argv) {
    long steps = argc > 1 ? atol(argv[1]) : 20000; rs = argc > 2 ? strtoull(argv[2], 0, 0) : 1;
    /* EE work areas at low addresses (dc_rna.c maps EE DMA addresses below 0x0C000000 to themselves) */
    uint8_t *lo = mmap((void *)0x02000000, 0x10000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (lo == MAP_FAILED) { fprintf(stderr, "no low mapping\n"); return 2; }
    uint8_t *wk[2] = { lo + 0x1000, lo + 0x4000 };
    for (int i = 0; i < 0x10000; i++) lo[i] = (uint8_t)rnd(256);   /* eewk holds anything before the first reply */
    uint32_t iopwk[2] = { 0x00180000, 0x00190000 }, dh[2], work[NRING], sj[NRING];
    for (int i = 0; i < NRING; i++) { work[i] = 0x00100000 + i * 0x4100; rpc1(0x422, 1, work[i], 0x100, 0); sj[i] = rpc1(0x400, 0x700000 + i, (uint32_t)i + 1, 1, 0x7A0000 + i * 0x20); }
    uint32_t ob[2] = { rpc1(0x408, 1, 0, 1, 0), rpc1(0x408, 2, 0, 2, 3) };
    for (int d = 0; d < 2; d++) dh[d] = rpc1(2, (uint32_t)d, (uint32_t)(uintptr_t)wk[d], iopwk[d], WKLEN);
    const uint32_t dl = WKLEN - 0x40, nmax = (dl - 0x10) / 16;
    uint32_t seq[2] = { 0, 0 }, off[NRING] = { 0 };
    long npk = 0, nent = 0, nrep = 0, nfull = 0;
    for (long s = 0; s < steps; s++) {
        int a = (int)rnd(100);
        if (a < 6) { for (int c = 48; c < 64; c++) cursor[c] += rnd(0x1800); continue; }   /* playback moves on */
        if (a < 7) {                                                                     /* DTX destroy / re-create */
            int d = (int)rnd(2);
            rpc1(3, dh[d], 0, 0, 0);
            for (uint32_t i = 0; i < dl; i += 4) if (rnd(3) == 0) memcpy(wk[d] + i, &(uint32_t){ (uint32_t)rnd(0xFFFFFFFFu) }, 4);
            dh[d] = rpc1(2, (uint32_t)d, (uint32_t)(uintptr_t)wk[d], iopwk[d], WKLEN);
            continue;
        }
        /* a packet, written into eewk as the EE's send callback does: count word, header, entries, trailer seq */
        int d = a < 60 ? 0 : 1;
        uint8_t *e = wk[d];
        uint32_t n = rnd(10) ? rnd(7) : rnd(40) ? rnd(nmax + 1) : nmax + 1 + rnd(100);
        uint32_t nw = n > nmax ? nmax : n;
        W32(e) = n; W32(e + 4) = rnd(3) ? 0 : rnd(0xFFFFFFFFu); W32(e + 8) = rnd(0xFFFFFFFFu); W32(e + 12) = 0;
        for (uint32_t i = 0; i < nw; i++) {
            uint8_t *q = e + 0x10 + i * 16;
            int r = (int)rnd(NRING);
            if (d == 0 && rnd(8)) {                     /* SJX: a chunk pushed into a ring (line 1) */
                uint32_t len = 0x800 * (1 + rnd(2));
                q[0] = 0; q[1] = 1; q[2] = q[3] = 0;
                W32(q + 4) = sj[r]; W32(q + 8) = work[r] + 0x100 + off[r]; W32(q + 12) = len;
                off[r] = (off[r] + len) & (RING - 1);
            } else if (d == 1 && rnd(6)) {              /* PS2RNA command on an object */
                static const uint16_t cmds[] = { 2, 2, 2, 8, 8, 4, 5, 9, 3, 7 };
                uint16_t c = cmds[rnd(10)];
                q[0] = (uint8_t)c; q[1] = (uint8_t)(c >> 8); q[2] = q[3] = 0;
                W32(q + 4) = ob[rnd(2)]; W32(q + 8) = rnd(4) ? rnd(2) : rnd(50000); W32(q + 12) = rnd(300);
            } else for (int k = 0; k < 16; k += 4) W32(q + k) = rnd(0xFFFFFFFFu);
            nent++;
        }
        W32(e + dl + 0x3C) = ++seq[d];
        uint32_t desc[4] = { (uint32_t)(uintptr_t)e, iopwk[d], WKLEN, 0 };
        dc_rna_setdma(desc, 1);
        npk++; nrep += W32(e); if (n > nmax) nfull++;
        printf("%ld %d n %u -> %u %016llx\n", s, d, n, W32(e), (unsigned long long)fnv(e, WKLEN));
    }
    fprintf(stderr, "host_dtx_eq: %ld packets, %ld EE entries, %ld reply entries, %ld past the maximum\n", npk, nent, nrep, nfull);
    return 0;
}
