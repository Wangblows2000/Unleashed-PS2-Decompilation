/* Graphics simplification policy, game side: the draw decision point for particles and decoration (dc_gfx_policy.h).
 * The counters and the GS-side decisions (shadow / postfx render targets) live in src/pvr/gs_pvr.c, so
 * every harness that links the backend alone (tests/pvr, tests/vu1, tests/stress) keeps linking; this file is in the
 * game link only (Makefile SRCS + GAME_WRAPS). */
#include <stdio.h>
#include <stdint.h>
#include <arch/timer.h>
#include "dc_gfx_policy.h"

/* ---- game draw dispatch: DisplayerBase_vfunc01 (0x000D28B0) ----
 * The displayer lists (DisplayerList_vfunc02 0x000D2EB0) call every registered displayer's v1 once per drawn frame;
 * DisplayerBase's v1 calls (owner->*pmf)(displayer) for the owner stored at displayer+0x28 by func_000D2990. The
 * owner's class is read from its vptr at +0x1C (TObject layout: NepsTask_Construct 0x00242B80, GimCommonDecoration
 * ctor 0x00461260). Skipping the call skips that owner's draw for this frame only; list membership, update tasks,
 * collision and physics are untouched. */
#define DC_GFX_VT_NEPSTASK 0x00850EF0u
static const uint32_t decor_vt[] = { 0x00859CD0u /* GimCommonDecoration */ };

static inline uint32_t rd32(uint32_t a) { return *(volatile uint32_t *)(uintptr_t)a; }
static inline int ps2_ptr(uint32_t a) { return a >= 0x00100000u && a < 0x02000000u && !(a & 3); }

/* owner-class histogram per GFX report window: vptr at owner+0x1C -> draws, and the CPU time of those draws (the
 * owner's draw call: culling, matrices, packet building) on 1 presented frame in DC_GFX_TIME_1_IN, exclusive of nested
 * displayer draws; reported as us per timed frame */
#define DC_GFX_HIST 24
#define DC_GFX_TIME_1_IN 8
static struct { uint32_t vt, n; uint64_t ns; } hist[DC_GFX_HIST];
static uint32_t hist_tframes, timing;
static int hist_add(uint32_t vt) {
    for (int i = 0; i < DC_GFX_HIST; i++) {
        if (hist[i].vt == vt) { hist[i].n++; return i; }
        if (!hist[i].vt) { hist[i].vt = vt; hist[i].n = 1; hist[i].ns = 0; return i; }
    }
    return -1;
}

/* ---- particle spawn cap + PARTICLE heap meter (main RAM) ----
 * func_002AF480 (the only spawn path; func_002AF780 calls it for 112 call sites) refuses a spawn with -1 when heap 5
 * (PARTICLE) has < 0x2800 B in its largest free block or < 0x19000 B free in total, and keeps at most D_008714B4 (200)
 * effects per manager: at the cap it kills the first effect whose node flag b2 == 1, else it returns -1. The cap word
 * is read only there (0x2AF534, 0x2AF5A0) and never written by the game; the policy sets it once per presented frame.
 * New effects allocate from heap 5 (func_002AF480 and NepsTask_vfunc03 are the only HeapStack_Push(5) sites), so the
 * cap bounds the PARTICLE pages the game touches; with demand-backed PS2 memory (docs/MEMORY_FIT.md 15) untouched pages
 * cost no RAM. The meter repeats func_000D6420 (total free) / func_000D63F0 (largest free) of heap 5, read-only. */
#define D_PART_CAP    0x008714B4u
#define HEAP_DESC     0x00877280u   /* 12 x 0x30: +4 size, +8 free blocks, +0x14 free list (node +0xC next,
                                     * +0x10 size << 1), +0x24 / +0x28 small-block pool slots / used (52 B each) */
#define HEAP_PARTICLE 5
static uint32_t cap_game, last_frame = ~0u;
static struct { uint32_t size, used, peak, minbig, samples; } ph;

static void part_heap_sample(void) {
    uint32_t d = HEAP_DESC + HEAP_PARTICLE * 0x30, size = rd32(d + 4), tot = 0, big = 0;
    if ((int32_t)size <= 0) return;
    if ((int32_t)rd32(d + 8) > 0) {
        uint32_t n = rd32(d + 0x14);
        for (int k = 0; ps2_ptr(n) && k < 4096; k++, n = rd32(n + 0xC)) {
            uint32_t sz = rd32(n + 0x10) >> 1;
            tot += sz; if (sz > big) big = sz;
        }
        uint32_t slots = rd32(d + 0x24), used = rd32(d + 0x28);
        if (slots > used) tot += (slots - used) * 52;
    }
    if (size != ph.size) { ph.size = size; ph.peak = 0; ph.minbig = ~0u; }   /* heap config switch: new layout */
    ph.used = tot < size ? size - tot : 0;
    if (ph.used > ph.peak) ph.peak = ph.used;
    if (big < ph.minbig) ph.minbig = big;
    ph.samples++;
}

static uint32_t sweep_on, sweep_frames;
#define DC_GFX_SWEEP_1_IN 16     /* stage-chip far sweep (below): 1 presented frame in N, the first DC_GFX_SWEEP_MAX */
#define DC_GFX_SWEEP_MAX 96
static void frame_tick(void) {   /* first displayer dispatch of each presented frame */
    timing = dc_gfx_stats.frames % DC_GFX_TIME_1_IN == 0;
    hist_tframes += timing;
    sweep_on = dc_gfx_stats.frames % DC_GFX_SWEEP_1_IN == 0 && sweep_frames < DC_GFX_SWEEP_MAX;
    if (!cap_game) { uint32_t v = rd32(D_PART_CAP); cap_game = v && v <= 1024 ? v : 200; }
    if (rd32(D_PART_CAP) != DC_GFX_PART_CAP) *(volatile uint32_t *)(uintptr_t)D_PART_CAP = DC_GFX_PART_CAP;
    part_heap_sample();
}

static int skip_owner(uint32_t disp, int *hi) {
    dc_gfx_stats.disp++;
    *hi = -1;
    if (dc_gfx_stats.frames != last_frame) { last_frame = dc_gfx_stats.frames; frame_tick(); }
    if (!ps2_ptr(disp)) return 0;
    uint32_t own = rd32(disp + 0x28);
    if (!ps2_ptr(own)) return 0;
    uint32_t vt = rd32(own + 0x1C);
    *hi = hist_add(vt);
    if (vt == DC_GFX_VT_NEPSTASK) {
        int keep;
        if (dc_gfx_stats.part_prev <= DC_GFX_PART_KEEP_BELOW) keep = 1;   /* few effects: lone gameplay cues */
        else {
            uint32_t h = (own >> 4) * 2654435761u;                       /* stable per effect instance */
            keep = (h >> 16) % DC_GFX_PART_KEEP_1_IN == 0;
        }
        dc_gfx_stats.part_frame++;
        if (keep) dc_gfx_stats.part_drawn++; else dc_gfx_stats.part_skip++;
        return !keep;
    }
    for (unsigned i = 0; i < sizeof decor_vt / sizeof decor_vt[0]; i++)
        if (vt == decor_vt[i]) { dc_gfx_stats.decor_skip++; return 1; }
    return 0;
}

/* universal translated-call ABI: 8 int + 8 float arguments */
#define DC_GFX_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define DC_GFX_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
/* func_000D28B0 is an alias of DisplayerBase_vfunc01 in build/game/syms.ld: wrapping the name covers both */
extern uint32_t __real_DisplayerBase_vfunc01(DC_GFX_ARGS);
static uint32_t tdep; static uint64_t tsub[8];   /* nested draws: elapsed time of the children per open level */
uint32_t __wrap_DisplayerBase_vfunc01(DC_GFX_ARGS) {
    int hi;
    if (skip_owner(a0, &hi)) return 0;
    if (!timing || hi < 0 || tdep >= 8) return __real_DisplayerBase_vfunc01(DC_GFX_PASS);
    const uint64_t ts = timer_ns_gettime64();
    tsub[tdep++] = 0;
    const uint32_t r = __real_DisplayerBase_vfunc01(DC_GFX_PASS);
    const uint64_t el = timer_ns_gettime64() - ts;
    hist[hi].ns += el - tsub[--tdep];
    if (tdep) tsub[tdep - 1] += el;
    return r;
}

/* ---- stage geometry draw distance: CStageChip cull (func_001139B0) ----
 * CStageChip's draw (func_00113570, displayer owner class 0x0084B070, ~130 per DR frame) returns early and clears its
 * draw flag b28 for this frame when func_001139B0 says the chip is outside the view: func_005160C0 (bounding sphere
 * centre chip+0x160, radius chip->+0x68->+4->+0xC, the camera's view matrix) == 0x10, i.e. beyond the far plane
 * D_0089C790 (z < -far - r) or outside a side plane. Chip kind 8 (+0x4C) is never culled. func_005290F0 (near, far)
 * sets D_0089C794 / D_0089C790 from the camera; the same words are read by the NN model culls (func_005160C0 callers
 * 0x5165D0, 0x516560, 0x5169E0, 0x516B50, 0x4E3EE0; func_005157C0): those keep the game's far plane. Here, for the
 * stage-chip test only, the far word holds far * DC_GFX_STAGE_FAR and gets the game's value back right after (unless
 * the call itself changed it). Update (func_00112D70 recomputes b28 every frame), collision and the projection are
 * untouched. On a few frames a sweep counts the chips each far factor would draw (attribution, factor choice). */
#define D_STAGE_FAR 0x0089C790u
#define DC_GFX_STAGE_FAR 0.5f
static const float sweep_f[] = { 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.85f, 1.0f };
#define NSWEEP (sizeof sweep_f / sizeof sweep_f[0])
static struct { uint32_t tests, culled, sw_tests, sw_drawn[NSWEEP], rn; float far, rmax, rsum; } sc;
extern int32_t __real_func_001139B0(uint32_t chip);
static inline float rdf(uint32_t a) { return *(volatile float *)(uintptr_t)a; }
int32_t __wrap_func_001139B0(uint32_t chip) {
    volatile float *fp = (volatile float *)(uintptr_t)D_STAGE_FAR;
    const float far = *fp, cf = far * DC_GFX_STAGE_FAR;
    if (!(far > 0.0f)) return __real_func_001139B0(chip);
    sc.far = far;
    if (sweep_on && ps2_ptr(chip) && rd32(chip + 0x4C) != 8) {
        static uint32_t swf = ~0u;
        if (swf != dc_gfx_stats.frames) { swf = dc_gfx_stats.frames; sweep_frames++; }
        sc.sw_tests++;
        for (unsigned i = 0; i < NSWEEP; i++) {
            const float f = far * sweep_f[i];
            *fp = f;
            sc.sw_drawn[i] += __real_func_001139B0(chip) == 0;
            if (*fp != f) break;   /* the call moved the far plane: stop */
        }
        *fp = far;
        const uint32_t p = rd32(chip + 0x68), m = ps2_ptr(p) ? rd32(p + 4) : 0;
        if (ps2_ptr(m)) { const float rr = rdf(m + 0xC); if (rr > 0.0f) { sc.rsum += rr; sc.rn++; if (rr > sc.rmax) sc.rmax = rr; } }
    }
    *fp = cf;
    const int32_t r = __real_func_001139B0(chip);
    if (*fp == cf) *fp = far;
    sc.tests++; sc.culled += r != 0;
    return r;
}

void dc_gfx_owner_report(void) {   /* called by dc_gfx_report (gs_pvr.c) when this file is linked */
    char b[DC_GFX_HIST * 32 + 8]; int n = 0;
    const uint32_t tf = hist_tframes ? hist_tframes : 1;
    for (int i = 0; i < DC_GFX_HIST && hist[i].vt; i++)
        n += snprintf(b + n, sizeof b - n, " %08x:%u/%u", (unsigned)hist[i].vt, (unsigned)hist[i].n, (unsigned)(hist[i].ns / 1000u / tf));
    if (n) printf("GFX: draw owners since the last report (vptr:draws/us per timed frame, %u timed)%s\n", (unsigned)hist_tframes, b);
    for (int i = 0; i < DC_GFX_HIST; i++) { hist[i].vt = hist[i].n = 0; hist[i].ns = 0; }
    hist_tframes = 0;
    if (sc.tests) {
        n = 0;
        for (unsigned i = 0; i < NSWEEP; i++) n += snprintf(b + n, sizeof b - n, " x%.2f:%u", (double)sweep_f[i], (unsigned)sc.sw_drawn[i]);
        printf("GFX: stage chips: far %.0f, cull far x%.2f: tested %u culled %u | sweep (%u frames so far) of %u chips, drawn at%s"
               " | radius mean %.0f max %.0f | game fog: %u of %u depth-tested states FGE, FOGCOL %06x (%u writes)\n",
               (double)sc.far, (double)DC_GFX_STAGE_FAR, (unsigned)sc.tests, (unsigned)sc.culled, (unsigned)sweep_frames,
               (unsigned)sc.sw_tests, b, sc.rn ? (double)(sc.rsum / sc.rn) : 0.0, (double)sc.rmax,
               (unsigned)dc_gfx_stats.zstates_fge, (unsigned)dc_gfx_stats.zstates, (unsigned)dc_gfx_stats.fogcol,
               (unsigned)dc_gfx_stats.fogcol_w);
        sc.tests = sc.culled = sc.sw_tests = sc.rn = 0; sc.rsum = sc.rmax = 0.0f;
        for (unsigned i = 0; i < NSWEEP; i++) sc.sw_drawn[i] = 0;
    }
    if (cap_game)
        printf("GFX: particles cap %u (game %u), most effects drawn in a frame %u | PARTICLE heap %u B: used %u, peak %u "
               "since the layout switch, smallest largest-free %u (%u samples)\n",
               (unsigned)rd32(D_PART_CAP), (unsigned)cap_game, (unsigned)dc_gfx_stats.part_hw, (unsigned)ph.size,
               (unsigned)ph.used, (unsigned)ph.peak, ph.minbig == ~0u ? 0u : (unsigned)ph.minbig, (unsigned)ph.samples);
}
