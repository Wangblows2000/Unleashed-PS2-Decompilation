/* SCE libsd (SPU2) semantics on the Dreamcast AICA. Original SPU2 voice state (VOLL/VOLR/PITCH/ADSR1/ADSR2/SSA/
 * LSAX, KON/KOFF/VMIX switches, core MVOL) is kept as the IOP driver wrote it; AICA channel registers are derived
 * from it at key-on and on every later parameter change. All 48 SPU2 voices map 1:1 onto AICA channels 0..47
 * (core c voice v -> channel 24c+v); channels 48..63 carry PS2RNA PCM streams. The SH-4 programs the channels
 * directly over G2 (KOS leaves the ARM7 in its idle loop), so no ARM driver competes for the monitor registers.
 *
 * Wave data: SPU2 ADPCM blocks are converted to AICA ADPCM block-linearly (vag_adpcm.h) when they are transferred
 * (sceSdVoiceTrans), into one AICA RAM region that mirrors SPU2 RAM [0x20000, 0x200000) at 7/8 scale. The VAG
 * block flags (loop start / end / repeat) are recorded per wave so key-on can program LSA/LEA/LPCTL exactly where
 * the SPU2 would loop or stop. Differences from SPU2 (envelope curve shapes, 3 dB pan steps, no reverb) are listed
 * in docs/AICA.md. */
#include <kos.h>
#include <arch/timer.h>
#include <dc/spu.h>
#include <dc/g2bus.h>
#include <dc/sound/sound.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "aica_sd.h"
#include "../platform/dc_hwwatch.h"
#include "vag_adpcm.h"

aica_sd_stats_t aica_sd_stats;

/* ---- CPU -> sound RAM transfers (src/dma, weak: the plain KOS copy is used when src/dma is not linked) ----
 * Rules from the DMA workstream (docs/DMA.md): G2 DMA for >= 512 bytes with source and sound RAM 32-byte aligned,
 * CPU copy (KOS spu_memload, 32-bit G2 writes) otherwise; no store queues. Synchronous: the data is in sound RAM on return. */
typedef uint32_t dc_dma_ticket_t;
extern dc_dma_ticket_t dc_dma_aica(uint32_t aram_off, const void *src, size_t len, unsigned flags, void (*cb)(void *), void *arg) __attribute__((weak));
extern void dc_dma_wait(int engine, dc_dma_ticket_t t) __attribute__((weak));
/* CPU copy to sound RAM, timed for the perf line (G2 FIFO waits; src/prof/dc_hud.c) */
static void memload_t(uint32_t aram, const void *src, uint32_t n) {
    uint32_t t0 = (uint32_t)timer_us_gettime64();
    spu_memload(aram, (void *)src, n);
    dc_perf_add(DCP_AICA, (uint32_t)timer_us_gettime64() - t0);
}
void aica_xfer(uint32_t aram, const void *src, uint32_t n) {    /* aram, src, n: multiples of 4 */
    const uint8_t *s = src;
    uint32_t head = (32 - (aram & 31)) & 31;
    if (head > n) head = n;
    if (n - head >= 512 && !(((uintptr_t)s + head) & 31) && dc_dma_aica && dc_dma_wait) {
        if (head) memload_t(aram, (void *)s, head);
        dc_dma_ticket_t t = dc_dma_aica(aram + head, s + head, (n - head) & ~31u, 0, NULL, NULL);
        if (t) {
            dc_dma_wait(1, t);
            aica_sd_stats.dma_bytes += (n - head) & ~31u;
            uint32_t done = head + ((n - head) & ~31u);
            if (done < n) memload_t(aram + done, (void *)(s + done), n - done);
            return;
        }
        s += head; aram += head; n -= head;            /* rejected: fall through for the rest */
    }
    if (n) memload_t(aram, (void *)s, n);
}
int aica_sd_trace;              /* 1: log every key-on / key-off (tests) */

#define REGBASE   0xA0700000u
#define CH(c, r)  (REGBASE + (uint32_t)(c) * 0x80u + (r))
#define SPU_LO    0x20000u
#define SPU_HI    0x200000u
#define NV        48

static inline void wr(uint32_t a, uint32_t v) { g2_write_32(a, v); aica_sd_stats.aica_writes++; }
static inline uint32_t rd(uint32_t a) { return g2_read_32(a); }
/* Channel monitor (EG / LP / SGC at 0x2810, CA at 0x2814) of channel c. Hardware: AICA registers take 32-bit SH-4
 * accesses only (a g2_write_8 to MSLC at 0x280D is not guaranteed to reach it: the read then returns the channel
 * selected before, the stream player sees no progress and the game waits on the Sega logo audio), and the monitor
 * may follow a new MSLC only after a short delay (KOS's ARM driver waits ~20 cycles after its select). So: MSLC by a
 * 32-bit write of 0x280C (AFSET 0: EG is the amplitude envelope; MOBUF 0), a read-back so the write has landed, 2 us,
 * then the read. (A 30 us settle cost the movie half its frames: the IOP driver polls ENVX of 24 voices per tick.)
 * Interrupts masked: the select and the read belong together. Flycast follows MSLC at once and takes byte writes. */
/* Test hook (pads poke &aica_sd_sim_mon_lag 1, tests/aica/hw_mon_lag.pad): model a console whose slot monitor takes
 * the newly selected channel only when the AICA next processes that slot, up to one 22.7 us sample period after the
 * MSLC write. A read sooner than that after a change of channel returns what the previously selected channel showed.
 * Flycast switches the monitor at once, so without the hook no emulator run can show what a stale monitor read does
 * to its users (stream position, ENVX end detection). Off (0) in every normal run. */
uint32_t aica_sd_sim_mon_lag;
static int sim_c = -1;
static uint32_t sim_v[2];                                /* EG/LP/SGC, CA of channel sim_c */
static int mon_cur = -1;                                 /* channel the monitor was last switched to (all selects here) */
/* settle_new applies when the monitor showed another channel before this select, settle_same when it already showed c */
static uint32_t chan_monitor_us(int c, uint32_t reg, uint32_t settle_same, uint32_t settle_new) {
    int old = irq_disable();
    uint32_t settle_us = c == mon_cur ? settle_same : settle_new;
    mon_cur = c;
    wr(REGBASE + 0x280C, (uint32_t)(c & 0x3F) << 8);
    (void)rd(REGBASE + 0x280C);                          /* the write has reached the AICA (G2 FIFO drained) */
    uint64_t t0 = timer_us_gettime64();
    while (timer_us_gettime64() - t0 < settle_us) ;      /* settle, as KOS's ARM driver waits after its select */
    uint32_t v = rd(REGBASE + reg);
    if (aica_sd_sim_mon_lag) {
        uint32_t eg = rd(REGBASE + 0x2810), ca = rd(REGBASE + 0x2814);
        if (c != sim_c && sim_c >= 0 && settle_us < 23) v = sim_v[reg == 0x2814];
        sim_c = c; sim_v[0] = eg; sim_v[1] = ca;
    }
    irq_restore(old);
    return v;
}
static uint32_t chan_monitor(int c, uint32_t reg) { return chan_monitor_us(c, reg, 2, 2); }

/* ---------------- SPU2 state ---------------- */
typedef struct {
    uint16_t voll, volr, pitch, adsr1, adsr2;
    uint32_t ssa, lsax; int lsax_set;
    int on;                     /* keyed on (KON seen, no KOFF since) */
    int oneshot;                /* LPCTL 0 at key-on */
    uint32_t reg0;              /* AICA reg 0 as last programmed (without KYONB/KYONEX) */
    int ended;                  /* envx_of saw the envelope end since the last key-on: ENVX is 0 until the next one */
    uint32_t t0, min_us;        /* a one-shot is still inside its wave for min_us after t0 (0: not known): key-on, moved by a pitch change */
    int fell;                   /* the envelope was falling (D2R) when ADSR was written after the key-on: it may have ended */
    uint16_t w18, w24, w28;     /* registers 0x18, 0x24, 0x28 (pitch, pan, level) as last written */
    uint32_t d2;                /* D2R of the envelope while on (0: it holds) */
    uint32_t kt, eg_us;         /* key-on time; a falling envelope (D2R) is above its end for eg_us after it (0: not known) */
} voice_t;
static voice_t vc[NV];
static uint32_t vmix[4][2] = { { 0xFFFFFF, 0xFFFFFF }, { 0, 0 }, { 0xFFFFFF, 0xFFFFFF }, { 0, 0 } };  /* L, EL, R, ER */
static uint16_t mvol[2][2] = { { 0x3FFF, 0x3FFF }, { 0x3FFF, 0x3FFF } };   /* [core][L/R] */
static uint16_t mmix[2] = { 0xFFF, 0xFFF };
static uint32_t spu_aica;       /* AICA RAM base mirroring SPU2 0x20000 */
static int inited;

static uint32_t map(uint32_t spu) { return spu_aica + ((spu - SPU_LO) >> 4) * 14 + (spu & 15); }
uint32_t aica_sd_map(uint32_t spu) { return map(spu); }

/* ---------------- wave records (from VAG block flags) ---------------- */
/* block indices (spu >> 4 < 0x20000: 17 bits); 8 bytes a record (was 16: 32 KiB of .bss for MAXW) */
typedef struct { uint64_t start : 18, end : 18, loop : 18, repeat : 1; } wave_t;
#define NOLOOP 0x3FFFFu                          /* loop: no loop point seen */
/* Live waves are the wave starts in the SE data last uploaded to each part of the mirrored SPU range (a VoiceTrans drops
 * the waves starting in its range first). SEBANK.BIN: 2025 waves in 60 parts, at most 171 in one part, at most 0.49
 * per KiB (966 if the densest part filled the whole range); the five parts with the most waves have 537 together, and
 * SPU RAM holds about five parts. 1024 is above the whole-range bound (peak in runs: below 384); the peak is printed in steps of
 * 128 ("AICA-SD: wave table peak"). */
#define MAXW 1024
static wave_t wv[MAXW];
static int nw, nw_said;
static int wave_find(uint32_t blk) {         /* last wave with start <= blk */
    int lo = 0, hi = nw - 1, r = -1;
    while (lo <= hi) { int m = (lo + hi) / 2; if (wv[m].start <= blk) { r = m; lo = m + 1; } else hi = m - 1; }
    return r;
}
static void wave_drop_range(uint32_t b0, uint32_t b1) {   /* remove waves starting in [b0, b1) */
    int j = 0;
    for (int i = 0; i < nw; i++) if (wv[i].start < b0 || wv[i].start >= b1) wv[j++] = wv[i];
    nw = j;
}
static int wave_add(uint32_t start) {
    if (nw == MAXW) {
        static unsigned full;
        if (full++ < 4) printf("AICA-SD: wave table full (%d): SE wave at SPU %#lx not tracked\n", MAXW, (unsigned long)start << 4);
        return -1;
    }
    if (nw >= nw_said + 128) { nw_said = nw; printf("AICA-SD: wave table peak %d of %d\n", nw, MAXW); }
    int i = nw;
    while (i > 0 && wv[i - 1].start > start) { wv[i] = wv[i - 1]; i--; }
    wv[i] = (wave_t){ start, start, NOLOOP, 0 };
    nw++;
    return i;
}

/* ---------------- conversion pitch / volume / envelope ---------------- */
/* SPU2 pitch: 0x1000 = 48000 Hz sample rate. AICA: 44100 * 2^OCT * (1 + FNS/1024).
 * For OCT < 0 flycast steps the channel with (1024|FNS) >> -OCT (10-bit fraction, truncated): measured -0.14 % at
 * 16 kHz with the nearest FNS. Whether the hardware truncates too is unverified, so FNS is chosen to minimise the
 * worse of the two errors (exact model and truncated model). */
static uint32_t aica_pitch_calc(uint32_t p) {
    if (!p) p = 1;
    double r = 48000.0 * p / (4096.0 * 44100.0);
    int oct = (int)floor(log2(r));
    if (oct < -8) oct = -8;
    if (oct > 7) oct = 7;
    double sc = ldexp(1.0, oct);
    int f0 = (int)((r / sc - 1.0) * 1024.0 + 0.5), sh = oct < 0 ? -oct : 0, fns = f0;
    double be = 1e9;
    for (int f = f0 - (1 << sh); f <= f0 + (1 << sh); f++) {
        if (f < 0 || f > 1023) continue;
        double ex = (1024 + f) / 1024.0 * sc, tr = (double)((1024 + f) >> sh) / 1024.0 * ldexp(1.0, oct + sh);
        double e1 = fabs(ex / r - 1.0), e2 = fabs(tr / r - 1.0), e = e1 > e2 ? e1 : e2;
        if (e < be) { be = e; fns = f; }
    }
    if (fns < 0) fns = 0;
    if (fns > 1023) fns = 1023;
    return ((uint32_t)(oct & 15) << 11) | (uint32_t)fns;
}
/* The three conversions below are pure functions of their arguments made of double libm calls (log2 / ldexp; two
 * log10; up to four 31-step log() searches: ~100 calls per envelope). The driver repeats a small set of arguments (a
 * bank's ADSR pairs, pitches and volume steps) at every key-on and parameter write, so each keeps its last results by
 * argument: the same register values (tests/aica/host_param_eq.c: the G2 write stream of random parameter traffic is
 * identical with and without the kept results). */
static uint32_t aica_pitch(uint32_t p) {
    static struct { uint32_t key, val; } m[256];          /* key = p + 1 (0 = empty) */
    uint32_t h = (p ^ p >> 8) & 255u;
    if (m[h].key != p + 1u) { m[h].val = aica_pitch_calc(p); m[h].key = p + 1u; }
    return m[h].val;
}
static uint32_t aica_pitch_hz(uint32_t hz) { return aica_pitch((uint32_t)((uint64_t)hz * 4096u / 48000u)); }
/* amplitude (0..1) pair -> TL (0.375 dB units), DIPAN (3 dB units, bit4 = attenuate right) */
static void level_regs_calc(double l, double r, uint32_t *tl, uint32_t *pan) {
    double m = l > r ? l : r, s = l > r ? r : l;
    if (m < 1e-5) { *tl = 255; *pan = 0; return; }
    double db = -20.0 * log10(m);
    int t = (int)(db / 0.375 + 0.5);
    *tl = t > 255 ? 255 : (uint32_t)t;
    int n = s < 1e-5 ? 15 : (int)(20.0 * log10(m / s) / 3.0 + 0.5);
    if (n > 15) n = 15;
    *pan = n == 0 ? 0 : (l > r ? (0x10u | (uint32_t)n) : (uint32_t)n);
}
static void level_regs(double l, double r, uint32_t *tl, uint32_t *pan) {
    static struct { double l, r; uint32_t tl, pan; int used; } m[64];
    union { double d; uint32_t w[2]; } ul = { l }, ur = { r };   /* keyed by the bit patterns (0.0 and -0.0 differ: both fine) */
    uint32_t h = (ul.w[0] ^ ul.w[1] * 0x9E3779B1u ^ ur.w[0] * 0x85EBCA6Bu ^ ur.w[1] * 0xC2B2AE35u) >> 26;
    if (!m[h].used || memcmp(&m[h].l, &l, sizeof l) || memcmp(&m[h].r, &r, sizeof r)) {
        level_regs_calc(l, r, &m[h].tl, &m[h].pan); m[h].l = l; m[h].r = r; m[h].used = 1;
    }
    *tl = m[h].tl; *pan = m[h].pan;
}
static void voice_level(int v, uint32_t *tl, uint32_t *pan) {
    int core = v / 24, bit = 1 << (v % 24);
    double l = (vc[v].voll & 0x4000 ? (0x8000 - (vc[v].voll & 0x7FFF)) & 0x7FFF : vc[v].voll & 0x3FFF) / 16383.0;
    double r = (vc[v].volr & 0x4000 ? (0x8000 - (vc[v].volr & 0x7FFF)) & 0x7FFF : vc[v].volr & 0x3FFF) / 16383.0;
    if (!(vmix[0][core] & bit)) l = 0;
    if (!(vmix[2][core] & bit)) r = 0;
    l *= (mvol[core][0] & 0x3FFF) / 16383.0; r *= (mvol[core][1] & 0x3FFF) / 16383.0;
    if (core == 0) { l *= (mvol[1][0] & 0x3FFF) / 16383.0; r *= (mvol[1][1] & 0x3FFF) / 16383.0; }
    level_regs(l, r, tl, pan);
}

/* AICA EG full-range times in ms at effective rate 2R (KRS = 0xF), attack 0 -> max and decay 0 -> -96 dB
 * (Yamaha AICA/SCSP envelope tables). */
static const float ar_ms[32] = { 1e9f, 8100, 6000, 4000, 3000, 2000, 1500, 1000, 760, 500, 380, 250, 190, 130, 95, 63,
                                 47, 31, 24, 15, 12, 7.9f, 6.0f, 3.8f, 3.0f, 2.0f, 1.6f, 1.1f, 0.85f, 0.53f, 0.40f, 0.0f };
static const float dr_ms[32] = { 1e9f, 118200, 88600, 59100, 44300, 29600, 22200, 14800, 11100, 7400, 5500, 3700, 2800,
                                 1800, 1400, 920, 690, 460, 340, 230, 170, 110, 85, 57, 43, 28, 22, 14, 11, 7.1f, 5.4f, 3.6f };
static int pick(const float *t, double ms) {          /* nearest rate on a log scale */
    if (ms >= t[1]) return ms > 2.0 * t[1] ? 0 : 1;
    int best = 31; double be = 1e30;
    for (int r = 1; r < 32; r++) { double e = fabs(log((t[r] + 0.01) / (ms + 0.01))); if (e < be) { be = e; best = r; } }
    return best;
}
/* SPU2 envelope step model (one step every `cyc` samples at 48 kHz, psx-spx / SPU2 manual):
 * shift = rate >> 2, step = rate & 3; increase step (7-step) << max(0, 11-shift), decrease (8-step) << ...;
 * cyc = 1 << max(0, shift-11). Exponential decrease scales the step by level/0x8000. */
static void spu_rate(int rate, int dec, double *stp, double *cyc) {
    int sh = rate >> 2, st = rate & 3;
    *stp = (double)((dec ? 8 - st : 7 - st) << (sh < 11 ? 11 - sh : 0));
    *cyc = (double)(1 << (sh > 11 ? sh - 11 : 0));
}
static double ms_lin_inc(int rate, int expo) {        /* 0 -> 0x7FFF */
    double s, c; spu_rate(rate, 0, &s, &c);
    double n = expo ? (0x6000 / s + 0x1FFF / s * 4.0) : 0x7FFF / s;
    return n * c / 48.0;
}
static double db_per_ms_exp_dec(int rate) {           /* exponential decrease: dB per ms */
    double s, c; spu_rate(rate, 1, &s, &c);
    double tau = 32768.0 * c / s;                     /* samples */
    return 8.6859 / (tau / 48.0);
}
static double ms_lin_dec(int rate) {                  /* 0x7FFF -> 0 */
    double s, c; spu_rate(rate, 1, &s, &c);
    return 0x7FFF / s * c / 48.0;
}
static int decay_rate_for(int rate, int expo) {       /* SPU decreasing phase -> AICA D1R/D2R/RR */
    if (rate >= 127) return 0;
    double full_ms = expo ? 96.0 / db_per_ms_exp_dec(rate) : 2.0 * ms_lin_dec(rate);   /* linear: -48 dB at its end */
    return pick(dr_ms, full_ms);
}
static void eg_regs_calc(uint32_t a1, uint32_t a2, uint32_t *r10, uint32_t *r14) {
    int ar = (a1 >> 8) & 0x7F, dr = (a1 >> 4) & 15, sl = a1 & 15;
    int sr = (a2 >> 6) & 0x7F, sdec = (a2 >> 14) & 1, sexp = (a2 >> 15) & 1, rexp = (a2 >> 5) & 1, rr = a2 & 31;
    int AR = ar >= 127 ? 0 : pick(ar_ms, ms_lin_inc(ar, (a1 >> 15) & 1));
    if (ar < 127 && AR == 0) AR = 1;
    int D1R = pick(dr_ms, 96.0 / db_per_ms_exp_dec(dr * 4));
    double sl_amp = (sl + 1) / 16.0;
    int DL = (int)(-20.0 * log10(sl_amp) / 3.0 + 0.5);
    if (DL > 31) DL = 31;
    int D2R = sdec ? decay_rate_for(sr, sexp) : 0;    /* AICA decay2 cannot rise: increasing sustain holds */
    int RR = decay_rate_for(rr * 4, rexp);
    if (!RR) RR = 1;
    *r10 = (uint32_t)(D2R << 11 | D1R << 6 | AR);
    *r14 = (uint32_t)(0xF << 10 | DL << 5 | RR);
}
static void eg_regs(int v, uint32_t *r10, uint32_t *r14) {
    static struct { uint32_t key, r10, r14; int used; } m[64];
    uint32_t key = (uint32_t)vc[v].adsr1 << 16 | vc[v].adsr2, h = (key * 0x9E3779B1u) >> 26;
    if (!m[h].used || m[h].key != key) { eg_regs_calc(vc[v].adsr1, vc[v].adsr2, &m[h].r10, &m[h].r14); m[h].key = key; m[h].used = 1; }
    *r10 = m[h].r10; *r14 = m[h].r14;
}

/* ---------------- channel programming ---------------- */
static void kyonex(uint32_t c, uint32_t reg0) { wr(CH(c, 0x00), reg0 | 0x8000u); }
static void voice_keyon_prog(int v) {
    voice_t *V = &vc[v];
    uint32_t blk = V->ssa >> 4;
    int w = wave_find(blk);
    uint32_t lsa = 0, lea = 28, lp = 0;
    if (w >= 0 && blk <= wv[w].end) {
        uint32_t n = (wv[w].end - blk + 1) * 28;
        lea = n;
        if (wv[w].repeat) {
            lp = 1;
            uint32_t lb = V->lsax_set ? V->lsax >> 4 : wv[w].loop == NOLOOP ? 0xFFFFFFFFu : (uint32_t)wv[w].loop;
            if (lb != 0xFFFFFFFFu && lb >= blk && lb <= wv[w].end) lsa = (lb - blk) * 28;
        }
    } else printf("AICA-SD: key-on voice %d: no wave at SPU %#lx\n", v, (unsigned long)V->ssa);
    if (lea > 65535) { lea = 65535; aica_sd_stats.long_waves++; if (lsa >= lea) lsa = 0; }
    uint32_t sa = map(V->ssa), r10, r14, tl, pan;
    eg_regs(v, &r10, &r14);
    voice_level(v, &tl, &pan);
    V->oneshot = !lp;
    V->min_us = lp || V->pitch < 16 ? 0 : lea * 9600u / V->pitch * 8u;   /* 0.9 of lea samples at 48000 * pitch / 4096 Hz */
    V->fell = 0;
    const uint32_t d2 = V->d2 = r10 >> 11, dl = r14 >> 5 & 31;                              /* half the time D2R takes from DL to -90 dB; 0: hold */
    V->eg_us = d2 && dl < 30 ? (uint32_t)(dr_ms[d2] * 1000.0f / 64.0f) * (30 - dl) : 0;
    V->reg0 = (2u << 7) | (lp << 9) | ((sa >> 16) & 0x7F);
    wr(CH(v, 0x00), V->reg0);
    wr(CH(v, 0x04), sa & 0xFFFF);
    wr(CH(v, 0x08), lsa);
    wr(CH(v, 0x0C), lea);
    wr(CH(v, 0x10), r10);
    wr(CH(v, 0x14), r14);
    wr(CH(v, 0x18), V->w18 = (uint16_t)aica_pitch(V->pitch));
    wr(CH(v, 0x1C), 0);
    wr(CH(v, 0x20), 0);
    wr(CH(v, 0x24), V->w24 = (uint16_t)(0xF00u | pan));
    wr(CH(v, 0x28), V->w28 = (uint16_t)(tl << 8 | 0x24));
    if (aica_sd_trace)
        printf("AICA-SD: kon v%d ssa=%#lx pitch=%#x(%u Hz) aica=%#lx lea=%lu lsa=%lu lp=%lu adsr=%04x/%04x eg=%03lx/%04lx vol=%04x/%04x tl=%lu pan=%#lx\n", v,
               (unsigned long)V->ssa, V->pitch, (unsigned)(V->pitch * 48000u / 4096u), (unsigned long)aica_pitch(V->pitch), (unsigned long)lea, (unsigned long)lsa,
               (unsigned long)lp, V->adsr1, V->adsr2, (unsigned long)r10, (unsigned long)r14, V->voll, V->volr,
               (unsigned long)tl, (unsigned long)pan);
}
/* A voice that is on has the level, the pitch and the envelope of its last parameters in its registers: they are written at the key-on and
 * at every change after it. So a parameter set to the value it has needs neither the sums nor the G2 writes (the driver sets volumes, mix and
 * master volume over and over: 77 register writes an update in Dark Dragoon, each with interrupts masked and the G2 bus waited for). */
static void voice_update_level(int v) {
    uint32_t tl, pan;
    voice_level(v, &tl, &pan);                           /* a small step, or one of one side, mostly changes one of the two or neither */
    const uint16_t w24 = (uint16_t)(0xF00u | pan), w28 = (uint16_t)(tl << 8 | 0x24);
    if (w24 != vc[v].w24) wr(CH(v, 0x24), vc[v].w24 = w24);
    if (w28 != vc[v].w28) wr(CH(v, 0x28), vc[v].w28 = w28);
}

/* ---------------- init ---------------- */
void aica_sd_init(void) {
    if (inited) return;
    inited = 1;
    /* KOS spu_init() left the ARM7 in an idle loop at AICA RAM 0; keep the first 4 KiB, allocate the rest */
    snd_mem_init(0x1000);
    spu_aica = snd_mem_malloc((SPU_HI - SPU_LO) / 16 * 14);
    for (int c = 0; c < 64; c++) {
        wr(CH(c, 0x00), 0x8000u);              /* key off */
        wr(CH(c, 0x28), 0xFF00u | 0x24);
        wr(CH(c, 0x24), 0);
    }
    /* The AICA DSP is not used (no reverb program, docs/AICA.md). On a console the boot ROM's sound driver ran before
     * the game and its DSP state survives KOS spu_init (which resets the channels only): a DSP program left in MPRO
     * keeps running every sample, writes its ring buffer in sound RAM and is mixed in by the effect send levels
     * (EFSDL). Flycast's HLE BIOS never loads one. So: effect returns of the 16 DSP outputs off, program cleared
     * (EXTS 0x2040/0x2044, the CD-DA inputs KOS set up, are left alone). */
    for (uint32_t i = 0; i < 16; i++) wr(REGBASE + 0x2000 + 4 * i, 0);
    for (uint32_t a = 0x3400; a < 0x3C00; a += 4) wr(REGBASE + a, 0);
    wr(REGBASE + 0x2800, 0x000F);              /* master volume max, stereo */
    printf("AICA-SD: SPU2 mirror at AICA %#lx (%u KiB), free %u KiB\n", (unsigned long)spu_aica,
           (unsigned)((SPU_HI - SPU_LO) / 16 * 14 >> 10), (unsigned)(snd_mem_available() >> 10));
}

/* ---------------- libsd ---------------- */
int aica_sd_set_param(uint32_t e, uint32_t val) {
    uint32_t reg = e >> 8, core = e & 1, v = core * 24 + ((e >> 1) & 31);
    switch (reg) {
    case 0x00: case 0x01:                       /* VOLL / VOLR */
        if (v >= NV) break;
        {   uint16_t *const p = reg == 0 ? &vc[v].voll : &vc[v].volr;
            if (*p == (uint16_t)val) break;
            *p = (uint16_t)val; }
        if (vc[v].on) voice_update_level((int)v);
        break;
    case 0x02:                                   /* PITCH */
        if (v >= NV) break;
        if ((uint16_t)val == vc[v].pitch) break;
        if (vc[v].min_us) {      /* the rest of the wave at the new pitch */
            const uint32_t now = (uint32_t)timer_us_gettime64(), el = now - vc[v].t0;
            const uint64_t rest = el < vc[v].min_us && (uint16_t)val >= 16 ? (uint64_t)(vc[v].min_us - el) * vc[v].pitch / (uint16_t)val : 0;
            vc[v].t0 = now; vc[v].min_us = rest > 0x3FFFFFFFu ? 0x3FFFFFFFu : (uint32_t)rest;
        }
        vc[v].pitch = (uint16_t)val;
        if (vc[v].on) { const uint16_t w = (uint16_t)aica_pitch(val); if (w != vc[v].w18) wr(CH(v, 0x18), vc[v].w18 = w); }
        break;
    case 0x03: case 0x04:                        /* ADSR1 / ADSR2 */
        if (v >= NV) break;
        if (vc[v].on) { uint32_t r10, r14; eg_regs((int)v, &r10, &r14); if (r10 >> 11) vc[v].fell = 1; }
        if (reg == 3) vc[v].adsr1 = (uint16_t)val; else vc[v].adsr2 = (uint16_t)val;
        if (vc[v].on) { uint32_t r10, r14; vc[v].eg_us = 0; eg_regs((int)v, &r10, &r14); vc[v].d2 = r10 >> 11; wr(CH(v, 0x10), r10); wr(CH(v, 0x14), r14); }
        break;
    case 0x08: mmix[core] = (uint16_t)val; break;                                   /* MMIX */
    case 0x09: case 0x0A:                                                           /* MVOLL / MVOLR */
        if (mvol[core][reg - 9] == (uint16_t)val) break;
        mvol[core][reg - 9] = (uint16_t)val;
        for (int i = 0; i < NV; i++) if (vc[i].on) voice_update_level(i);
        break;
    default: break;                              /* EVOL/AVOL/BVOL: effect returns (no reverb on AICA path) */
    }
    return 0;
}
/* ENVX of an EG attenuation 0..0x3FF: (int)(10^(-(eg * 96 / 1024) / 20) * 32767), at least 1. The value is computed
 * once per attenuation (double pow) and kept: the IOP driver polls ENVX of its voices on every 5 ms tick. 0 = not yet
 * computed (a value is never 0). tests/aica/host_envx.c: every entry equals the formula. */
static uint16_t envx_tab[0x400];
static int envx_amp(uint32_t eg) {
    uint32_t x = envx_tab[eg];
    if (!x) {
        double amp = pow(10.0, -(eg * 96.0 / 1024.0) / 20.0);
        int a = (int)(amp * 32767.0);
        envx_tab[eg] = (uint16_t)(x = a < 1 ? 1u : (uint32_t)a);
    }
    return (int)x;
}
/* The SNDFI driver reads ENVX of all 24 voices of a core on every tick (200 Hz) to find the finished ones, and every
 * voice that ever played kept costing a channel-monitor read (chan_monitor: MSLC select, read-back and 2 us settle with
 * IRQs masked) on each of them: up to 4800 a second in steady play. An envelope that has ended stays ended until the
 * voice is keyed on again (SPU2: ENVX 0 after the release / the end of a one-shot), so the end is latched (ended) and
 * the monitor is read only for voices still sounding; KON clears the latch. Same results wherever the monitor kept
 * reporting the end (Flycast: a finished channel sits in release at full attenuation); on hardware LP clears when read,
 * so a finished one-shot with KYONB only cleared (no KYONEX yet) could read as sounding again on the next tick: the
 * latch keeps the SPU2 answer there. The MSLC / monitor read order of the remaining reads is unchanged. */
static int envx_of(int v) {
    if (!vc[v].on && !vc[v].reg0) return 0;
    if (vc[v].ended) return 0;
    aica_sd_stats.envx_reads++;
    uint32_t m = chan_monitor(v, 0x2810);
    uint32_t eg = m & 0x1FFF, lp = (m >> 15) & 1, sgc = (m >> 13) & 3;
    /* ended: one-shot passed its end (LP), or released to <= -90 dB (SGC 3 = release; flycast reports EG 0x1FFF above
     * attenuation 0x3BF). A slow attack also starts near 0x3FF, so attenuation alone does not mean "ended".
     * The end is latched and frees the voice, so it is confirmed by a read after a full sample period of monitor
     * settle: a monitor still showing the previously polled (ended) voice must not end a sounding one. */
    if ((vc[v].oneshot && lp) || (sgc == 3 && eg >= 0x3C0)) {
        aica_sd_stats.envx_confirms++;
        m = chan_monitor_us(v, 0x2810, 25, 25);
        eg = m & 0x1FFF; lp = (m >> 15) & 1; sgc = (m >> 13) & 3;
    }
    if ((vc[v].oneshot && lp) || (sgc == 3 && eg >= 0x3C0)) {
        if (vc[v].on) { vc[v].on = 0; wr(CH(v, 0x00), vc[v].reg0); }   /* clear KYONB: a later KYONEX must not restart it */
        vc[v].ended = 1;
        return 0;
    }
    if (eg > 0x3FF) eg = 0x3FF;
    return envx_amp(eg);
}
/* How long voice v sounds on for certain, in us: 0 = not known (ask the channel monitor), ~0 = until it is keyed off. A voice that is
 * keyed on ends by its envelope (held: never; falling: not before eg_us) or, a one-shot, by its wave (not before min_us). */
uint32_t aica_sd_left(uint32_t v) {
    const voice_t *V = &vc[v];
    if (v >= NV || !V->on || V->ended || V->fell) return 0;
    if (!V->oneshot && !V->d2) return ~0u;                      /* held: until its key-off, whatever the time */
    const uint32_t now = (uint32_t)timer_us_gettime64();
    uint32_t left = ~0u;
    if (V->oneshot) {
        const uint32_t el = now - V->t0;
        if (el >= V->min_us) return 0;
        left = V->min_us - el;
    }
    if (V->d2) {
        const uint32_t el = now - V->kt;
        if (el >= V->eg_us) return 0;
        if (V->eg_us - el < left) left = V->eg_us - el;
    }
    return left;
}
/* The SNDFI driver's own ENVX reads (iop_libsd.c): it asks only whether the value is 0 (F_0a8c8, the one place that reads it): 1 without
 * the channel monitor (three G2 accesses and 2 us of settle, interrupts masked, 15 to 23 times an update) while the voice cannot have ended. */
uint32_t aica_sd_sounding(uint32_t e) {
    const uint32_t v = (e & 1) * 24 + ((e >> 1) & 31);
    if (v >= NV) return 0;
    return aica_sd_left(v) ? 1u : (uint32_t)envx_of((int)v);
}
uint32_t aica_sd_get_param(uint32_t e) {
    uint32_t reg = e >> 8, core = e & 1, v = core * 24 + ((e >> 1) & 31);
    switch (reg) {
    case 0x00: return v < NV ? vc[v].voll : 0;
    case 0x01: return v < NV ? vc[v].volr : 0;
    case 0x02: return v < NV ? vc[v].pitch : 0;
    case 0x03: return v < NV ? vc[v].adsr1 : 0;
    case 0x04: return v < NV ? vc[v].adsr2 : 0;
    case 0x05: return v < NV ? (uint32_t)envx_of((int)v) : 0;   /* ENVX */
    case 0x08: return mmix[core];
    case 0x09: case 0x0A: return mvol[core][reg - 9];
    default: return 0;
    }
}
void aica_sd_set_switch(uint32_t e, uint32_t val) {
    uint32_t reg = e >> 8, core = e & 1;
    val &= 0xFFFFFF;
    if (reg == 0x15) {                                   /* KON */
        uint32_t last = 0; int any = 0;
        for (int i = 0; i < 24; i++) if (val & (1u << i)) {
            int v = (int)core * 24 + i;
            if (vc[v].on) { wr(CH(v, 0x00), vc[v].reg0); kyonex((uint32_t)v, vc[v].reg0); timer_spin_delay_us(20); }
            vc[v].t0 = vc[v].kt = (uint32_t)timer_us_gettime64();
            voice_keyon_prog(v);
            vc[v].on = 1; vc[v].lsax_set = 0; vc[v].ended = 0;
            wr(CH(v, 0x00), vc[v].reg0 | 0x4000u);
            last = (uint32_t)v; any = 1;
            aica_sd_stats.keyon++;
        }
        if (any) kyonex(last, vc[last].reg0 | 0x4000u);
    } else if (reg == 0x16) {                            /* KOFF */
        uint32_t last = 0; int any = 0;
        for (int i = 0; i < 24; i++) if (val & (1u << i)) {
            int v = (int)core * 24 + i;
            if (!vc[v].on) continue;
            vc[v].on = 0;
            if (aica_sd_trace) printf("AICA-SD: koff v%d\n", v);
            wr(CH(v, 0x00), vc[v].reg0);
            last = (uint32_t)v; any = 1;
            aica_sd_stats.keyoff++;
        }
        if (any) kyonex(last, vc[last].reg0);
    } else if (reg >= 0x18 && reg <= 0x1B) {             /* VMIXL, VMIXEL, VMIXR, VMIXER */
        const uint32_t was = vmix[reg - 0x18][core] ^ val;       /* the voices it changes */
        vmix[reg - 0x18][core] = val;
        if (reg == 0x18 || reg == 0x1A) for (int i = 0; was >> i; i++) if ((was >> i & 1) && vc[core * 24 + i].on) voice_update_level((int)core * 24 + i);
    }
}
uint32_t aica_sd_get_switch(uint32_t e) {
    uint32_t reg = e >> 8, core = e & 1, r = 0;
    if (reg >= 0x18 && reg <= 0x1B) return vmix[reg - 0x18][core];
    if (reg == 0x17) for (int i = 0; i < 24; i++) if (vc[core * 24 + i].reg0 && !envx_of((int)core * 24 + i)) r |= 1u << i;   /* ENDX */
    return r;
}
void aica_sd_set_addr(uint32_t e, uint32_t val) {
    uint32_t reg = e >> 8, core = e & 1, v = core * 24 + ((e >> 1) & 31);
    if (v >= NV) return;
    if (reg == 0x20) vc[v].ssa = val;                    /* SSA */
    else if (reg == 0x21) { vc[v].lsax = val; vc[v].lsax_set = 1; }   /* LSAX */
}

/* VoiceTrans write: SE bank wave data arrives pre-converted at build time (src/aica/tools/vag2aica.c: each 16-byte
 * block = {AICA_BLK_MARK, SPU2 flag byte, 14 bytes AICA ADPCM}); it is copied block-linearly into the AICA mirror and
 * the flag bytes give the wave loop/end records. No runtime conversion: an unconverted block is a build-coverage bug,
 * reported as "AICA MISS" and stored as silence. */
static uint32_t cont_spu;                                /* SPU address where the previous transfer ended */
static int vwave = -1;
static uint8_t stage[32 + 14 * 256] __attribute__((aligned(32)));
/* The 14 code bytes of a converted block into the stage: seven 16-bit moves inline (both sides are 2-byte aligned: the
 * stage offset is even, the IOP source is checked per call), not a memcpy call per 16-byte block (SH4ZAM: hot in the
 * per-block loop). */
typedef uint16_t __attribute__((may_alias)) u16a;
static inline void blk14(uint8_t *o, const uint8_t *blk) {
    u16a *d = (u16a *)o; const u16a *q = (const u16a *)(blk + 2);
    uint16_t h0 = q[0], h1 = q[1], h2 = q[2], h3 = q[3], h4 = q[4], h5 = q[5], h6 = q[6];
    d[0] = h0; d[1] = h1; d[2] = h2; d[3] = h3; d[4] = h4; d[5] = h5; d[6] = h6;
}
/* one 16-bit half of sound RAM by a 32-bit read-modify-write (32-bit SH-4 accesses only, as KOS spu_memload) */
static void ram_put16(uint32_t dst, uint16_t h) {
    uint32_t a = SPU_RAM_UNCACHED_BASE + (dst & ~3u), w = g2_read_32(a);
    w = dst & 2 ? (w & 0x0000FFFFu) | (uint32_t)h << 16 : (w & 0xFFFF0000u) | h;
    g2_write_32(a, w);
}
static void aica_put(uint32_t dst, const uint8_t *src, uint32_t n) {   /* n even, dst even */
    /* src is laid out at the same alignment (mod 32) as dst */
    if (dst & 3) { ram_put16(dst, (uint16_t)(src[0] | src[1] << 8)); dst += 2; src += 2; n -= 2; }
    uint32_t body = n & ~3u;
    if (body) aica_xfer(dst, src, body);
    if (n & 2) ram_put16(dst + body, (uint16_t)(src[body] | src[body + 1] << 8));
}
int aica_sd_voice_trans(int ch, uint32_t mode, const void *iop, uint32_t spu, uint32_t size) {
    (void)ch;
    if (mode & 1) return 0;                              /* read-back not supported (unused by the game) */
    if (spu < SPU_LO || spu + size > SPU_HI || (spu & 15)) {
        printf("AICA-SD: VoiceTrans to SPU %#lx+%#lx outside the mirrored range\n", (unsigned long)spu, (unsigned long)size);
        return -1;
    }
    uint64_t t0 = timer_us_gettime64();
    uint32_t nb = size >> 4, b0 = spu >> 4;
    const uint8_t *src = iop;
    if (spu != cont_spu || vwave < 0) { vwave = -1; }
    wave_drop_range(vwave >= 0 ? b0 + 1 : b0, b0 + nb + 1);
    if (vwave >= 0 && (vwave >= nw || wv[vwave].start > b0)) vwave = -1;
    uint32_t miss = 0;
    const int h = !((uintptr_t)src & 1);
    for (uint32_t k = 0; k < nb;) {
        uint32_t chunk = nb - k > 256 ? 256 : nb - k;
        uint32_t dst = map((b0 + k) << 4);
        uint8_t *o = stage + (dst & 31);
        for (uint32_t j = 0; j < chunk; j++) {
            const uint8_t *blk = src + (k + j) * 16;
            uint32_t b = b0 + k + j;
            if (vwave < 0) { vwave = wave_add(b); aica_sd_stats.waves++; }   /* wave start (AICA key-on decoder state) */
            if ((blk[0] & 0xF0) == AICA_BLK_MARK) {
                if (h) blk14(o + j * 14, blk); else memcpy(o + j * 14, blk + 2, 14);
                aica_sd_stats.preconv++;
            }
            else { memset(o + j * 14, 0x80, 14); miss++; }   /* codes +0/-0 alternating at the minimum step: silence */
            if (vwave >= 0) {
                wv[vwave].end = b;
                if (blk[1] & 4) wv[vwave].loop = b;
                if (blk[1] & 1) { wv[vwave].repeat = (blk[1] & 2) != 0; vwave = -1; }
            }
        }
        aica_put(dst, o, chunk * 14);
        k += chunk;
    }
    if (miss) {
        aica_sd_stats.miss_blocks += miss;
        printf("AICA MISS se-bank SPU %#lx+%#lx: %lu of %lu blocks not converted at build time\n", (unsigned long)spu,
               (unsigned long)size, (unsigned long)miss, (unsigned long)nb);
    }
    cont_spu = spu + size;
    aica_sd_stats.trans_bytes += size;
    aica_sd_stats.trans_us += (uint32_t)(timer_us_gettime64() - t0);
    return (int)size;
}

/* ---------------- PS2RNA streams (channels 48..63) ---------------- */
static uint64_t stream_used;
int aica_stream_alloc(void) {
    for (int c = 48; c < 64; c++) if (!(stream_used & (1ull << c))) { stream_used |= 1ull << c; return c; }
    return -1;
}
void aica_stream_free(int c) { if (c >= 48 && c < 64) { aica_stream_stop(c); stream_used &= ~(1ull << c); } }
static void stream_level(int c, uint32_t vol256, int pan15, int mono) {
    double a = (vol256 > 256 ? 256 : vol256) / 256.0;
    uint32_t tl, pan;
    if (pan15 < -15) pan15 = -15;
    if (pan15 > 15) pan15 = 15;
    if (mono && pan15 == 0) level_regs(a, a, &tl, &pan);
    else {                                               /* CRI pan -15..15: -15 = left only, +15 = right only */
        double l = pan15 <= 0 ? 1.0 : (15 - pan15) / 15.0, r = pan15 >= 0 ? 1.0 : (15 + pan15) / 15.0;
        level_regs(a * l, a * r, &tl, &pan);
    }
    wr(CH(c, 0x24), 0xF00u | pan);
    wr(CH(c, 0x28), tl << 8 | 0x24);
}
void aica_stream_start(int c, uint32_t addr, uint32_t n, uint32_t rate, uint32_t vol256, int pan15, int mono) {
    uint32_t r0 = (1u << 9) | ((addr >> 16) & 0x7F);      /* 16-bit PCM, loop the ring */
    wr(CH(c, 0x00), r0);
    wr(CH(c, 0x04), addr & 0xFFFF);
    wr(CH(c, 0x08), 0);
    wr(CH(c, 0x0C), n);
    wr(CH(c, 0x10), 0x1F);                               /* AR max, no decay */
    wr(CH(c, 0x14), 0xF << 10 | 0x1F);
    wr(CH(c, 0x18), aica_pitch_hz(rate));
    wr(CH(c, 0x1C), 0); wr(CH(c, 0x20), 0);
    stream_level(c, vol256, pan15, mono);
    wr(CH(c, 0x00), r0 | 0x4000u);
}
void aica_stream_go(uint64_t mask) {                     /* key on several stream channels together */
    /* KYONEX acts on every channel with KYONB set; the write keeps the channel's own PCMS/LPCTL/SA bits */
    for (int c = 63; c >= 48; c--) if (mask & (1ull << c)) { kyonex((uint32_t)c, 0x4000u | (rd(CH(c, 0)) & 0x3FFFu)); break; }
}
void aica_stream_update(int c, uint32_t rate, uint32_t vol256, int pan15, int mono) {
    wr(CH(c, 0x18), aica_pitch_hz(rate));
    stream_level(c, vol256, pan15, mono);
}
void aica_stream_stop(int c) {
    uint32_t r0 = rd(CH(c, 0)) & 0x3FFF & ~0x4000u;
    wr(CH(c, 0x00), r0);
    kyonex((uint32_t)c, r0);
}
/* CA. If the monitor showed another channel before (an SE voice the driver polled, another stream), the read waits a
 * whole AICA sample period (22.7 us at 44.1 kHz) after the select: a monitor that latches the selected slot only when
 * the AICA next processes it cannot show the previous channel then. One position read of the wrong channel made the
 * stream player misplace its refills (tests/aica/hw_mon_lag.pad: Flycast with such a monitor modelled). */
uint32_t aica_chan_pos(int c) {
    return chan_monitor_us(c, 0x2814, 2, 25) & 0xFFFF;
}
/* CA after a whole sample period of settle in every case (the stream player's re-read of an impossible position) */
uint32_t aica_chan_pos_settled(int c) {
    aica_sd_stats.pos_rereads++;
    return chan_monitor_us(c, 0x2814, 25, 25) & 0xFFFF;
}
