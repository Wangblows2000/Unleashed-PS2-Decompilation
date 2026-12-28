/* Host test: AICA register traffic of the SPU2 parameter path (src/aica/aica_sd.c set_param / set_switch / stream
 * level and rate): a seeded stream of VOLL / VOLR / PITCH / ADSR1 / ADSR2 / MMIX / MVOL writes, KON / KOFF / VMIX
 * switches, ENVX reads and stream updates; every G2 write (address, value) is hashed in order. tests/aica/host_eq.sh
 * builds it from two aica_sd.c versions and requires identical output: the pitch / level / envelope conversions give
 * the same register values whether they are computed per call or kept by argument. Arguments repeat (small pools, as
 * a sound bank's do) and also vary freely.  A second line ("changes") leaves out the writes of a value that an envelope, pitch or level
 * register (0x10, 0x14, 0x18, 0x24, 0x28 of a channel) holds already, and has aica_sd_left's answers: two versions of which one does not
 * write such values again agree there only. usage: host_param_eq [calls] [seed] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include AICA_SD_SRC

static uint8_t aram[2 << 20];
static uint32_t regs[0x4000];
static uint64_t evh = 1469598103934665603ull, nev, chh = 1469598103934665603ull, nch, lh = 1469598103934665603ull;
static void eh(const void *p, size_t n) { const uint8_t *b = p; for (size_t i = 0; i < n; i++) { evh ^= b[i]; evh *= 1099511628211ull; } }
void g2_write_8(uintptr_t a, uint8_t v) { uint32_t h[2] = { (uint32_t)a, v }; eh(h, sizeof h); nev++; }
void g2_write_16(uintptr_t a, uint16_t v) { uint32_t h[2] = { (uint32_t)a, v }; eh(h, sizeof h); nev++; }
void g2_write_32(uintptr_t a, uint32_t v) {
    uint32_t h[2] = { (uint32_t)a, v }; eh(h, sizeof h); nev++;
    const uint32_t o = (uint32_t)a - 0xA0700000u, q = o & 0x7F;
    if (!(o < 0x2000 && (q == 0x10 || q == 0x14 || q == 0x18 || q == 0x24 || q == 0x28) && regs[o / 4] == v)) { const uint64_t k = evh; evh = chh; eh(h, sizeof h); chh = evh; evh = k; nch++; }
    if (a >= 0xA0700000u && a < 0xA0700000u + sizeof regs) memcpy((uint8_t *)regs + (a - 0xA0700000u), &v, 4);
}
static uint64_t rs;
static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }
static uint32_t monv;
static uint64_t clk, sel;
uint32_t g2_read_32(uintptr_t a) {
    if (a == 0xA070280Cu) sel = 1;
    if (a == 0xA0702810u) { sel = 0; return monv; }
    uint32_t v = 0; if (a >= 0xA0700000u && a < 0xA0700000u + sizeof regs) memcpy(&v, (uint8_t *)regs + (a - 0xA0700000u), 4);
    return v;
}
void spu_init(void) {}
void spu_memload(uintptr_t to, void *from, size_t n) { if (to + n <= sizeof aram) memcpy(aram + to, from, n); }
static uint32_t heap = 0x1000;
int snd_mem_init(uint32_t reserve) { heap = reserve; return 0; }
uint32_t snd_mem_malloc(size_t n) { uint32_t r = heap; heap += (uint32_t)((n + 31) & ~31u); return r; }
uint32_t snd_mem_available(void) { return (uint32_t)sizeof aram - heap; }
uint64_t timer_us_gettime64(void) { return clk + (sel ? sel++ : 0); }   /* runs only while the monitor settles: the same time for both versions */
void timer_spin_delay_us(unsigned us) { (void)us; }

int main(int argc, char **argv) {
    long calls = argc > 1 ? atol(argv[1]) : 200000; rs = argc > 2 ? strtoull(argv[2], 0, 0) : 1;
    aica_sd_init();
    FILE *out = stdout; stdout = fopen("/dev/null", "w");   /* key-on notes of voices without a wave */
    uint32_t pool[3][24];                                   /* a bank's repeated volumes, pitches, ADSR words */
    for (int k = 0; k < 3; k++) for (int i = 0; i < 24; i++) pool[k][i] = rnd(k == 1 ? 0x4000 : 0x10000);
    for (uint32_t i = 0; i < 200; i++) wv[i] = (wave_t){ 0x2000 + i * 600, 0x2000 + i * 600 + 1 + rnd(500), rnd(2) ? NOLOOP : 0x2000 + i * 600, rnd(2) };   /* waves, half of them looped */
    nw = 200;
    uint64_t rh = 1469598103934665603ull;
    for (long c = 0; c < calls; c++) {
        clk += rnd(4) ? rnd(300) : rnd(60000);
        uint32_t core = rnd(2), vi = rnd(24), e = vi << 1 | core, op = rnd(100), val;
        if (op < 22)      { val = rnd(3) ? pool[0][rnd(24)] : rnd(0x10000); aica_sd_set_param((rnd(2) ? 0x0000u : 0x0100u) | e, val); }
        else if (op < 40) { val = rnd(3) ? pool[1][rnd(24)] : rnd(4) ? rnd(0x4000) : rnd(0x10000); aica_sd_set_param(0x0200u | e, val); }
        else if (op < 54) { val = rnd(3) ? pool[2][rnd(24)] : rnd(0x10000); aica_sd_set_param((rnd(2) ? 0x0300u : 0x0400u) | e, val); }
        else if (op < 58) aica_sd_set_param((rnd(2) ? 0x0900u : 0x0A00u) | core, rnd(4) ? 0x3FFF : rnd(0x8000));
        else if (op < 60) aica_sd_set_param(0x0800u | core, rnd(0x1000));
        else if (op < 74) { if (rnd(8)) aica_sd_set_addr(0x2000u | e, wv[rnd(200)].start << 4); aica_sd_set_switch(0x1500u | core, rnd(4) ? 1u << vi : rnd(0x1000000)); }
        else if (op < 82) aica_sd_set_switch(0x1600u | core, rnd(4) ? 1u << vi : rnd(0x1000000));
        else if (op < 85) aica_sd_set_switch((0x1800u + (rnd(4) << 8)) | core, rnd(3) ? 0xFFFFFF : rnd(0x1000000));
        else if (op < 93) { monv = rnd(0x10000); uint32_t x = aica_sd_get_param(0x0500u | e); rh ^= x + (uint32_t)c; rh *= 1099511628211ull; }
        else if (op < 95) for (uint32_t u = 0; u < NV; u++) { const uint32_t x = aica_sd_left(u); lh = (lh ^ x) * 1099511628211ull; }
        else aica_stream_update(48 + (int)rnd(8), rnd(2) ? 48000 : 8000 + rnd(40000), rnd(3) ? 256 : rnd(257), (int)rnd(31) - 15, (int)rnd(2));
    }
    fprintf(out, "g2 writes %llu hash %016llx | envx hash %016llx | keyon %lu keyoff %lu\n", (unsigned long long)nev,
            (unsigned long long)evh, (unsigned long long)rh, (unsigned long)aica_sd_stats.keyon, (unsigned long)aica_sd_stats.keyoff);
    fprintf(out, "changes %llu hash %016llx | left hash %016llx\n", (unsigned long long)nch, (unsigned long long)chh, (unsigned long long)lh);
    fprintf(stderr, "host_param_eq: %ld calls, %llu G2 writes\n", calls, (unsigned long long)nev);
    return 0;
}
