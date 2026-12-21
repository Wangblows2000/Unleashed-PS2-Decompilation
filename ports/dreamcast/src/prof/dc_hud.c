/* dc_hud: the always-on perf line (diagnostics disc; replaces the old L+R+Y toggled HUD). Top left of the picture:
 *   U33.4/61 29.9/s P120 D15 A3 C40 T0 H250
 *   U  ms per game update over the last second: average / worst (dc_fskip_flip: time between game updates)
 *   /s game updates per second
 *   P  ms per second waiting on the PVR: pvr_wait_ready / render done (pvr_ta.c) + TA / texture DMA waits (dc_dma_wait)
 *   D  ms per second the GD-ROM drive was busy (dc_disc_stats.busy_us; includes the reads of code page-ins)
 *   A  ms per second on AICA / G2: G2 DMA waits + CPU copies to sound RAM (G2 FIFO)
 *   C  ms per second in .cold code page-ins (L2 VRAM copy or disc read + decode, dc_cold.c cold_fill)
 *   T  PVR render timeouts since boot (pvr_wait_ready gave up; the 20th paints the hang report)
 *   H  us this line itself costs per drawn frame (text rebuild + framebuffer copy, last window; 330 = 1% of 33 ms)
 * The window is one second, stretched (up to 5 s) until it holds a game update, so a 1 fps run still shows U.
 * Cost: the counters are added at existing wait points only (src/platform/dc_hwwatch.h). This vblank handler reads the
 * timer every 15th vblank, rebuilds the text and its 1-bit bitmap once per window, and otherwise only copies that bitmap
 * into the displayed framebuffer when the displayed buffer changes (a new frame: FB_R_SOF1) - ~4.4 k 32-bit VRAM writes
 * per presented frame at 16 bpp. Glyphs: the hang report's cached 12x16 BIOS font (dc_hwwatch.c). Registered by
 * dc_hw_watch_start after pvr_init, so it runs after KOS's flip in the same vblank. Stops once a hang report is painted. */
#include <stdint.h>
#include <string.h>
#include <arch/timer.h>
#include <dc/vblank.h>
#include "../platform/dc_disc.h"
#include "../platform/dc_hwwatch.h"

extern uint16_t dc_hw_gly[95][16];

#define REG(a) (*(volatile uint32_t *)(0xA05F8000u + (a)))
#define NCH  48                                 /* text columns */
#define MX   4                                  /* margin px (black) */
#define BH   (16 + 2 * 1)                       /* bitmap rows: 1 + glyph 16 + 1 */
#define BWW  ((NCH * 12 + 2 * MX + 31) / 32)    /* bitmap words per row */
#define X0   32                                 /* top left on screen (inside a TV's safe area) */
#define Y0   24

static char txt[80];                            /* NCH columns drawn */
static uint32_t bm[BH][BWW], bw;                /* 1-bit rows, MSB = left; bw = width px (even) */
static uint32_t drawn_sof, vb, t0_ms, n0, s0, p0[DCP_N];
static uint64_t busy0;
static int have;
static uint32_t self_us, self_n;            /* this file's own time and the frames it drew, this window */

const char *dc_hud_text(void) { return txt; }

static char *put_u(char *p, uint32_t v) {
    char t[10]; int n = 0;
    do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (n) *p++ = t[--n];
    return p;
}
static char *put_d1(char *p, uint32_t v10) { p = put_u(p, v10 / 10); *p++ = '.'; return put_u(p, v10 % 10); }   /* x.y */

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
    *p++ = ' '; *p++ = 'P'; p = put_u(p, (pv[DCP_PVR] - p0[DCP_PVR]) / dt);
    *p++ = ' '; *p++ = 'D'; p = put_u(p, (uint32_t)(busy - busy0) / dt);
    *p++ = ' '; *p++ = 'A'; p = put_u(p, (pv[DCP_AICA] - p0[DCP_AICA]) / dt);
    *p++ = ' '; *p++ = 'C'; p = put_u(p, (pv[DCP_COLD] - p0[DCP_COLD]) / dt);
    *p++ = ' '; *p++ = 'T'; p = put_u(p, dc_perf_rtmo);
    *p++ = ' '; *p++ = 'H'; if (self_n) p = put_u(p, self_us / self_n); else *p++ = '-';
    self_us = self_n = 0;
    *p = 0;
    t0_ms = now; n0 += n; s0 += s; busy0 = busy;
    for (int k = 0; k < DCP_N; k++) p0[k] = pv[k];
    /* bitmap: margin, then 12 px per char */
    uint32_t nc = (uint32_t)(p - txt);
    if (nc > NCH) nc = NCH;
    memset(bm, 0, sizeof bm);
    for (uint32_t i = 0; i < nc; i++) {
        int c = (unsigned char)txt[i];
        if (c <= 32 || c >= 127) continue;
        uint32_t x = MX + i * 12;
        for (int gy = 0; gy < 16; gy++) {
            uint32_t g = dc_hw_gly[c - 32][gy];     /* 12 bits, MSB = left */
            if (!g) continue;
            uint32_t *r = bm[1 + gy], w = x >> 5, sh = x & 31;
            if (sh <= 20) r[w] |= g << (20 - sh);
            else { r[w] |= g >> (sh - 20); r[w + 1] |= g << (52 - sh); }
        }
    }
    bw = (nc * 12 + 2 * MX + 1) & ~1u;
    have = 1;
    drawn_sof = 0xFFFFFFFFu;                    /* redraw now */
}

static void draw(void) {
    static const int depth[4] = { 2, 2, 3, 4 };
    uint32_t ctrl = REG(0x44), sz = REG(0x5C);
    if (!(ctrl & 1)) return;                    /* display off */
    uint32_t wl = (sz & 0x3FFu) + 1, mod = (sz >> 20) & 0x3FFu, bpp = (uint32_t)depth[(ctrl >> 2) & 3];
    uint32_t stride = (wl + (mod ? mod : 1) - 1) * 4, w = wl * 4 / bpp, il = (REG(0xD0) >> 4) & 1;
    uint32_t s1 = REG(0x50) & 0x007FFFFCu, s2 = REG(0x54) & 0x007FFFFCu;
    if (w < X0 + bw || stride > 8192) return;
    for (uint32_t y = 0; y < BH; y++) {
        uint32_t fy = Y0 + y, base = il ? ((fy & 1) ? s2 : s1) : s1, row = il ? fy >> 1 : fy;
        volatile uint8_t *ln = (volatile uint8_t *)(0xA5000000u + ((base + row * stride) & 0x007FFFFFu));
        const uint32_t *r = bm[y];
        if (bpp == 2) {                         /* 2 px per 32-bit write; little-endian: low half = left pixel */
            static const uint32_t lut[4] = { 0, 0x0000FFFFu, 0xFFFF0000u, 0xFFFFFFFFu };
            volatile uint32_t *d = (volatile uint32_t *)(ln + X0 * 2);
            for (uint32_t x = 0; x < bw; x += 2) {
                uint32_t b = r[x >> 5] << (x & 31);
                d[x >> 1] = lut[(b >> 31) | ((b >> 29) & 2)];
            }
        } else {
            for (uint32_t x = 0; x < bw; x++) {
                uint32_t on = (r[x >> 5] << (x & 31)) >> 31;
                if (bpp == 4) ((volatile uint32_t *)ln)[X0 + x] = on ? 0xFFFFFFFFu : 0;
                else { volatile uint8_t *q = ln + 3 * (X0 + x); q[0] = q[1] = q[2] = on ? 0xFF : 0; }
            }
        }
    }
}

static void vbl(uint32_t code, void *data) {   /* IRQ context */
    (void)code; (void)data;
    if (dc_hw_reported) return;                 /* the hang report owns the screen */
    int check = ++vb >= 15;
    uint32_t sof = REG(0x50);
    if (!check && (!have || sof == drawn_sof)) return;   /* this frame already carries the line */
    uint32_t t = (uint32_t)timer_us_gettime64();         /* H: own cost, measured where it runs */
    if (check) { vb = 0; uint32_t now = (uint32_t)timer_ms_gettime64(); if (now - t0_ms >= 1000) build(now); }
    if (have && sof != drawn_sof) { drawn_sof = sof; draw(); self_n++; }
    self_us += (uint32_t)timer_us_gettime64() - t;
}

void dc_hud_start(void) {
    static int on;
    if (on) return;
    on = 1;
    t0_ms = (uint32_t)timer_ms_gettime64();
    vblank_handler_add(vbl, NULL);
}
