/* Host test of src/pvr/title_cells.h on a captured title picture (tests/pvr/title_cells.sh):
 *   cc -DMASKS='"masks.h"' ... ; test_title_cells IN.tad OUT.tad : the first scene's lists as ta_scene sends them on the title. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum { TA_OP = 0, TA_PT = 1, TA_TR = 2, TA_NLISTS = 3 };
enum { PVR_DEPTHCMP_NEVER = 0, PVR_DEPTHCMP_GREATER = 4, PVR_DEPTHCMP_GEQUAL = 6, PVR_DEPTHCMP_ALWAYS = 7 };
enum { PVR_BLEND_ZERO = 0, PVR_BLEND_ONE = 1, PVR_BLEND_SRCALPHA = 4, PVR_BLEND_INVSRCALPHA = 5 };
typedef void *pvr_ptr_t;
#define TA_CHUNK 128u
#define ROOM 4096u                          /* the pool */
typedef struct { uint32_t s[TA_NLISTS], e[TA_NLISTS]; } ta_seg_t;
static uint32_t L[TA_NLISTS][ROOM][8], ta_cnt[TA_NLISTS], room = ROOM;
static uint32_t *ta_entry(int l, uint32_t i) { return L[l][i]; }
static int ta_avail(int l, uint32_t n) { return ta_cnt[l] + n <= room; }
static uint32_t *ta_alloc(int l) { return L[l][ta_cnt[l]++]; }
static void ta_cut(int l, uint32_t n) { ta_cnt[l] = n; }
static int ta_keepz;
#include "../../src/pvr/dc_stats.h"
#define TA_FAR_MAX 128u
static uint16_t ta_farr[TA_NLISTS][TA_FAR_MAX][2]; static uint32_t ta_farn[TA_NLISTS]; static int32_t ta_farz[TA_NLISTS];
#include "../../src/pvr/ta_pass.h"
#define TC_HOST
#include "../../src/pvr/title_cells.h"
#include MASKS
static const tc_mask_t *tc_find(uint32_t tcw) {
    for (unsigned i = 0; i < sizeof tc_masks / sizeof *tc_masks; i++) if (tc_masks[i].key == (tcw & 0x1FFFFF)) return &tc_masks[i];
    return NULL;
}
int main(int argc, char **argv) {
    if (argc < 3) return 2;
    const int two = argc > 3 && !strcmp(argv[3], "two");     /* the list's last run in a segment of its own (the perf line where the title has no copy to the display) */
    if (argc > 3 && !two) room = (uint32_t)atoi(argv[3]);
    FILE *f = fopen(argv[1], "rb"); if (!f) return 1;
    fseek(f, 0, SEEK_END); const long n = ftell(f); rewind(f); uint8_t *b = malloc((size_t)n); if (fread(b, 1, (size_t)n, f) != (size_t)n) return 1; fclose(f);
    uint32_t k; memcpy(&k, b + 4, 4); const uint32_t (*p)[8] = (const void *)(b + 8 + 0x2000);
    ta_seg_t gs[2]; memset(gs, 0, sizeof gs); ta_seg_t *const g = gs; int l = -1, ns = 1;
    for (uint32_t i = 0; i < k / 32; i++) {
        if (p[i][0] >> 29 == 0) { l = -1; continue; }
        if (l < 0) { uint32_t j = i; while (p[j][0] >> 29 != 4) j++; const int t = (int)(p[j][0] >> 24 & 7); l = t == 4 ? TA_PT : t == 2 ? TA_TR : TA_OP; }
        if (p[i][0] >> 29 == 4 && p[i + 1][0] >> 29 != 7) continue;     /* KOS's blank header, headers without strips */
        memcpy(L[l][ta_cnt[l]++], p[i], 32);
        if (l == TA_TR && p[i][0] >> 29 == 4 && p[i][1] >> 29 == 7 && p[i][1] >> 26 & 1) L[l][ta_cnt[l] - 1][1] ^= 1u << 29;   /* as the game's headers come */
    }
    for (l = 0; l < TA_NLISTS; l++) g->e[l] = ta_cnt[l];
    if (two) { uint32_t h = ta_cnt[TA_TR]; while (L[TA_TR][--h][0] >> 29 != 4) ; gs[1].s[TA_TR] = g->e[TA_TR] = h; gs[1].e[TA_TR] = ta_cnt[TA_TR]; ns = 2; }
    if (two) {     /* a later segment that writes depth: refused, nothing changed */
        uint32_t *const h = L[TA_TR][gs[1].s[TA_TR]]; const uint32_t k1 = h[1], c0 = ta_cnt[TA_TR]; h[1] &= ~(1u << 26);
        tl.n = tl.s = 0; tl.si = 0; tl.n = 1; if (title_cells(g, 2) || ta_cnt[TA_TR] != c0) { puts("second segment with a depth write: taken"); return 3; }
        h[1] = k1; tl.n = 0;
    }
    const uint32_t n0 = ta_cnt[TA_TR];
    tz_pass(TA_OP, g, ns, 0);
    const int flat = tz_max == 0, m = (int)tz_lead(g, ns, flat), c = flat && title_cells(g, ns);
    f = fopen(argv[2], "wb"); if (!f) return 1;
    static uint32_t out[3 * ROOM][8]; uint32_t o = 0;
    memcpy(out[o], L[TA_OP], 32 * g->e[TA_OP]); o += g->e[TA_OP];
    memcpy(out[o], L[TA_TR][tl.s], 32 * tl.n); o += tl.n;
    if (tl.n) tz_rest(g);
    o++;
    if (!(tz_done >> TA_PT & 1)) tz_pass(TA_PT, g, ns, 0);
    if (!(tz_done >> TA_TR & 1)) tz_pass(TA_TR, g, ns, 0);
    memcpy(out[o], L[TA_TR][g->s[TA_TR]], 32 * (g->e[TA_TR] - g->s[TA_TR])); o += g->e[TA_TR] - g->s[TA_TR]; o++;
    k = 32 * o;
    uint32_t k0; memcpy(&k0, b + 4, 4);
    fwrite("SCN1", 1, 4, f); fwrite(&k, 4, 1, f); fwrite(b + 8, 1, 0x2000, f); fwrite(out, 1, k, f); fwrite(b + 8 + 0x2000 + k0, 1, (size_t)n - 8 - 0x2000 - k0, f);
    fclose(f);
    printf("lead %d, cells %d: %u TR entries -> %u to the opaque list + %u\n", m, c, (unsigned)n0, (unsigned)(o - 2 - g->e[TA_OP] - (g->e[TA_TR] - g->s[TA_TR])), (unsigned)(g->e[TA_TR] - g->s[TA_TR]));
    return !c;
}
