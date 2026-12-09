/* dc_hud: runtime performance line for hardware tests (no build flag, no cost while hidden beyond one maple lookup per
 * vblank). Toggle: hold LEFT TRIGGER + RIGHT TRIGGER + Y on controller 1 (both triggers > 200), a press edge toggles.
 * Line (top left of the displayed frame): "FPS 4.9 204MS PI 0.0/S SK 1.2/S"
 *   FPS/MS  PVR frames rendered per second, and the mean frame period over the last second (pvr_get_stats frame_count)
 *   PI      .cold page-ins per second (dc_cold_pageins: each is a 64 KiB GD-ROM read + inflate, a seek on hardware)
 *   SK      GD-ROM requests per second (dc_disc_stats.reqs; every request that misses the drive cache is a seek)
 * Drawn by the vblank handler straight into the displayed frame buffer (FB_R_SOF1, depth from FB_R_CTRL), 2x scaled
 * 5x7 glyphs on a black bar, redrawn every vblank so it survives the game's flips. The game's own pad reads are not
 * affected (cont state is only read). */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <arch/timer.h>
#include <dc/vblank.h>
#include <dc/pvr.h>
#include <dc/maple.h>
#include <dc/maple/controller.h>
#include "../platform/dc_disc.h"

uint32_t dc_cold_pageins(void) __attribute__((weak));

#define REG(a) (*(volatile uint32_t *)(0xA05F8000u + (a)))
#define FB_R_CTRL 0x44
#define FB_R_SOF1 0x50
#define FB_R_SIZE 0x5C

/* 5x7 glyphs, 5 columns per row, MSB = left; chars: 0-9 . / : space F P S M I K A */
static const char glyph_chars[] = "0123456789./: FPSMIKA";
static const uint8_t glyph[][7] = {
    {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14}, {14,17,1,2,4,8,31}, {31,2,4,2,1,17,14}, {2,6,10,18,31,2,2},
    {31,16,30,1,1,17,14}, {6,8,16,30,17,17,14}, {31,1,2,4,8,8,8}, {14,17,17,14,17,17,14}, {14,17,17,15,1,2,12},
    {0,0,0,0,0,12,12}, {1,1,2,4,8,16,16}, {0,12,12,0,12,12,0}, {0,0,0,0,0,0,0},
    {31,16,16,30,16,16,16}, {30,17,17,30,16,16,16}, {15,16,16,14,1,1,30}, {17,27,21,21,17,17,17}, {14,4,4,4,4,4,14},
    {17,18,20,24,20,18,17}, {14,17,17,31,17,17,17},
};

static volatile int hud_on;
static char line[64] = "";
static uint32_t last_ms, last_fr, last_pi, last_rq;
static int combo_prev, hud_inited;

static void put_px(uint32_t base, uint32_t depth, uint32_t stride, uint32_t x, uint32_t y, uint32_t on) {
    uint32_t col = on ? 0xFFFFFFu : 0;
    if (depth < 2) {      /* 0: RGB555, 1: RGB565 */
        uint16_t v = on ? 0xFFFF : 0;
        *(volatile uint16_t *)(0xA5000000u + base + y * stride + x * 2) = v;
    } else if (depth == 2) {  /* RGB888 packed */
        volatile uint8_t *p = (volatile uint8_t *)(0xA5000000u + base + y * stride + x * 3);
        p[0] = p[1] = p[2] = on ? 0xFF : 0;
    } else {
        *(volatile uint32_t *)(0xA5000000u + base + y * stride + x * 4) = col;
    }
}

static void draw(void) {
    uint32_t ctrl = REG(FB_R_CTRL), depth = (ctrl >> 2) & 3, base = REG(FB_R_SOF1) & 0x00FFFFFFu;
    uint32_t sz = REG(FB_R_SIZE), w = (sz & 0x3FF) + 1;            /* words per line (32 bit) minus 1 */
    uint32_t mod = ((sz >> 20) & 0x3FF);                            /* modulus (words) */
    uint32_t stride = (w + mod) * 4;                                /* bytes per line; (w+mod-?)*4 per KOS vid_set_start */
    uint32_t n = strlen(line), x0 = 8, y0 = 8, sc = 2, bar_w = n * 6 * sc + 4, bar_h = 7 * sc + 4;
    for (uint32_t y = 0; y < bar_h; y++)
        for (uint32_t x = 0; x < bar_w; x++) {
            uint32_t gx = x < 2 ? 99 : (x - 2) / sc, gy = y < 2 ? 99 : (y - 2) / sc, on = 0;
            if (gx < n * 6 && gy < 7 && gx % 6 < 5) {
                const char *p = strchr(glyph_chars, line[gx / 6]);
                if (p && line[gx / 6]) on = (glyph[p - glyph_chars][gy] >> (4 - gx % 6)) & 1;
            }
            put_px(base, depth, stride, x0 + x, y0 + y, on);
        }
}

static void update_text(uint32_t now) {
    pvr_stats_t st;
    if (pvr_get_stats(&st) < 0) return;
    uint32_t dt = now - last_ms, fr = (uint32_t)st.frame_count - last_fr;
    uint32_t pi = dc_cold_pageins ? dc_cold_pageins() : 0, rq = dc_disc_stats.reqs;
    if (!dt) return;
    uint32_t fps10 = fr * 10000 / dt, ms = fr ? dt / fr : 0, pi10 = (pi - last_pi) * 10000 / dt, rq10 = (rq - last_rq) * 10000 / dt;
    snprintf(line, sizeof line, "FPS %u.%u %uMS PI %u.%u/S SK %u.%u/S", (unsigned)(fps10 / 10), (unsigned)(fps10 % 10), (unsigned)ms,
             (unsigned)(pi10 / 10), (unsigned)(pi10 % 10), (unsigned)(rq10 / 10), (unsigned)(rq10 % 10));
    last_ms = now; last_fr = (uint32_t)st.frame_count; last_pi = pi; last_rq = rq;
}

static void vbl(uint32_t code, void *data) {
    (void)code; (void)data;
    maple_device_t *d = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
    if (d) {
        cont_state_t *s = (cont_state_t *)maple_dev_status(d);
        int c = s && s->ltrig > 200 && s->rtrig > 200 && (s->buttons & CONT_Y);
        if (c && !combo_prev) {
            hud_on = !hud_on;
            if (hud_on) { last_ms = (uint32_t)timer_ms_gettime64(); last_fr = 0; last_pi = 0; last_rq = dc_disc_stats.reqs; line[0] = 0; }
        }
        combo_prev = c;
    }
    if (!hud_on) return;
    uint32_t now = (uint32_t)timer_ms_gettime64();
    if (now - last_ms >= 1000) update_text(now);
    if (line[0]) draw();
}

__attribute__((constructor)) static void dc_hud_ctor(void) {
    if (!hud_inited) { hud_inited = 1; vblank_handler_add(vbl, NULL); }
}
