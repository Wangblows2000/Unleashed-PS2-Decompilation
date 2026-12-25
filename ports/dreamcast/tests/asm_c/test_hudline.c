/* Perf line on the picture (src/prof/dc_hud.c): pictures rendered over, shown again, stalled; after each field the line must be the one of
 * the current text (up to 15 fields later: the last one), whole, with nothing left of an older one. The original is included as it is. */
#include <stdint.h>
#include <stdlib.h>
#include <sys/mman.h>
static uint64_t now_us; static uint32_t writes;
#include HUD_C
uint16_t dc_hw_gly[95][16];
dc_disc_stats_t dc_disc_stats;
int vblank_handler_add(void *f, void *d) { (void)f; (void)d; return 0; }
#define ST 1280u
static uint16_t *fbuf(uint32_t o) { return (uint16_t *)(uintptr_t)(0xA5000000u + o); }
static uint32_t rs = 7;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
/* 1: buffer o shows bitmap b (w px) as a line drawn on a fresh picture or on an older line: lit white, shadow black, the rest the picture or black */
static uint32_t pat[3];
static int shows(uint32_t o, const uint32_t b[BH][BWW], uint32_t w) {
    for (uint32_t y = 0; y < BH; y++) for (uint32_t x = 0; x < BWW * 32; x++) {
        const uint16_t px = fbuf(o + (Y0 + y) * ST)[X0 + x];
        if (!y && x < 2) continue;                                  /* the mark */
        const int lit = x < w && b[y][x >> 5] << (x & 31) >> 31, up = y && x < w && b[y - 1][x >> 5] << (x & 31) >> 31;
        if (lit ? px != 0xFFFF : up ? px != 0 : px != 0 && px != (uint16_t)pat[o >> 20]) return 0;
    }
    return 1;
}
int main(void) {
    if (mmap((void *)0xA5000000ul, 1 << 22, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED
        || mmap((void *)0xA05F6000ul, 0x4000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { puts("map"); return 2; }
    for (int c = 1; c < 95; c++) for (int y = 1; y < 15; y++) dc_hw_gly[c][y] = (uint16_t)(rnd() & rnd() & 0xFFF);
    dc_perf_vtest = 1;
    REG(0x44) = 1 | 1 << 2; REG(0x5C) = 1u << 20 | 319;
    uint32_t cur = 0, bad = 0, age = 0, pn = 0, shown = 0, again = 0, stall = 0, lines = 0;
    static uint32_t ob[BH][BWW], pb[BH][BWW]; uint32_t ow = 0, pw = 0;
    for (uint32_t f = 0; f < 200000; f++) {
        now_us += 16683;
        if (stall) stall--;
        else if (rnd() % 3 == 0) {                                  /* a flip: rendered, or (1 in 8) an old buffer again */
            cur = (cur + 1 + (rnd() % 5 == 0)) % 3;
            if (rnd() & 7) { pat[cur] = rnd() & 0xFFFE; for (uint32_t i = 0; i < 48 * ST / 2; i++) fbuf(cur << 20)[i] = (uint16_t)pat[cur]; pn++; } else again++;
            dc_perf_update(rnd() % 90000 + 1000); dc_perf_us[DCP_PVR] += rnd() % 40000; dc_perf_us[DCP_COLD] += rnd() % 9 ? 0 : 300000;
            if (rnd() % 400 == 0) stall = rnd() % 900;
        }
        REG(0x50) = cur << 20; REG(0x54) = (cur << 20) + ST;
        const uint32_t g = mark;
        memcpy(ob, bm, sizeof ob); ow = bw;
        vbl(0, 0);
        if (mark != g) { memcpy(pb, ob, sizeof pb); pw = ow; age = 0; lines++; } else age++;
        if (!have) continue;
        if (shows(cur << 20, bm, bw)) shown++;
        else if (age > 15 || !lines || !shows(cur << 20, pb, pw)) { if (bad++ < 5) printf("test_hudline: field %u: wrong line (text %u fields old)\n", f, age); }
    }
    printf("test_hudline: 200000 fields, %u pictures, %u shown again, %u texts, %u fields with the current text, %u writes a picture, %u bad: %s\n", pn, again, lines, shown, writes / pn, bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
