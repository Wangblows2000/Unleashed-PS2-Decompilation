/* dc_crumb: see dc_crumb.h. A 3x5 hex font at 2x, rows of "R AAAAAAAA BBBBBBBB" at the left of the frame, drawn into
 * the fields the video output reads now (FB_R_SOF1/2), any of the 4 framebuffer depths. Also called from IRQ context. */
#include "dc_crumb.h"

#define FB_R_CTRL (*(volatile uint32_t *)0xA05F8044u)
#define FB_R_SOF1 (*(volatile uint32_t *)0xA05F8050u)
#define FB_R_SOF2 (*(volatile uint32_t *)0xA05F8054u)
#define FB_R_SIZE (*(volatile uint32_t *)0xA05F805Cu)

static const uint16_t glyph[17] = {   /* 3x5, row-major, bit 14 = top-left */
    075557, 026227, 071747, 071717, 055711, 074717, 074757, 071111, 075757, 075717, 075755, 065656, 074447, 065556,
    074647, 074644, 000000 };

static void plot(uint32_t base, uint32_t stride, int bpp, int x, int y, int on) {
    volatile uint8_t *p = (volatile uint8_t *)(0xA5000000u + base + (uint32_t)y * stride + (uint32_t)x * (uint32_t)bpp);
    uint32_t c = on ? 0xFFFFFFFFu : 0;
    if (bpp == 2) *(volatile uint16_t *)p = (uint16_t)c;
    else if (bpp == 4) *(volatile uint32_t *)p = c;
    else { p[0] = (uint8_t)c; p[1] = (uint8_t)c; p[2] = (uint8_t)c; }
}
static void draw(uint32_t base, uint32_t stride, int bpp, int x0, int y0, const uint8_t *s, int n) {
    for (int i = 0; i < n; i++) {
        uint16_t g = glyph[s[i]];
        for (int gy = 0; gy < 6; gy++) for (int gx = 0; gx < 4; gx++) {
            int on = gx < 3 && gy < 5 && ((g >> (14 - gy * 3 - gx)) & 1);
            for (int dy = 0; dy < 2; dy++) for (int dx = 0; dx < 2; dx++) plot(base, stride, bpp, x0 + i * 8 + gx * 2 + dx, y0 + gy * 2 + dy, on);
        }
    }
}
static uint32_t va_[16], vb_[16], seen;
static void draw_row(int row, uint32_t a, uint32_t b, uint32_t f1, uint32_t f2, uint32_t stride, int bpp);
/* Rows drawn at once: rare events (disc, page-in, resume, abort, checksums, movie). The frequent ones (DMA, DMA IRQ, TA,
 * flip, audio put, TLB miss: up to thousands per second) are only stored and drawn with every row on the 1 s tick and on
 * an abort, so after a hard lock they are at most ~1 s old. Drawing all of them at once cost the movie ~7x its dropped
 * frames (b178/b179: 22 -> 173 per 20 s in flycast). */
#define CR_NOW ((1u << CR_DISC) | (1u << CR_DISC_END) | (1u << CR_MOVIE) | (1u << CR_PAGER) | (1u << CR_RESUME) | \
                (1u << CR_ABORT) | (1u << CR_L2W) | (1u << CR_L2R) | (1u << CR_TICK))
/* Immediate rows other than the tick and an abort draw at most once per 8 flips: disc reads, ANON page faults and
 * resumes reach hundreds per second in late Dragon Road, and drawing each cost 42 ms/frame (b194p PROF window 15,
 * draw.constprop.0 14 % of samples). A suppressed row is stored and drawn on the next tick, so after a hang (no flips)
 * the first event still draws at once and the tick keeps every row at most ~1 s old. */
static uint32_t flips, last_now = 0x80000000u;
void dc_crumb(int row, uint32_t a, uint32_t b) {
    row &= 15;
    if (row == CR_FLIP) flips++;
    int now = CR_NOW >> row & 1u;
    if (now && row != CR_TICK && row != CR_ABORT) {
        if (flips - last_now < 8u) now = 0; else last_now = flips;
    }
    if (!now) { va_[row] = a; vb_[row] = b; seen |= 1u << row; return; }
    static const int depth[4] = { 2, 2, 3, 4 };
    int bpp = depth[(FB_R_CTRL >> 2) & 3];
    uint32_t sz = FB_R_SIZE, w = (sz & 0x3FFu) + 1, mod = (sz >> 20) & 0x3FFu;
    uint32_t stride = (w + mod - 1) * 4;               /* bytes from one line of this field to its next */
    if (w * 4 / (uint32_t)bpp < 200 || stride > 8192) return;
    uint32_t f1 = FB_R_SOF1 & 0x00FFFFFCu, f2 = FB_R_SOF2 & 0x00FFFFFCu;
    va_[row] = a; vb_[row] = b; seen |= 1u << row;
    /* every row only on the 1 s tick or an abort: redrawing all rows on each flip (FB_R_SOF1 changes every frame) cost
     * 2.4 ms per frame in Dragon Road (b190p PROF, draw.constprop.0 from draw_row: ~58k uncached pixel stores). After a
     * hang there are no more flips and the tick redraws everything, so the hang report is unchanged. */
    if (row == CR_TICK || row == CR_ABORT) {
        for (int k = 0; k < 16; k++) if (seen >> k & 1) draw_row(k, va_[k], vb_[k], f1, f2, stride, bpp);
    } else draw_row(row, a, b, f1, f2, stride, bpp);
}
static void draw_row(int row, uint32_t a, uint32_t b, uint32_t f1, uint32_t f2, uint32_t stride, int bpp) {
    uint8_t s[19];
    s[0] = (uint8_t)(row & 15); s[1] = 16;
    for (int i = 0; i < 8; i++) s[2 + i] = (uint8_t)((a >> (28 - 4 * i)) & 15);
    s[10] = 16;
    for (int i = 0; i < 8; i++) s[11 + i] = (uint8_t)((b >> (28 - 4 * i)) & 15);
    int y = 24 + row * 12;
    draw(f1, stride, bpp, 40, y, s, 19);
    if (f2 != f1) draw(f2, stride, bpp, 40, y, s, 19);
}
