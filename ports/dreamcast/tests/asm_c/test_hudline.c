/* Perf line (src/prof/dc_hud.c): its texture, read as the PVR does (VQ, twiddled, 1024 x 16), must show the current text after every
 * picture on a BENCH=1 disc; on any other the text is made, but no width, no texture. The line: each glyph's rows merged to 12, a shadow one row below, nothing else, whatever texts came before. */
#include <stdint.h>
#include <stdlib.h>
#include <sys/mman.h>
static uint64_t now_us;
#include HUD_C
uint16_t dc_hw_gly[95][16];
dc_disc_stats_t dc_disc_stats;
#ifdef DC_BENCH
void dc_bench_upd(uint32_t us) { (void)us; }
#endif
static uint16_t vram[TXB / 2 + 64];
static uint32_t allocs;
void *pvr_mem_malloc(size_t n) { allocs++; return n == TXB ? vram + 32 : NULL; }
static uint32_t rs = 7;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t tw(uint32_t y, uint32_t x) { uint32_t r = 0; for (int i = 0; i < 3; i++) r |= (y >> i & 1) << (2 * i) | (x >> i & 1) << (2 * i + 1); return r; }
static uint16_t texel(uint32_t x, uint32_t y) {
    const uint8_t *t = (const uint8_t *)(vram + 32);
    const uint32_t cx = x / 2, cy = y / 2, c = t[2048 + (cx >> 3) * 64 + tw(cy, cx & 7)];
    return ((const uint16_t *)t)[4 * c + (y & 1) + 2 * (x & 1)];
}
int main(void) {
    if (mmap((void *)0xA05F6000ul, 0x4000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { puts("map"); return 2; }
    for (int c = 1; c < 95; c++) for (int y = 0; y < 16; y++) dc_hw_gly[c][y] = (uint16_t)(rnd() & rnd() & 0xFFF);
    memset(vram, 0xAA, sizeof vram);
    dc_hud_start(); dc_perf_vtest = 1;
    uint64_t lens = 0; uint32_t bad = 0, texts = 0; char last[160] = "";
    for (uint32_t f = 0; f < 60000; f++) {
        now_us += rnd() % 60000;
        dc_perf_update(rnd() % 90000 + 1000); dc_perf_us[DCP_PVR] += rnd() % 40000; dc_perf_us[DCP_COLD] += rnd() % 9 ? 0 : 300000;
        if (rnd() % 3000 == 0) dc_perf_passes = rnd() % 5000;
        if (rnd() % 3000 == 0) dc_perf_fifo = rnd() % 3 ? 0 : rnd();
        void *t; const uint32_t w = dc_hud_line(&t), n = strlen(txt) < NCH ? strlen(txt) : NCH;
        if (!strcmp(txt, last)) continue;
        strcpy(last, txt); texts++; lens |= 1ull << n;
#ifndef DC_BENCH
        if (w || allocs || txt[0] != 'U') { bad++; continue; }
        for (uint32_t i = 0; i < sizeof vram / 2; i++) if (vram[i] != 0xAAAA) { bad++; break; }
        continue;
#endif
        uint32_t e = w != 12 * n + 2 * MX || t != (void *)(vram + 32);
        for (uint32_t x = 0; x < 1024; x++) {
            const uint32_t i = x < MX ? NCH : (x - MX) / 12, c = i < n ? (uint8_t)txt[i] : 32; uint32_t col = 0;
            for (int gy = 0; gy < 16; gy++) if (dc_hw_gly[c - 32][gy] >> (11 - (x - MX) % 12) & 1) col |= 1u << (1 + gy * 3 / 4);
            for (uint32_t y = 0; y < 16; y++) e |= texel(x, y) != (col >> y & 1 ? 0xFFFF : col << 1 >> y & 1 ? 0x8000 : 0);
        }
        for (int i = 0; i < 32; i++) e |= vram[i] != 0xAAAA || vram[TXB / 2 + 32 + i] != 0xAAAA;
        if (e && bad++ < 5) printf("test_hudline: picture %u: wrong line '%s'\n", f, txt);
    }
    printf("test_hudline: 60000 pictures%s, %u texts, %d lengths, %u bad: %s\n",
#ifdef DC_BENCH
           " (BENCH=1)",
#else
           " (game: nothing drawn)",
#endif
           texts, __builtin_popcountll(lens), bad, bad ? "FAIL" : "PASS");
    return bad != 0 || texts < 500;
}
