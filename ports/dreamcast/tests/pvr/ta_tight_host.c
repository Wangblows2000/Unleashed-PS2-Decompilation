/* Host test of send_tight (src/pvr/pvr_ta.c). Run: tests/pvr/ta_tight.sh
 * Random scenes, most of them far too large for the pointer room, go through it to a model of the TA (objects of up to 6 triangles, a pointer in each tile of the
 * box, blocks from the overflow area, the register as on the console): the room is never passed; no entry is lost, only x and y change, of whole strips; the HUD (the
 * translucent list's last entries, small) comes whole; a scene that fits by far is not changed. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pvr_ta.h"
#define ta_udiv(a, b) ((a) / (b))
uint8_t ta_pool[TA_NCHUNKS << (TA_CHUNK_SHIFT + 5)] __attribute__((aligned(32))); static uint8_t orig[sizeof ta_pool];
uint16_t ta_chunk[TA_NLISTS][TA_NCHUNKS]; uint32_t ta_cnt[TA_NLISTS], ta_pass;
enum { PVR_TA_OPB_START, PVR_TA_OPB_END, PVR_TA_OPB_INIT };
#define PVR_GET(r) ((r) == PVR_TA_OPB_INIT ? 0u : 4u * TA_OPB_CAP)
static uint32_t dc_perf_held_why;
static uint32_t cnt[TA_NLISTS][TA_TILES], words;            /* the TA */
static struct { float b[4]; uint32_t n; float p[2][2]; } ob;
static void object(int l) {
    if (ob.n >= 3) for (int y = 0; y < 15; y++) for (int x = 0; x < 20; x++)
        if (ob.b[0] < 32 * x + 32 && ob.b[2] >= 32 * x && ob.b[1] < 32 * y + 32 && ob.b[3] >= 32 * y) {
            const uint32_t B = l == TA_PT ? TA_OPB_PT : TA_OPB_OP;
            if (cnt[l][20 * y + x] && cnt[l][20 * y + x] % (B - 1) == 0) words += B;
            cnt[l][20 * y + x]++;
        }
}
static void vert(float x, float y) {
    if (!ob.n) { ob.b[0] = ob.b[2] = x; ob.b[1] = ob.b[3] = y; }
    if (x < ob.b[0]) ob.b[0] = x;
    if (x > ob.b[2]) ob.b[2] = x;
    if (y < ob.b[1]) ob.b[1] = y;
    if (y > ob.b[3]) ob.b[3] = y;
    ob.p[0][0] = ob.p[1][0]; ob.p[0][1] = ob.p[1][1]; ob.p[1][0] = x; ob.p[1][1] = y; ob.n++;
}
uint32_t ta_opb_sent(void) { return words; }
static uint32_t next;
static int bad;
#define BAD(...) do { if (bad++ < 9) { printf("FAIL " __VA_ARGS__); putchar('\n'); } } while (0)
static void send_range(int l, uint32_t s, uint32_t e, int open) {
    if (s != next) BAD("entry %u sent, %u expected", s, next);
    next = e;
    for (; s < e; s++) {
        const uint32_t *p = ta_entry(l, s); const float *f = (const float *)p;
        if (p[0] < 0xE0000000u) { ob.n = 0; continue; }
        vert(f[1], f[2]);
        if (p[0] >= 0xF0000000u) { object(l); ob.n = 0; }
        else if (ob.n == 8) { object(l); float q[2][2]; memcpy(q, ob.p, sizeof q); ob.n = 0; vert(q[0][0], q[0][1]); vert(q[1][0], q[1][1]); }
    }
}
#include "t.inc"
static float rf(float a, float b) { return a + (b - a) * (float)rand() / (float)RAND_MAX; }
int main(void) {
    uint32_t most = 0, cut = 0, whole = 0, over = 0;
    for (int c = 0; c < 3000; c++) {
        const float big = c % 5 ? rf(0, 1) : 0;             /* how many of the strips are large */
        uint32_t used = 0, hud = 0;
        for (int l = 0; l < TA_NLISTS; l++) {
            const uint32_t want = 1u + (uint32_t)rand() % 1100u; ta_cnt[l] = 0;
            for (uint32_t i = 0; i * TA_CHUNK < want + 140; i++) ta_chunk[l][i] = (uint16_t)used++;
            for (int part = 0; part <= (l == TA_TR); part++) {
                if (part) hud = ta_cnt[l];
                const uint32_t to = part ? ta_cnt[l] + 60 : want;
                while (ta_cnt[l] < to) {
                    uint32_t *p = ta_entry(l, ta_cnt[l]);
                    memset(p, 0, 32);
                    if (!ta_cnt[l] || !(rand() & 7)) { p[0] = 0x80840000u; ta_cnt[l]++; if (ta_cnt[l] >= to) break; }
                    const uint32_t n = 3 + (uint32_t)rand() % (part ? 4 : 1 << rand() % 6);
                    const int g = !part && rf(0, 1) < big; const float x = rf(-50, 640), y = rf(-50, 480), r = g ? rf(100, 900) : 12;
                    for (uint32_t i = 0; i < n; i++) {
                        p = ta_entry(l, ta_cnt[l]++); memset(p, 0, 32); p[0] = i + 1 == n ? 0xF0000000u : 0xE0000000u; p[6] = (uint32_t)rand();
                        ((float *)p)[1] = x + rf(-r, r); ((float *)p)[2] = y + rf(-r, r);
                    }
                }
            }
        }
        memcpy(orig, ta_pool, sizeof orig); memset(cnt, 0, sizeof cnt); words = 0; dc_perf_held_why = 0;
        for (int l = 0; l < TA_NLISTS; l++) { next = 0; ob.n = 0; send_range(l, 0, ta_cnt[l], 0); }
        const uint32_t need = words; if (need > TA_OPB_CAP) over++;
        memset(cnt, 0, sizeof cnt); words = 0;
        for (int l = 0; l < TA_NLISTS; l++) { next = 0; ob.n = 0; send_tight(l, 0, ta_cnt[l], 0); if (next != ta_cnt[l]) BAD("case %d list %d: %u of %u entries", c, l, next, ta_cnt[l]); }
        if (words > TA_OPB_CAP) BAD("case %d: %u words of %u", c, words, TA_OPB_CAP);
        if (words > most) most = words;
        int moved = 0;
        for (int l = 0; l < TA_NLISTS; l++) {
            int st = -1;                                    /* the strip so far: -1 none, 0 as it was, 1 dropped */
            for (uint32_t i = 0; i < ta_cnt[l]; i++) {
                const uint32_t *p = ta_entry(l, i), *o = (const uint32_t *)(orig + ((const uint8_t *)p - ta_pool));
                const int m = p[1] != o[1] || p[2] != o[2];
                if (p[0] != o[0] || memcmp(p + 3, o + 3, 20)) BAD("case %d list %d entry %u: more than x, y", c, l, i);
                if (p[0] < 0xE0000000u) { if (m) BAD("a header changed"); st = -1; continue; }
                if (m && (((const float *)p)[1] != -64 || ((const float *)p)[2] != -64)) BAD("x, y");
                if (st >= 0 && st != m) BAD("case %d list %d entry %u: part of a strip", c, l, i);
                st = m; moved |= m;
                if (m && l == TA_TR && i >= hud) BAD("case %d: the HUD changed", c);
                if (p[0] >= 0xF0000000u) st = -1;
            }
        }
        if (moved) cut++; else whole++;
        if (moved && need < TA_OPB_CAP / 2) BAD("case %d: changed at %u words", c, need);
        if (moved != (int)(dc_perf_held_why >> 5)) BAD("case %d: why", c);
    }
    printf("ta_tight: 3000 scenes, %u of them past the room, %u changed, %u not; at most %u words of %u: %s\n", over, cut, whole, most, (unsigned)TA_OPB_CAP, bad ? "FAIL" : "PASS");
    return bad != 0;
}
