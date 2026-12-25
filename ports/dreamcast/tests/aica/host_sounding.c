/* Host test: aica_sd_sounding (the SNDFI driver's ENVX question "is it 0?" answered without the channel monitor while a voice cannot
 * have ended) against aica_sd_get_param's monitor read, over a model of the AICA channel: a one-shot ends (LP) when its samples are
 * played at the pitch in force, an envelope with a second decay goes to release at a random time, as Flycast's does.
 * usage: cc -O1 -w -Itests/aica/hoststub -Isrc/aica -DAICA_SD_SRC='"<path>/aica_sd.c"' tests/aica/host_sounding.c -lm && ./a.out [steps] [seed]
 * PASS = the two agree at every step. Broken copies that must FAIL: the bound * 10u for * 8u; the D2R test left out; the pitch rule left out. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include AICA_SD_SRC
static uint64_t rs, clk, rd_n, off;   /* off: the clock moves while the driver waits, back at the next step */
static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }
static struct { double pos, len, rate; int on, loop, rel; uint64_t decay; } m[48];
static uint32_t regs[0x1000], sel;
static void adv(uint64_t us) { clk += us; for (int v = 0; v < 48; v++) if (m[v].on) m[v].pos += us * 1e-6 * m[v].rate; }
void g2_write_32(uintptr_t a, uint32_t v) { uint32_t o = a - 0xA0700000u; if (o == 0x280C) sel = v >> 8; else if (o < 0x1800) regs[o / 4] = v; }
uint32_t g2_read_32(uintptr_t a) {
    if (a != 0xA0702810u) return 0;
    rd_n++;
    if (sel >= 48 || !m[sel].on) return 3u << 13 | 0x1FFF;
    if (!m[sel].loop && m[sel].pos >= m[sel].len) return 1u << 15 | 3u << 13 | 0x1FFF;
    if (m[sel].decay && clk >= m[sel].decay) return 3u << 13 | 0x1FFF;
    return 1u << 13 | rnd(0x3C0);
}
void g2_write_8(uintptr_t a, uint8_t v) {} void g2_write_16(uintptr_t a, uint16_t v) {}
void spu_init(void) {} void spu_memload(uintptr_t t, void *f, size_t n) {}
int snd_mem_init(uint32_t r) { return 0; } uint32_t snd_mem_malloc(size_t n) { return 0x1000; } uint32_t snd_mem_available(void) { return 0; }
uint64_t timer_us_gettime64(void) { return clk + off++; }
void timer_spin_delay_us(unsigned us) {}
int main(int argc, char **argv) {
    long n = argc > 1 ? atol(argv[1]) : 400000, bad = 0, polls = 0, zero = 0; uint64_t r1 = 0; rs = argc > 2 ? strtoull(argv[2], 0, 0) : 1;
    clk = 0xFFFFFFFFull - 3000000;                                   /* the 32-bit clock wraps on the way */
    for (int i = 0; i < 200; i++) { wv[i] = (wave_t){ 0x2000 + i * 700, 0x2000 + i * 700 + 1 + rnd(600), rnd(2) ? NOLOOP : 0x2000 + i * 700, rnd(2) }; } nw = 200;
    for (long c = 0; c < n; c++) {
        int v = rnd(48), core = v / 24, e = (v % 24) << 1 | core; uint32_t op = rnd(100);
        off = 0;
        if (op < 6) {
            aica_sd_set_param(0x300 | e, rnd(0x10000)); aica_sd_set_param(0x400 | e, rnd(2) ? 0x1FC0 | rnd(32) : rnd(0x10000));
            uint32_t p = rnd(8) ? 0x200 + rnd(0x3000) : rnd(40);
            aica_sd_set_param(0x200 | e, p); aica_sd_set_addr(0x2000 | e, wv[rnd(200)].start << 4);
            aica_sd_set_switch(0x1500 | core, 1u << v % 24);
            uint32_t r0 = regs[v * 32]; m[v].on = 1; m[v].pos = 0; m[v].loop = r0 >> 9 & 1; m[v].len = regs[v * 32 + 3];
            uint32_t pr = regs[v * 32 + 6]; int oct = (int)(pr >> 11 & 15); if (oct > 7) oct -= 16;
            m[v].rate = 44100.0 * ldexp(1 + (pr & 1023) / 1024.0, oct);
            m[v].decay = regs[v * 32 + 4] >> 11 ? clk + rnd(2000000) : 0;
        } else if (op < 8) { aica_sd_set_switch(0x1600 | core, 1u << v % 24); m[v].on = 0; }
        else if (op < 10) {
            uint32_t p = 0x100 + rnd(0x3E00); int was = vc[v].on; aica_sd_set_param(0x200 | e, p);
            if (was) { uint32_t pr = regs[v * 32 + 6]; int oct = (int)(pr >> 11 & 15); if (oct > 7) oct -= 16; m[v].rate = 44100.0 * ldexp(1 + (pr & 1023) / 1024.0, oct); }
        } else if (op < 11) { aica_sd_set_param(0x400 | e, rnd(2) ? 0x1FC0 : rnd(0x10000)); if (vc[v].on) m[v].decay = regs[v * 32 + 4] >> 11 ? clk + rnd(2000000) : 0; }
        else if (op < 40) adv(rnd(5000));
        else {
            voice_t k[48]; memcpy(k, vc, sizeof k); int mc = mon_cur;
            uint64_t a = rd_n; uint32_t x = aica_sd_sounding(0x500 | e); r1 += rd_n - a;
            memcpy(vc, k, sizeof k); mon_cur = mc;
            uint32_t y = aica_sd_get_param(0x500 | e);
            polls++; zero += !y;
            if (!x != !y && bad++ < 5) printf("step %ld voice %d: %lu, monitor %lu (pos %.0f of %.0f, loop %d)\n", c, v, (unsigned long)x, (unsigned long)y, m[v].pos, m[v].len, m[v].loop);
        }
    }
    printf("host_sounding: %ld polls, %ld zero, %llu monitor reads against %llu, %ld differ: %s\n", polls, zero, (unsigned long long)r1, (unsigned long long)(rd_n - r1), bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
