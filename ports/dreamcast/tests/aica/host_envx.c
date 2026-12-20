/* Host test: ENVX of src/aica/aica_sd.c (sceSdGetParam ENVX -> envx_of) against a model channel monitor.
 *  1. every attenuation 0..0x3FF (and the clamp above it) returns (int)(10^(-(eg*96/1024)/20) * 32767), min 1, on the
 *     first read and on a repeated read (the kept value);
 *  2. every monitor read is MSLC by a 32-bit write of 0x280C (channel << 8), a read-back of 0x280C, then the read;
 *  3. an ended envelope (one-shot + LP, or release at attenuation >= 0x3C0) reads 0, clears KYONB once, and costs no
 *     further monitor access until the voice is keyed on again, whatever the monitor then shows; KON reads it again;
 *     a voice that is only keyed off (release, not ended) is still read; a voice never keyed costs nothing.
 * build: cc -O1 -w -Itests/aica/hoststub -Isrc/aica -DAICA_SD_SRC='"../../src/aica/aica_sd.c"' tests/aica/host_envx.c -lm */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include AICA_SD_SRC

static uint8_t aram[2 << 20];
static uint32_t regs[0x4000], mon[64];          /* mon[c]: what 0x2810 shows for channel c */
static int ev[3], nmon, bad;                    /* the last three G2 events: 1 = MSLC write, 2 = MSLC read, 3 = monitor read */
static uint32_t mslc_v;
static void push(int e) { ev[0] = ev[1]; ev[1] = ev[2]; ev[2] = e; }
void g2_write_8(uintptr_t a, uint8_t v) { if (a - 0xA0700000u >= 0x2800 && a - 0xA0700000u < 0x2900) { printf("byte write to a common register %#lx\n", (unsigned long)a); bad++; } }
void g2_write_16(uintptr_t a, uint16_t v) { (void)a; (void)v; }
void g2_write_32(uintptr_t a, uint32_t v) {
    if (a == 0xA070280Cu) { mslc_v = v; push(1); } else push(0);
    if (a >= 0xA0700000u && a < 0xA0700000u + sizeof regs) memcpy((uint8_t *)regs + (a - 0xA0700000u), &v, 4);
}
uint32_t g2_read_32(uintptr_t a) {
    if (a == 0xA070280Cu) { push(2); return mslc_v; }
    if (a == 0xA0702810u) {
        nmon++;
        if (ev[1] != 1 || ev[2] != 2) { printf("monitor read without MSLC write + read-back before it\n"); bad++; }
        push(3);
        uint32_t c = (mslc_v >> 8) & 0x3F, v = mon[c];
        mon[c] &= ~0x8000u;                     /* LP clears when read (hardware) */
        return v;
    }
    push(0);
    uint32_t v = 0; if (a >= 0xA0700000u && a < 0xA0700000u + sizeof regs) memcpy(&v, (uint8_t *)regs + (a - 0xA0700000u), 4);
    return v;
}
void spu_init(void) {}
void spu_memload(uintptr_t to, void *from, size_t n) { if (to + n <= sizeof aram) memcpy(aram + to, from, n); }
static uint32_t heap = 0x1000;
int snd_mem_init(uint32_t reserve) { heap = reserve; return 0; }
uint32_t snd_mem_malloc(size_t n) { uint32_t r = heap; heap += (uint32_t)((n + 31) & ~31u); return r; }
uint32_t snd_mem_available(void) { return (uint32_t)sizeof aram - heap; }
static uint64_t clk;
uint64_t timer_us_gettime64(void) { return clk += 1; }
void timer_spin_delay_us(unsigned us) { (void)us; }

#define ENVX(core, i) aica_sd_get_param(0x0500u | (uint32_t)(i) << 1 | (core))
#define KON(core, i)  aica_sd_set_switch(0x1500u | (core), 1u << (i))
#define KOFF(core, i) aica_sd_set_switch(0x1600u | (core), 1u << (i))
#define CHK(c, msg) do { if (!(c)) { printf("FAIL %s (line %d)\n", msg, __LINE__); bad++; } } while (0)
static int ref(uint32_t eg) { if (eg > 0x3FF) eg = 0x3FF; double amp = pow(10.0, -(eg * 96.0 / 1024.0) / 20.0); int x = (int)(amp * 32767.0); return x < 1 ? 1 : x; }
int main(void) {
    aica_sd_init();
    freopen("/dev/null", "w", stderr);
    FILE *out = stdout; stdout = fopen("/dev/null", "w");   /* key-on of a voice without a wave prints a note */
    int n0;
    /* never keyed: no access */
    n0 = nmon; CHK(ENVX(0, 5) == 0 && nmon == n0, "idle voice read the monitor");
    /* 1: every attenuation, attack / decay / sustain states, first and repeated read; core 1 voice 3 = channel 27 */
    KON(1, 3);
    for (int pass = 0; pass < 2; pass++)
        for (uint32_t eg = 0; eg < 0x2000; eg += eg < 0x400 ? 1 : 0x155) {
            mon[27] = eg | (uint32_t)(eg % 3) << 13;           /* SGC 0..2 */
            n0 = nmon;
            uint32_t x = ENVX(1, 3);
            CHK((int)x == ref(eg), "ENVX value"); CHK(nmon == n0 + 1, "one monitor read per ENVX of a sounding voice");
        }
    CHK(((mslc_v >> 8) & 0x3F) == 27 && (mslc_v & ~0x3F00u) == 0, "MSLC value");
    /* keyed off, still releasing: read; release below the end threshold is not the end */
    KOFF(1, 3);
    mon[27] = 3u << 13 | 0x3BF; n0 = nmon; CHK((int)ENVX(1, 3) == ref(0x3BF) && nmon == n0 + 1, "releasing voice");
    /* 3: release reaches the end: 0, then no access whatever the monitor shows */
    mon[27] = 3u << 13 | 0x3C0; n0 = nmon; CHK(ENVX(1, 3) == 0 && nmon == n0 + 1, "release end");
    mon[27] = 1u << 13 | 0x100; n0 = nmon;
    for (int k = 0; k < 1000; k++) CHK(ENVX(1, 3) == 0, "ended voice stays 0");
    CHK(nmon == n0, "ended voice read the monitor");
    /* keyed on again: read again */
    KON(1, 3); mon[27] = 0x80; n0 = nmon; CHK((int)ENVX(1, 3) == ref(0x80) && nmon == n0 + 1, "voice after a new key-on");
    /* one-shot end by LP while keyed on (a voice without a wave keys on as a one-shot): 0, KYONB written off once */
    KON(0, 7); mon[7] = 0x8000u | 0x40; regs[(7 * 0x80) / 4] = 0xFFFFFFFFu;
    CHK(ENVX(0, 7) == 0, "one-shot end");
    CHK(!(regs[(7 * 0x80) / 4] & 0xC000u), "KYONB / KYONEX left set at the one-shot end");
    n0 = nmon;                                                 /* LP is gone from the model monitor now (cleared by the read) */
    for (int k = 0; k < 1000; k++) CHK(ENVX(0, 7) == 0, "finished one-shot stays 0");
    CHK(nmon == n0, "finished one-shot read the monitor");
    KOFF(0, 7); CHK(ENVX(0, 7) == 0 && nmon == n0, "KOFF of an ended voice");
    KON(0, 7); mon[7] = 0x10; CHK((int)ENVX(0, 7) == ref(0x10), "one-shot after a new key-on");
    fprintf(out, "host_envx: %d monitor reads, %d failures\n", nmon, bad);
    return bad != 0;
}
