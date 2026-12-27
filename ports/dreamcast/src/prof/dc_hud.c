/* dc_hud: the always-on perf line (diagnostics disc; replaces the old L+R+Y toggled HUD). Top left of the picture:
 *   U33.4/61 29.9/s F4.1/8 P120 D15 A3 C40
 * Every character costs VRAM writes in each picture (about 8 us), so what has nothing to say is not drawn: D, A, C at 0, R (system bus
 * revision) at 11, X when the boot self-test passed and there was no fault, H on discs with NOSTATS=1.
 *   U  ms per game update over the last second: average / worst (dc_fskip_flip: time between game updates)
 *   /s game updates per second
 *   F  new pictures shown per second (displayed buffer changes). Frame Skip Auto runs several updates per picture, so U
 *      and /s alone look better than what is on screen; the drawn frame's own time is near U's worst value.
 *      After the /: one picture in so many updates at this moment (1 = every update is drawn)
 *   P  ms per second waiting on the PVR: pvr_wait_ready / render done (pvr_ta.c) + TA / texture DMA waits (dc_dma_wait)
 *   D  ms per second the GD-ROM drive was busy (dc_disc_stats.busy_us; includes the reads of code page-ins)
 *   A  ms per second on AICA / G2: G2 DMA waits + CPU copies to sound RAM (G2 FIFO)
 *   C  ms per second in .cold code page-ins (L2 VRAM copy or disc read + decode, dc_cold.c cold_fill)
 *   T  PVR render timeouts since boot, once there was one (pvr_wait_ready gave up; the 20th paints the hang report)
 *   K  n/m: scenes not rendered because the TA ran out of room / why, all of them (src/pvr/pvr_ta.c scene_over: 8 pointers, 4 vertices, 1 2 by the registers)
 *   L  TA list continuations since boot / longest wait for the TA before one in us (pvr_ta.c ta_pass_begin), once there was one
 *   H  us this line itself costs per drawn frame (text rebuild + framebuffer writes, last window; 330 = 1% of 33 ms)
 *   E  bits of SB_ISTERR that came for the first time / stage . section, all hexadecimal: the last such interrupt since boot (dc_hwwatch.h dc_holly_rec)
 *   X  VRAM faults since boot. No X = none, and the boot self-test proved that the read-back sees a damaged line; X? = it did
 *      not run, X! = it failed (a missing count proves nothing then). Else a letter and a count per kind, in place of A and H:
 *      a textures wrong right after upload, b textures changed later, c L2 pages (code, overlay, file) damaged in VRAM, d L2
 *      pages misread, e PVR DMAs that ended wrong; game memory kept in VRAM: f lines that arrived damaged (written again),
 *      g pages that came back damaged (no good copy), h misread, i lines no rewrite repaired (the page went elsewhere)
 *   Q  CPU bursts to the TA / texture port that found its FIFO not empty and waited, since boot (dc_dma.c), once there was one
 * The window is one second, stretched (up to 5 s) until it holds a game update, so a 1 fps run still shows U.
 * Cost: the counters are added at existing wait points only (src/platform/dc_hwwatch.h). This vblank handler reads the
 * timer every 15th vblank, rebuilds the text and its 1-bit bitmap once per window, and otherwise only copies that bitmap
 * into the displayed framebuffer when the displayed buffer changes (a new frame: FB_R_SOF1): each picture is rendered over
 * the last line, so each needs it once - ~1.6 k 32-bit VRAM writes (glyph pairs and their drop shadow only) at 16 bpp.
 * The whole box is cleared only over an older line, a new text waits for the next picture. Glyphs: the hang report's cached 12x16 BIOS font (dc_hwwatch.c). Registered by
 * dc_hw_watch_start after pvr_init, so it runs after KOS's flip in the same vblank. Stops once a hang report is painted. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <arch/timer.h>
#include <dc/vblank.h>
#include "../platform/dc_disc.h"
#include "../platform/dc_hwwatch.h"

extern uint16_t dc_hw_gly[95][16];

#define REG(a) (*(volatile uint32_t *)(0xA05F8000u + (a)))
#define NCH  48                                 /* text columns */
#define MX   4                                  /* left / right margin px */
#define BH   (12 + 2 * 1)                       /* bitmap rows: 1 + glyph 16 OR-merged to 12 + 1 (shadow) */
#define BWW  ((NCH * 12 + 2 * MX + 31) / 32)    /* bitmap words per row */
#define X0   32                                 /* top left on screen (inside a TV's safe area) */
#define Y0   24

static char txt[160];                            /* NCH columns drawn */
static uint32_t bm[BH][BWW], bw;                /* 1-bit rows, MSB = left; bw = width px (even) */
/* What draw() writes: only the pixel pairs of the glyphs and their 1-row drop shadow (~half of the box, so ~half the
 * VRAM writes of a filled box), sorted by row and then by colour, so that the loop has nothing to look up: ent = byte offset of the pair at
 * 16 bpp (pair index * 4); row y in colour c (left lit << 0 | right lit << 1; 0 = shadow) is [first[y][c], first[y][c + 1]), one row's end
 * the next one's start. */
static int16_t ent[BH * (NCH * 12 + 2 * MX) / 2];
static uint16_t first[BH][5];
static uint32_t drawn_sof, vb, t0_ms, n0, s0, p0[DCP_N];
static uint64_t busy0;
static int have;
/* A buffer can be shown again without a new render (repeated flip, stalled picture), still carrying a line. The box's first
 * pair (margin, never a glyph) tells: MARK and the number of its text, near black, gone once the PVR rendered the buffer.
 * This text: nothing to do; an older one: the box is cleared first; none: only the glyph pairs. bwm = widest text so far. */
#define MARK 0x1822u                            /* 565, left pixel; right pixel: 2 bits of the number in each colour */
static uint32_t bwm, mark;
static int late;                                /* a new text no picture carries yet */
static uint32_t pic_sof, pics;              /* F: displayed buffer changes, this window */
static uint32_t self_us, self_n;            /* this file's own time and the frames it drew, this window */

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
            uint32_t *r = bm[1 + gy * 3 / 4], w = x >> 5, sh = x & 31;
            if (sh <= 20) r[w] |= g << (20 - sh);
            else { r[w] |= g >> (sh - 20); r[w + 1] |= g << (52 - sh); }
        }
    }
    bw = (nc * 12 + 2 * MX + 1) & ~1u;
    uint32_t ne = 0;
    for (uint32_t y = 0; y < BH; y++) {
        static int16_t by[4][(NCH * 12 + 2 * MX) / 2];  /* one pass over the row, a bin a colour */
        uint32_t nb[4] = { 0, 0, 0, 0 };
        for (uint32_t x = 0; x < bw; x += 2) {
            uint32_t lit = bm[y][x >> 5] << (x & 31) >> 30, up = y ? bm[y - 1][x >> 5] << (x & 31) >> 30 : 0;
            if (lit | up) { const uint32_t c = lit >> 1 | (lit & 1) << 1; by[c][nb[c]++] = (int16_t)(x << 1); }
        }
        for (uint32_t c = 0; c < 4; c++) {
            first[y][c] = (uint16_t)ne;
            for (uint32_t i = 0; i < nb[c]; i++) ent[ne++] = by[c][i];
        }
        first[y][4] = (uint16_t)ne;
    }
    if (bw > bwm) bwm = bw;
    static uint32_t gen;
    gen++;
    mark = MARK | ((gen & 3) | (gen & 12) << 3 | (gen & 48) << 7) << 16;
    have = late = 1;
}

static void px(volatile uint8_t *ln, uint32_t x, uint32_t bpp, uint32_t on) {
    if (bpp == 4) ((volatile uint32_t *)ln)[x] = on ? 0xFFFFFFFFu : 0;
    else { volatile uint8_t *q = ln + 3 * x; q[0] = q[1] = q[2] = on ? 0xFF : 0; }
}
static void draw(void) {
    static const int depth[4] = { 2, 2, 3, 4 };
    uint32_t ctrl = REG(0x44), sz = REG(0x5C);
    if (!(ctrl & 1)) return;                    /* display off */
    uint32_t wl = (sz & 0x3FFu) + 1, mod = (sz >> 20) & 0x3FFu, bpp = (uint32_t)depth[(ctrl >> 2) & 3];
    uint32_t stride = (wl + (mod ? mod : 1) - 1) * 4, w = wl * 4 / bpp, il = (REG(0xD0) >> 4) & 1;
    uint32_t s1 = REG(0x50) & 0x007FFFFCu, s2 = REG(0x54) & 0x007FFFFCu;
    if (w < X0 + bwm || stride > 8192) return;
    volatile uint32_t *mk = NULL;
    int full = 1;                               /* (other depths: always) */
    late = 0;
    if (bpp == 2) {
        mk = (volatile uint32_t *)(0xA5000000u + (((il && (Y0 & 1) ? s2 : s1) + (il ? Y0 >> 1 : Y0) * stride) & 0x007FFFFFu) + X0 * 2);
        const uint32_t m = *mk;
        if (m == mark) return;
        full = (m & 0xFFFFu) == MARK && !(m >> 16 & ~0x1863u);
    }
    for (uint32_t y = 0; y < BH; y++) {
        uint32_t fy = Y0 + y, base = il ? ((fy & 1) ? s2 : s1) : s1, row = il ? fy >> 1 : fy;
        volatile uint8_t *ln = (volatile uint8_t *)(0xA5000000u + ((base + row * stride) & 0x007FFFFFu));
        if (bpp == 2) {                         /* 2 px per 32-bit write; little-endian: low half = left pixel */
            static const uint32_t lut[4] = { 0, 0x0000FFFFu, 0xFFFF0000u, 0xFFFFFFFFu };
            volatile uint8_t *d = ln + X0 * 2;
            if (full) for (uint32_t x = 0; x < bwm; x += 2) *(volatile uint32_t *)(d + x * 2) = 0;
            for (uint32_t c = full ? 1 : 0; c < 4; c++) {
                const uint32_t v = lut[c];
                const int16_t *e = ent + first[y][c];
                for (int n = first[y][c + 1] - first[y][c]; n > 0; n--) *(volatile uint32_t *)(d + *e++) = v;
            }
        } else {
            if (full) for (uint32_t x = 0; x < bwm; x++) px(ln, X0 + x, bpp, 0);
            for (uint32_t c = full ? 1 : 0; c < 4; c++) for (uint32_t i = first[y][c]; i < first[y][c + 1]; i++) {
                const uint32_t x = X0 + ((uint32_t)ent[i] >> 1);
                px(ln, x, bpp, c & 1); px(ln, x + 1, bpp, c >> 1);
            }
        }
    }
    if (mk) *mk = mark;
}

static void vbl(uint32_t code, void *data) {   /* IRQ context */
    (void)code; (void)data;
    if (dc_hw_reported) return;                 /* the hang report owns the screen */
    int check = ++vb >= 15;
    uint32_t sof = REG(0x50);
    if (!check && (!have || sof == drawn_sof)) return;   /* this frame already carries the line */
    if (sof != pic_sof) { pic_sof = sof; pics++; }
#ifndef DC_NOSTATS
    uint32_t t = (uint32_t)timer_us_gettime64();         /* H: own cost, measured where it runs */
#endif
    if (check) {
        vb = 0;
        if (late && sof == drawn_sof) drawn_sof = ~sof;  /* 15 fields and no new picture: over the old line */
        uint32_t now = (uint32_t)timer_ms_gettime64();
        if (now - t0_ms >= 1000) build(now);
    }
    if (have && sof != drawn_sof) { drawn_sof = sof; draw(); self_n++; }
#ifndef DC_NOSTATS
    self_us += (uint32_t)timer_us_gettime64() - t;
#endif
}

#ifndef DC_NOSTATS
/* "slow: ..." serial line for every game update of SLOW_US or more, with what the wait counters took meanwhile (all
 * threads; page-ins, re-reads and the drive overlap): so a stall in a log names its cause. Called once per update. */
#define SLOW_US 200000u
extern void dc_vm_slow_us(uint32_t v[3]) __attribute__((weak));   /* src/mem/dc_vmem.c: ANON codec, file re-reads with their lock wait, AD pass */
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
    static int on;
    if (on) return;
    on = 1;
    t0_ms = (uint32_t)timer_ms_gettime64();
    vblank_handler_add(vbl, NULL);
}
