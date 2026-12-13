/* Host test: AICA upload identity of sceSdVoiceTrans (src/aica/aica_sd.c aica_sd_voice_trans). The file under test is
 * included (AICA_SD_SRC) against stub KOS headers (tests/aica/hoststub): sound RAM is a 2 MiB array, every G2 write and
 * spu_memload is an event (kind, address, bytes) hashed in order. A seeded sequence of VoiceTrans calls (converted and
 * unconverted blocks, random VAG flag bytes, sizes, SPU targets, continuation transfers, sources at every alignment
 * mod 4, rejected calls) is made; printed: the event-stream hash, the sound RAM hash, the wave records and the stats.
 * tests/aica/host_eq.sh builds it from two aica_sd.c versions and requires identical output (the byte stream sent to
 * AICA RAM, not a listening test). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include AICA_SD_SRC

static uint8_t aram[2 << 20];
static uint64_t evh = 1469598103934665603ull, nev;
static void eh(const void *p, size_t n) { const uint8_t *b = p; for (size_t i = 0; i < n; i++) { evh ^= b[i]; evh *= 1099511628211ull; } }
static void ev(int kind, uintptr_t a, const void *p, size_t n) { uint32_t h[3] = { (uint32_t)kind, (uint32_t)a, (uint32_t)n }; eh(h, sizeof h); eh(p, n); nev++; }
static uint32_t regs[0x4000];   /* 0xA0700000 + 64 KiB: channel and common registers */
static void *loc(uintptr_t a) {
    if (a >= SPU_RAM_UNCACHED_BASE && a < SPU_RAM_UNCACHED_BASE + sizeof aram) return aram + (a - SPU_RAM_UNCACHED_BASE);
    if (a >= 0xA0700000u && a < 0xA0700000u + sizeof regs) return (uint8_t *)regs + (a - 0xA0700000u);
    fprintf(stderr, "G2 access outside sound RAM / registers: %#lx\n", (unsigned long)a); exit(2);
}
void g2_write_8(uintptr_t a, uint8_t v) { ev(1, a, &v, 1); memcpy(loc(a), &v, 1); }
void g2_write_16(uintptr_t a, uint16_t v) { ev(2, a, &v, 2); memcpy(loc(a), &v, 2); }
void g2_write_32(uintptr_t a, uint32_t v) { ev(4, a, &v, 4); memcpy(loc(a), &v, 4); }
uint32_t g2_read_32(uintptr_t a) { uint32_t v; memcpy(&v, loc(a), 4); return v; }
void spu_init(void) {}
void spu_memload(uintptr_t to, void *from, size_t n) {
    if (to + n > sizeof aram) { fprintf(stderr, "spu_memload past sound RAM\n"); exit(2); }
    ev(8, to, from, n); memcpy(aram + to, from, n);
}
static uint32_t heap = 0x1000;
int snd_mem_init(uint32_t reserve) { heap = reserve; return 0; }
uint32_t snd_mem_malloc(size_t n) { uint32_t r = heap; heap += (uint32_t)((n + 31) & ~31u); return r; }
uint32_t snd_mem_available(void) { return (uint32_t)sizeof aram - heap; }
static uint64_t clk;
uint64_t timer_us_gettime64(void) { return clk += 7; }
void timer_spin_delay_us(unsigned us) { (void)us; }

static uint64_t rs;
static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }

int main(int argc, char **argv) {
    long calls = argc > 1 ? atol(argv[1]) : 3000; rs = argc > 2 ? strtoull(argv[2], 0, 0) : 1;
    aica_sd_init();
    static uint8_t buf[0x10000 + 64];
    uint32_t next = 0;   /* continuation target: the end of the previous transfer */
    unsigned long bytes = 0;
    for (long c = 0; c < calls; c++) {
        uint32_t nb = rnd(8) ? 1 + rnd(64) : 1 + rnd(0x1000), size = nb * 16;
        uint32_t spu = rnd(3) == 0 && next && next + size <= SPU_HI ? next : (SPU_LO + rnd((SPU_HI - SPU_LO - size) / 16 + 1) * 16);
        uint8_t *src = buf + rnd(4) + (rnd(2) ? 0 : 32);
        for (uint32_t b = 0; b < nb; b++) {
            uint8_t *k = src + b * 16;
            k[0] = rnd(50) ? (uint8_t)(AICA_BLK_MARK | rnd(16)) : (uint8_t)rnd(0xF0);   /* rare unconverted block */
            k[1] = rnd(6) ? 0 : (uint8_t)rnd(8);                                          /* VAG flags: loop / end */
            for (int i = 2; i < 16; i++) k[i] = (uint8_t)rnd(256);
        }
        uint32_t mode = rnd(40) ? 0 : 1;
        if (!rnd(60)) spu += 8;                                                           /* rejected: misaligned */
        int r = aica_sd_voice_trans(rnd(2), mode, src, spu, size);
        if (r > 0) { next = spu + size; bytes += size; }
        printf("%ld %d\n", c, r);
    }
    uint64_t rh = 1469598103934665603ull;
    for (size_t i = 0; i < sizeof aram; i++) { rh ^= aram[i]; rh *= 1099511628211ull; }
    uint64_t wh = 1469598103934665603ull;
    for (int i = 0; i < nw; i++) { uint64_t w[4] = { wv[i].start, wv[i].end, wv[i].loop, wv[i].repeat };
        for (int j = 0; j < 4; j++) { wh ^= w[j]; wh *= 1099511628211ull; } }
    printf("events %llu hash %016llx | sound RAM %016llx | waves %d %016llx | preconv %lu miss %lu trans %lu waves %lu\n",
           (unsigned long long)nev, (unsigned long long)evh, (unsigned long long)rh, nw, (unsigned long long)wh,
           (unsigned long)aica_sd_stats.preconv, (unsigned long)aica_sd_stats.miss_blocks,
           (unsigned long)aica_sd_stats.trans_bytes, (unsigned long)aica_sd_stats.waves);
    fprintf(stderr, "host_upload_eq: %ld calls, %lu bytes transferred, %llu sound-RAM write events\n", calls, bytes,
            (unsigned long long)nev);
    return 0;
}
