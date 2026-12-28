/* dc_hud: the perf line. BENCH=1 discs draw it, top left of the picture. All others only write its text, once a second, for the hang and crash
 * report (dc_hwwatch.c): no texture, no quad.
 *   U33.4/61 29.9/s F4.1/8 P120 D15 A3 C40
 * What has nothing to say is not drawn: D, A, C, M at 0, R (system bus revision) at 11, X when the boot self-test passed and there was no
 * fault, H on discs with NOSTATS=1.
 *   U  ms per game update over the last second: average / worst (dc_fskip_flip: time between game updates)
 *   /s game updates per second
 *   F  new pictures shown per second (pictures sent to the screen). Frame Skip Auto runs several updates per picture, so U
 *      and /s alone look better than what is on screen; the drawn frame's own time is near U's worst value.
 *      After the /: one picture in so many updates at this moment (1 = every update is drawn)
 *   P  ms per second waiting on the PVR: pvr_wait_ready / render done (pvr_ta.c) + TA / texture DMA waits (dc_dma_wait)
 *   D  ms per second the GD-ROM drive was busy (dc_disc_stats.busy_us; includes the reads of code page-ins)
 *   A  ms per second on AICA / G2: G2 DMA waits + CPU copies to sound RAM (G2 FIFO)
 *   C  ms per second in .cold code page-ins (L2 VRAM copy or disc read + decode, dc_cold.c cold_fill)
 *   M  ms per second in the pager besides C: game memory packed and unpacked, file pages read again (dc_vmem.c dc_vm_slow_us). Late in a stage it was
 *      the largest cost (88 of 141 ms an update, 0x18), and nothing on the line said so
 *   T  PVR render timeouts since boot, once there was one (pvr_wait_ready gave up; the 20th paints the hang report)
 *   K  n/m: scenes not rendered because the TA ran out of room / why, all of them (src/pvr/pvr_ta.c scene_over: 8 pointers, 4 vertices, 1 2 by the registers)
 *   L  TA list continuations since boot / longest wait for the TA before one in us (pvr_ta.c ta_pass_begin), once there was one
 *   H  us this line itself costs per picture (last window; 330 = 1% of 33 ms)
 *   E  bits of SB_ISTERR that came for the first time / stage . section, all hexadecimal: the last such interrupt since boot (dc_hwwatch.h dc_holly_rec)
 *   X  VRAM faults since boot. No X = none, and the boot self-test proved that the read-back sees a damaged line; X? = it did
 *      not run, X! = it failed (a missing count proves nothing then). Else a letter and a count per kind, in place of A and H:
 *      a textures wrong right after upload, b textures changed later, c L2 pages (code, overlay, file) damaged in VRAM, d L2
 *      pages misread, e PVR DMAs that ended wrong; game memory kept in VRAM: f lines that arrived damaged (written again),
 *      g pages that came back damaged (no good copy), h misread, i lines no rewrite repaired (the page went elsewhere)
 *   Q  CPU bursts to the TA / texture port that found its FIFO not empty and waited, since boot (dc_dma.c), once there was one
 * The window is one second, stretched (up to 5 s) until it holds a game update, so a 1 fps run still shows U.
 * Cost: the counters are added at existing wait points only (src/platform/dc_hwwatch.h). The line is a texture (4 KiB of VQ indices and a
 * codebook of all 256 patterns of 2 x 2 pixels in three colours: nothing, shadow, lit) and one quad in front of every picture (gs_pvr.c line_put).
 * Once a window the text is made anew and the glyphs that changed are written, 24 words each. Nothing runs in an interrupt. (Before: some 1,260 single
 * writes into the framebuffer for every picture, from the vblank interrupt.) A picture that is not drawn by gs_pvr.c (a movie) has no line.
 * Glyphs: the hang report's cached 12x16 BIOS font (dc_hwwatch.c), rows merged to 12, a shadow one row below.
 * Host test: tests/asm_c/test_hudline.sh. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <arch/timer.h>
#include <dc/pvr.h>
#include "../platform/dc_disc.h"
#include "../platform/dc_hwwatch.h"

extern uint16_t dc_hw_gly[95][16];

#define NCH  48                                 /* text columns */
#define MX   4                                  /* left / right margin px */
#define TXB  (2048 + 1024 * 16 / 4)             /* 1024 x 16 texels: codebook, indices */

static char txt[160];                            /* NCH columns drawn */
#ifdef DC_BENCH
static char shown[NCH];                          /* the characters in the texture (0: blank) */
static volatile uint16_t *tex;
static uint32_t bw;                              /* the line's width in px, 0: no text yet */
#endif
static uint32_t t0_ms, n0, s0, p0[DCP_N];
static uint64_t busy0;
extern void dc_vm_slow_us(uint32_t v[3]) __attribute__((weak));   /* src/mem/dc_vmem.c, us in all: ANON codec, file re-reads with their lock wait, AD pass */
static uint32_t pics;                       /* F: pictures, this window */
static uint32_t self_us, self_n;            /* this file's own time and the pictures it was asked for, this window */

const char *dc_hud_text(void) { return txt; }

static char *put_u(char *p, uint32_t v) {
    char t[10]; int n = 0;
    do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (n) *p++ = t[--n];
    return p;
}
static char *put_x(char *p, uint32_t v) {
    int s = 28;
    while (s && !(v >> s)) s -= 4;
    for (; s >= 0; s -= 4) *p++ = "0123456789ABCDEF"[v >> s & 15];
    return p;
}
static char *put_d1(char *p, uint32_t v10) { p = put_u(p, v10 / 10); *p++ = '.'; return put_u(p, v10 % 10); }   /* x.y */

#ifdef DC_BENCH
/* Character c (0: blank) at column i: 6 x 7 codes of 2 x 2 px, two rows of them in one 16-bit word (the texture is twiddled, y first).
 * Two bits a pixel: 2 lit, 1 shadow, 0 nothing; a code's bits from the lowest: upper left, lower left, upper right, lower right. */
static void glyph(uint32_t i, int c) {
    uint32_t g[17] = { 0 };                     /* rows 1 .. 12, 12 bits, MSB = left; [y + 1] */
    if (c) for (int gy = 0; gy < 16; gy++) g[2 + gy * 3 / 4] |= dc_hw_gly[c - 32][gy];
    for (uint32_t k = 0; k < 6; k++) {
        const uint32_t cx = MX / 2 + 6 * i + k;
        volatile uint16_t *const d = tex + 1024 + (cx >> 3) * 32 + ((cx & 1) | (cx & 2) << 1 | (cx & 4) << 2);   /* blocks of 8 x 8 codes */
        for (uint32_t w = 0; w < 4; w++) {
            uint32_t v = 0;
            for (uint32_t y = 4 * w; y < 4 * w + 4; y++) {
                const uint32_t l = g[y + 1] >> (10 - 2 * k), s = g[y] >> (10 - 2 * k) & ~l;
                v |= ((l & 2) | (s >> 1 & 1) | (l & 1) << 5 | (s & 1) << 4) << ((y & 1) * 2 + (y & 2) * 4);
            }
            d[(w & 1) * 2 + (w & 2) * 4] = (uint16_t)v;
        }
    }
}
#endif
static void build(uint32_t now) {
    uint32_t dt = now - t0_ms, n = dc_perf_upd_n - n0, s = dc_perf_upd_us - s0, mx = dc_perf_upd_max;
    if (!dt || (!n && dt < 5000)) return;       /* stretch the window until it holds a game update */
    dc_perf_upd_max = 0;
    uint64_t busy = dc_disc_stats.busy_us;
    uint32_t pv[DCP_N];
    for (int k = 0; k < DCP_N; k++) pv[k] = dc_perf_us[k];
    char *p = txt;
    *p++ = 'U';
    if (n) { p = put_d1(p, s / n / 100); *p++ = '/'; p = put_u(p, mx / 1000); } else *p++ = '-';
    *p++ = ' '; p = put_d1(p, (uint32_t)((uint64_t)n * 10000u / dt)); *p++ = '/'; *p++ = 's';
    *p++ = ' '; *p++ = 'F'; p = put_d1(p, (uint32_t)((uint64_t)pics * 10000u / dt)); pics = 0;
    if (dc_perf_skip) { *p++ = '/'; p = put_u(p, dc_perf_skip); }
    *p++ = ' '; *p++ = 'P'; p = put_u(p, (pv[DCP_PVR] - p0[DCP_PVR]) / dt);
    const uint32_t dms = (uint32_t)(busy - busy0) / dt, ams = (pv[DCP_AICA] - p0[DCP_AICA]) / dt, cms = (pv[DCP_COLD] - p0[DCP_COLD]) / dt;
    if (dms) { *p++ = ' '; *p++ = 'D'; p = put_u(p, dms); }
    uint32_t vf = 0;
    for (int k = 0; k < DCV_N; k++) vf |= dc_perf_vf[k];
    if (ams && !vf) { *p++ = ' '; *p++ = 'A'; p = put_u(p, ams); }
    if (cms) { *p++ = ' '; *p++ = 'C'; p = put_u(p, cms); }
    static uint32_t m0;
    uint32_t m[3] = { 0, 0, 0 };
    if (dc_vm_slow_us) dc_vm_slow_us(m);
    m[0] += m[1] + m[2];
    const uint32_t mms = (m[0] - m0) / dt; m0 = m[0];
    if (mms) { *p++ = ' '; *p++ = 'M'; p = put_u(p, mms); }
    if (dc_perf_rtmo) { *p++ = ' '; *p++ = 'T'; p = put_u(p, dc_perf_rtmo); }
    if (dc_perf_held) { *p++ = ' '; *p++ = 'K'; p = put_u(p, dc_perf_held); *p++ = '/'; p = put_u(p, dc_perf_held_why); }
    if (&dc_holly_recs && dc_holly_recs) {      /* the last new error: bits, stage and section, hexadecimal */
        const dc_holly_rec_t *const r = &dc_holly_rec[dc_holly_recs - 1];
        *p++ = ' '; *p++ = 'E'; p = put_x(p, r->bits); *p++ = '/'; p = put_x(p, r->stage); *p++ = '.'; p = put_x(p, r->section);
    }
    if (dc_perf_passes) { *p++ = ' '; *p++ = 'L'; p = put_u(p, dc_perf_passes); *p++ = '/'; p = put_u(p, dc_perf_pass_us); }
    const uint32_t rev = *(volatile uint32_t *)0xA05F689Cu & 15;       /* system bus revision: 8 to 10 have the texture bug, 11 not */
    if (rev != 11) { *p++ = ' '; *p++ = 'R'; p = put_u(p, rev); }
    if (dc_perf_vtest != 1 || vf) { *p++ = ' '; *p++ = 'X'; }
    if (dc_perf_vtest != 1) *p++ = dc_perf_vtest ? '!' : '?';
    for (int k = 0; k < DCV_N; k++) if (dc_perf_vf[k]) { *p++ = (char)('a' + k); p = put_u(p, dc_perf_vf[k]); }
    if (dc_perf_fifo) { *p++ = ' '; *p++ = 'Q'; p = put_u(p, dc_perf_fifo); }
    if (dc_perf_gd[0] | dc_perf_gd[2]) { *p++ = ' '; *p++ = 'G'; for (int k = 0; k < 3; k++) { if (k) *p++ = '/'; p = put_u(p, dc_perf_gd[k]); } }
    if (dc_perf_lost) { *p++ = ' '; *p++ = 'N'; p = put_u(p, dc_perf_lost); }
#ifndef DC_NOSTATS
    if (!vf) { *p++ = ' '; *p++ = 'H'; if (self_n) p = put_u(p, self_us / self_n); else *p++ = '-'; }
#endif
    self_us = self_n = 0;
    *p = 0;
    t0_ms = now; n0 += n; s0 += s; busy0 = busy;
    for (int k = 0; k < DCP_N; k++) p0[k] = pv[k];
#ifdef DC_BENCH
    uint32_t nc = (uint32_t)(p - txt);
    if (nc > NCH) nc = NCH;
    for (uint32_t i = 0; i < NCH; i++) {
        const char c = i < nc && txt[i] > 32 && txt[i] < 127 ? txt[i] : 0;
        if (c != shown[i]) { shown[i] = c; glyph(i, c); }
    }
    bw = nc * 12 + 2 * MX;
#endif
}

/* The line for the picture that is being finished: its width in px (0: none, always so without BENCH=1), *t the texture (1024 x 16, VQ, ARGB1555).
 * Called once for each picture. */
uint32_t dc_hud_line(void **t) {
    if (dc_hw_reported) return 0;               /* the hang report owns the screen */
#ifdef DC_BENCH
    if (!tex) return 0;
#endif
#ifndef DC_NOSTATS
    const uint32_t us = (uint32_t)timer_us_gettime64();  /* H: own cost, measured where it runs */
#endif
    pics++;
    const uint32_t now = (uint32_t)timer_ms_gettime64();
    if (now - t0_ms >= 1000) build(now);
#ifndef DC_NOSTATS
    self_us += (uint32_t)timer_us_gettime64() - us; self_n++;
#endif
#ifdef DC_BENCH
    *t = (void *)(uintptr_t)tex;
    return bw;
#else
    (void)t;
    return 0;
#endif
}

#ifndef DC_NOSTATS
/* "slow: ..." serial line for every game update of SLOW_US or more, with what the wait counters took meanwhile (all
 * threads; page-ins, re-reads and the drive overlap): so a stall in a log names its cause. Called once per update. */
#define SLOW_US 200000u
extern uint32_t dc_overlay_us(void) __attribute__((weak));       /* src/platform/dc_overlay.c: disc page-ins of the enemy / boss code */
void dc_perf_slow(uint64_t t) {
    static uint64_t lt, lbusy;
    static uint32_t l[DCP_N + 4];
    uint32_t c[DCP_N + 4] = { 0 };
    for (int k = 0; k < DCP_N; k++) c[k] = dc_perf_us[k];
    if (dc_vm_slow_us) dc_vm_slow_us(c + DCP_N);
    if (dc_overlay_us) c[DCP_N + 3] = dc_overlay_us();
    const uint64_t busy = dc_disc_stats.busy_us;
    if (lt && t - lt >= SLOW_US) {
        #define MS(k) (unsigned)((c[k] - l[k]) / 1000u)
        printf("slow: update %u ms at t=%u | code page-ins %u, drive %u, file re-reads %u, ANON codec %u, AD %u, PVR %u, AICA %u, overlay page-ins %u ms\n", (unsigned)((t - lt) / 1000u),
               (unsigned)(t / 1000u), MS(DCP_COLD), (unsigned)((busy - lbusy) / 1000u), MS(DCP_N + 1), MS(DCP_N), MS(DCP_N + 2), MS(DCP_PVR), MS(DCP_AICA), MS(DCP_N + 3));
        #undef MS
    }
    lt = t; lbusy = busy;
    memcpy(l, c, sizeof l);
}
#endif
void dc_hud_start(void) {
#ifdef DC_BENCH
    static const uint16_t col[4] = { 0x0000, 0x8000, 0xFFFF, 0xFFFF };
    if (tex || !(tex = pvr_mem_malloc(TXB))) return;
    for (uint32_t c = 0; c < 256; c++) for (uint32_t k = 0; k < 4; k++) tex[4 * c + k] = col[c >> 2 * k & 3];
    for (uint32_t i = 1024; i < TXB / 2; i++) tex[i] = 0;
#endif
    t0_ms = (uint32_t)timer_ms_gettime64();
}
