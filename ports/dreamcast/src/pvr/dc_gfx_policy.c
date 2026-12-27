/* Graphics simplification policy, game side: the draw decision point for particles and decoration (dc_gfx_policy.h).
 * The counters and the GS-side decisions (shadow / postfx render targets) live in src/pvr/gs_pvr.c, so
 * every harness that links the backend alone (tests/pvr, tests/vu1, tests/stress) keeps linking; this file is in the
 * game link only (Makefile SRCS + GAME_WRAPS). */
#include <stdio.h>
#include <stdint.h>
#include <arch/timer.h>
#include "dc_stats.h"
#include "dc_gfx_policy.h"
#include "../platform/dc_hwwatch.h"
#include "../platform/dc_resolve_memo.h"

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
static uint32_t timing;
#ifndef DC_NOSTATS
static uint32_t hist_tframes;
#endif
static int hist_add(uint32_t vt) {
#ifdef DC_NOSTATS
    (void)vt; return -1;
#endif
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
#ifdef DC_NOSTATS
    return;   /* report-only meter (dc_gfx_owner_report) */
#endif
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

extern uint32_t dc_nncull_own, dc_nncull_pic;   /* dc_nncull.c: small objects, by the class of the owner; a picture count */
static void frame_tick(void) {   /* first displayer dispatch of each presented frame */
#ifndef DC_NOSTATS
    timing = dc_gfx_stats.frames % DC_GFX_TIME_1_IN == 0;
    hist_tframes += timing;
#endif
    if (!cap_game) { uint32_t v = rd32(D_PART_CAP); cap_game = v && v <= 1024 ? v : 200; }
    if (rd32(D_PART_CAP) != DC_GFX_PART_CAP) *(volatile uint32_t *)(uintptr_t)D_PART_CAP = DC_GFX_PART_CAP;
    part_heap_sample();
    dc_nncull_pic++;
}

extern uint32_t dc_nncull_chip;   /* dc_nncull.c: the draw distance is for the models of a CStageChip */
#define VT_CSTAGECHIP 0x0084B070u
static int skip_owner(uint32_t disp, int *hi) {
    DC_STAT(dc_gfx_stats.disp++);
    *hi = -1;
    if (dc_gfx_stats.frames != last_frame) { last_frame = dc_gfx_stats.frames; frame_tick(); }
    if (!ps2_ptr(disp)) return 0;
    uint32_t own = rd32(disp + 0x28);
    if (!ps2_ptr(own)) return 0;
    uint32_t vt = rd32(own + 0x1C);
    dc_nncull_own = own;
    dc_nncull_chip = vt == VT_CSTAGECHIP ? own : 0;
    *hi = hist_add(vt);
    if (vt == DC_GFX_VT_NEPSTASK) {
        int keep;
        if (dc_gfx_stats.part_prev <= DC_GFX_PART_KEEP_BELOW) keep = 1;   /* few effects: lone gameplay cues */
        else {
            uint32_t h = (own >> 4) * 2654435761u;                       /* stable per effect instance */
            keep = (h >> 16) % DC_GFX_PART_KEEP_1_IN == 0;
        }
        dc_gfx_stats.part_frame++;
        DC_STAT(if (keep) dc_gfx_stats.part_drawn++; else dc_gfx_stats.part_skip++);
        return !keep;
    }
    for (unsigned i = 0; i < sizeof decor_vt / sizeof decor_vt[0]; i++)
        if (vt == decor_vt[i]) { DC_STAT(dc_gfx_stats.decor_skip++); return 1; }
    return 0;
}

/* universal translated-call ABI: 8 int + 8 float arguments */
#define DC_GFX_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define DC_GFX_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
/* DisplayerBase's v1 itself (func_000D28B0, an alias of the name in build/game/syms.ld: wrapping the name covers both;
 * decomp src/families/w15_pmf_call_target_unless_flags.cpp): the owner at +0x28, unless it is 0 or its u16 flags at +4 have 1 or
 * 0x10, gets the MW member pointer at +0x1C {this delta, vtable offset (< 0: plain function), function or vptr offset}
 * called with the displayer. */
extern void *mips_resolve(uint32_t);
typedef uint32_t (*disp_fn)(DC_GFX_ARGS);
#define DISP_CALL(fn, x, y) (fn)(x, y, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f)
static inline disp_fn disp_resolve(uint32_t a) { return (disp_fn)((int32_t)(a << 1 | a) < 0 ? (void *)(uintptr_t)a : mips_resolve(a)); }
static inline uint32_t disp_base(uint32_t d) {
    const uint32_t own = rd32(d + 0x28);
    if (!own || (*(volatile uint16_t *)(uintptr_t)(own + 4) & 0x11)) return 0;
    const uint32_t self = own + rd32(d + 0x1C), vo = rd32(d + 0x20);
    uint32_t f = rd32(d + 0x24);
    if ((int32_t)vo >= 0) f = rd32(rd32(self + f) + vo);
    return DISP_CALL(disp_resolve(f), self, d);
}
static uint32_t tdep; static uint64_t tsub[8];   /* nested draws: elapsed time of the children per open level */

/* ---- frame skip (options menu "Frame Skip") ----
 * dc_fskip_mode: -1 Auto (default), 0 Off, N (2..16) = draw one game frame of every N. A skipped frame runs the whole
 * game update but no displayer draw (no draw packets, VU1 or TA work) and presents nothing: the PVR keeps showing the
 * last drawn picture; the backend treats the frame as never drawn (gs_pvr.c skip_flip: target content state back to the
 * last rendered flip, no presentation, no per-presented-frame ageing or VRAM tenant growth). Frames without displayer
 * draws (boot, movies, plain loading screens) are never skipped.
 * Game frame end = the first flip (DISPFB change, gs_pvr.c dc_gs_pvr_flip) after displayer calls; the second DISPFB
 * write of the same frame finds no calls and is ignored.
 * Packet latency: the displayer calls of game frame k only build DMA packets; the game kicks them in frame k+1, so the
 * VU1 / GS / TA work of frame k (its picture) arrives in the flip window that ENDS frame k+1 (measured 2026-12-21 on the
 * release build, DR memtrace: the drawn frame's displayer calls in fields 6561..6563, its ~16000 primitives in
 * 6563..6573). So the window that ends frame k+1 is dropped iff frame k was skipped (fs_pend), not iff frame k+1 is:
 * dropping by the frame's own flag (b151..b57) dropped every drawn picture and presented the skipped frames' clears (a
 * flat clear colour, frozen). A window without displayer calls that has GS work carries the pending frame's packets
 * once (fs_pend cleared); an empty one (the second DISPFB write) changes nothing.
 * Auto: the smallest N (1..FS_AUTO_MAX) whose predicted mean update time (drawn + (N-1) skipped) / N is <=
 * FS_AUTO_TARGET_US, from running means of the window times by the content they carry (one window per cycle runs the
 * drawn frame's GS work: fs_td; the others fs_ts), less the time in the game's vblank wait. */
#define FS_AUTO_MAX 8               /* b189: 6 -> 8 */
#define FS_AUTO_TARGET_US 33000u    /* b189: aim the game update rate at 30 Hz (was 70 ms): skip rendering more often */
int dc_fskip_mode = -1;
/* Every build runs the release default (Auto). The perf metric (ms per game update with frame skip off: tools/prof,
 * tests/stage/bench.py) is an explicit setting of the run, not of the build: the bench pad pokes dc_fskip_mode = 0
 * (tests/stage/dragon_road_a1.pad, `poke &dc_fskip_mode 0`). PROF builds (src/prof/dc_prof.c linked: the link-time
 * presence of its export is the test) print the BENCH update counter. */
extern void dc_prof_stk_report(const char *) __attribute__((weak));
static int fs_now;                       /* the frame being built is skipped */
static int fs_pend;                      /* the last counted frame was skipped: its packets run in the next window */
static uint32_t fs_calls, fs_phase, fs_n = 1, fs_td, fs_ts;   /* fs_td/fs_ts: mean drawn / skipped frame time, us */
static uint64_t fs_t0;
static uint32_t fs_held;                 /* us of this window spent in the game's vblank wait */
/* A drawn / skipped update's time -> its running mean, by the median of the last five of its kind: a single stall (a disc read, page-ins)
 * is not what an update costs. In the mean itself one of 1 s held N at up to 8 for 3.4 s after it, one of 300 ms every seventh update
 * for good (tests/pvr/test_fskip_auto.sh): one picture in 8 where the scene had time for every second one. */
static uint32_t fs_last[2][5], fs_ln[2];
static uint32_t fs_mean(uint32_t mean, int k, uint32_t w) {
    uint32_t v[5], c = fs_ln[k]++, n = c < 4 ? c + 1 : 5;
    fs_last[k][c % 5] = w;
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t x = fs_last[k][i]; uint32_t j = i;
        for (; j && v[j - 1] > x; j--) v[j] = v[j - 1];
        v[j] = x;
    }
    w = v[(n - 1) / 2];
    return n < 5 ? w : (mean * 7 + w) / 8;
}
static uint32_t fs_auto_n(void) {
    uint32_t td = fs_td, ts = fs_ts ? fs_ts : fs_td / 3;
    for (uint32_t n = 1; n < FS_AUTO_MAX; n++) if (td + (n - 1) * ts <= n * FS_AUTO_TARGET_US) return n;
    return FS_AUTO_MAX;
}
/* The game's own vblank wait (once an update, before the flip): until 60 / hz fields have passed since the last update, two in play
 * (hz 30), one on the title and in menus. Not work: with it in the means an update held to two fields (33.4 ms) missed the 33.0 ms
 * target however short it was, and so did every skipped one: Auto drew one picture in FS_AUTO_MAX where all of them fit. */
extern void __real_func_00500E10(uint32_t self);
void __wrap_func_00500E10(uint32_t self) {
    const uint64_t t = dc_perf_clock();
    __real_func_00500E10(self);
    fs_held += (uint32_t)(dc_perf_clock() - t);
}
extern void dc_perf_slow(uint64_t t) __attribute__((weak));   /* src/prof/dc_hud.c: what a slow update waited for (dev builds) */
extern void dc_fskip_sync(void) __attribute__((weak));   /* the game's setting -> dc_fskip_mode (src/platform/dc_fskip_menu.c) */
int dc_fskip_flip(int busy) {            /* busy: the window has GS work. 1: its GS work is a skipped frame's (dropped) */
    if (!fs_calls) {                     /* no displayer calls: the pending frame's packets, if this window ran any */
        if (!busy) return 0;
        const int r = fs_pend; fs_pend = 0;
        return r;
    }
    fs_calls = 0;
    const int was = fs_now, r = fs_pend;
    fs_pend = was;
    const uint64_t t = dc_perf_clock();
    if (fs_t0) {
        uint32_t dt = (uint32_t)(t - fs_t0); if (dt > 1000000u) dt = 1000000u;
        const uint32_t w = dt > fs_held ? dt - fs_held : 1;   /* its work */
        if (r) fs_ts = fs_mean(fs_ts, 1, w); else fs_td = fs_mean(fs_td, 0, w);
        dc_perf_update(dt);                  /* perf line: ms per game update (src/prof/dc_hud.c) */
    }
    fs_t0 = t; fs_held = 0;
    if (dc_perf_slow) dc_perf_slow(t);
    if (dc_prof_stk_report) {            /* PROF builds: update counter for tools/prof/bench.py (u = game updates since boot; the tool rebases to the countdown end) */
        static uint32_t bu;
        if (++bu % 60 == 0) printf("BENCH u=%u t=%u fs=%u\n", (unsigned)bu, (unsigned)(t / 1000), (unsigned)fs_n);
    }
    if (dc_fskip_sync) dc_fskip_sync();
    const int m = dc_fskip_mode;
    if (!m || ++fs_phase >= fs_n) {      /* new cycle: draw this frame, pick N for the cycle; Off: every frame, at once */
        fs_phase = 0;
        fs_n = m < 0 ? fs_auto_n() : m >= 2 && m <= 16 ? (uint32_t)m : 1u;
        dc_perf_skip = fs_n;
    }
    fs_now = fs_phase != 0;
    return r;
}

static inline __attribute__((always_inline)) uint32_t disp_draw(uint32_t a0) {
    int hi;
    fs_calls++;
    if (fs_now) return 0;
    const uint32_t outer = dc_nncull_chip, oown = dc_nncull_own;
    dc_nncull_own = 0;
    if (skip_owner(a0, &hi)) { dc_nncull_chip = outer; dc_nncull_own = oown; return 0; }
    if (!timing || hi < 0 || tdep >= 8) {
        const uint32_t v = disp_base(a0);
        dc_nncull_chip = outer; dc_nncull_own = oown;
        return v;
    }
    const uint64_t ts = timer_ns_gettime64();
    tsub[tdep++] = 0;
    const uint32_t r = disp_base(a0);
    dc_nncull_chip = outer; dc_nncull_own = oown;
    const uint64_t el = timer_ns_gettime64() - ts;
    hist[hi].ns += el - tsub[--tdep];
    if (tdep) tsub[tdep - 1] += el;
    return r;
}
uint32_t __wrap_DisplayerBase_vfunc01(uint32_t a0) { return disp_draw(a0); }
/* func_000D2E10 (list): the walk that calls them (11 lists, 124-140 displayers an update; decomp
 * src/gameplay/DisplayerList_vfunc01_000D2E10.cpp): unless the list's flag bit 0 (+4) is set, for every node from
 * +0x1C on (next +0x10) without flag bit 0 (+4): D_00872C68 = how many nodes with the same key (+8) came just before,
 * then its v1 (vptr +0x18, slot +0xC); a DisplayerBase one is run in place instead of through two resolved calls. v0: the last call's. */
#define D_LIST_RUN 0x00872C68u
/* the slot word is the linked address (tools/make_psdata.py --fnptr; --wrap resolves this reference and that one alike);
 * the PS2 address stays only in words outside the link's list */
#define DISP_BASE_V1 0x000D28B0u
extern uint32_t DisplayerBase_vfunc01(uint32_t);
/* The draws of a stage chip (three displayers each: solid, blended, near pass; dc_chipdraw.c and func_00113900): most do nothing, and the
 * chip's own bytes say so at once: +0x28 = 0 is hidden, +0x2E = 1 with +0x40 >= 0 belongs to the near pass, all others to the first two. */
extern uint32_t func_00113570(uint32_t) __attribute__((weak)), func_00113790(uint32_t) __attribute__((weak)), func_00113900(uint32_t) __attribute__((weak));
#define IS_FN(f, name, ps2) ((f) == (ps2) || (f) == (uint32_t)(uintptr_t)name)
static inline int chip_idle(uint32_t own, uint32_t f) {
    int near;
    if (IS_FN(f, func_00113900, 0x00113900u)) near = 1;
    else if (IS_FN(f, func_00113570, 0x00113570u) || IS_FN(f, func_00113790, 0x00113790u)) near = 0;
    else return 0;
    const volatile uint8_t *c = (const volatile uint8_t *)(uintptr_t)own;
    return !c[0x28] || (c[0x2E] == 1 && (int32_t)rd32(own + 0x40) >= 0) != near;
}
/* which of the n chips own[] the running list draws in the solid pass, if nothing changes before their turn (dc_occl.c: a face covers only when it is drawn): bits */
static uint32_t list_run;
uint32_t dc_disp_coming(const uint32_t *own, uint32_t n) {
    uint32_t r = 0, set = 0;
    for (uint32_t i = 0; i < n; i++) set |= 1u << (own[i] >> 5 & 31);
    for (uint32_t d = list_run ? rd32(list_run + 0x1C) : 0; d; d = rd32(d + 0x10)) {
        __builtin_prefetch((const void *)(uintptr_t)rd32(d + 0x10));
        const uint32_t o = rd32(d + 0x28);
        if (!(set >> (o >> 5 & 31) & 1)) continue;
        uint32_t i = 0;
        while (i < n && own[i] != o) i++;
        if (i == n || (rd32(d + 4) & 1) || rd32(o + 0x1C) != VT_CSTAGECHIP || (*(volatile uint16_t *)(uintptr_t)(o + 4) & 0x11)) continue;
        const uint32_t f = rd32(rd32(d + 0x18) + 0xC);
        if ((f != (uint32_t)(uintptr_t)DisplayerBase_vfunc01 && f != DISP_BASE_V1) || rd32(d + 0x1C) || (int32_t)rd32(d + 0x20) >= 0) continue;
        const uint32_t g = rd32(d + 0x24);
        if (!IS_FN(g, func_00113570, 0x00113570u) || chip_idle(o, g)) continue;
        for (; i < n; i++) if (own[i] == o) r |= 1u << i;
    }
    return r;
}
uint32_t __wrap_func_000D2E10(uint32_t a0) {
    const uint32_t lrun = list_run;
    uint32_t n = rd32(a0 + 0x1C), last = ~0u, v0 = 0;
    *(volatile uint32_t *)(uintptr_t)D_LIST_RUN = 0;
    if (rd32(a0 + 4) & 1) return 0;
    list_run = a0;
    const uint32_t outer = dc_nncull_chip, oown = dc_nncull_own;   /* each draw puts them back */
    for (; n; n = rd32(n + 0x10)) {
        const uint32_t nx = rd32(n + 0x10);
        __builtin_prefetch((const void *)(uintptr_t)nx); __builtin_prefetch((const void *)(uintptr_t)(nx + 0x20));
        if (rd32(n + 4) & 1) continue;
        const uint32_t k = rd32(n + 8);
        *(volatile uint32_t *)(uintptr_t)D_LIST_RUN = k != last ? 0 : rd32(D_LIST_RUN) + 1;
        last = k;
        const uint32_t f = rd32(rd32(n + 0x18) + 0xC);
        if (f != (uint32_t)(uintptr_t)DisplayerBase_vfunc01 && f != DISP_BASE_V1) { v0 = DISP_CALL(disp_resolve(f), n, 0); continue; }
        /* disp_draw for the usual owner: no effect, no decoration, nothing timed; one that draws nothing costs its owner's first two lines */
        const uint32_t own = rd32(n + 0x28);
        if (fs_now || timing || dc_gfx_stats.frames != last_frame || !ps2_ptr(own)) { v0 = disp_draw(n); continue; }
        const uint32_t vt = rd32(own + 0x1C);
        if (vt == DC_GFX_VT_NEPSTASK || vt == decor_vt[0]) { v0 = disp_draw(n); continue; }
        fs_calls++;
        DC_STAT(dc_gfx_stats.disp++; hist_add(vt));
        v0 = 0;
        if (*(volatile uint16_t *)(uintptr_t)(own + 4) & 0x11) continue;
        const uint32_t self = own + rd32(n + 0x1C), vo = rd32(n + 0x20);
        uint32_t g = rd32(n + 0x24);
        if ((int32_t)vo >= 0) g = rd32(rd32(self + g) + vo);
        const int chip = vt == VT_CSTAGECHIP;
        if (chip && self == own && chip_idle(own, g)) continue;
        dc_nncull_own = own; dc_nncull_chip = chip ? own : 0;
        v0 = DISP_CALL(disp_resolve(g), self, n);
        dc_nncull_chip = outer; dc_nncull_own = oown;
    }
    list_run = lrun;
    return v0;
}
_Static_assert(sizeof decor_vt == sizeof decor_vt[0], "the list walk above asks for one class of decoration");

/* ---- character shadow pass: func_00508660 (the shadow manager's draw, GameDisplay +0x60; its one caller 0x111F30 does nothing else) ----
 * A stencil shadow: clear of a counter in destination alpha, per caster (list at +0x210, func_00508CC0 adds up to 32 an update) a ray to the
 * ground (func_00201EA0: how far the volume reaches) and the model drawn twice as its extruded volume (func_0052CA90, flags 0x40 / 0x60), then
 * two copies through CT16 and the resolve. All of it but the last is alpha test NEVER with AFAIL FB_ONLY, which the backend does not draw
 * (gs_pvr.c build_full), nor the resolve on destination alpha: the pass has never shown anything here.
 * An empty list is the game's own case (it returns at once, no stage or menu needs the pass), so the list is emptied as the pass does at its
 * end and nothing is built: no rays, matrices, packets, DMA tags or VU1 runs. What it writes else is its own (light direction D_0089C050, reach
 * gp-0x5704: read by its material callback 0x508DC0 only) or put back at its end (callback, backface switch). */
extern uint32_t func_00508C60(uint32_t);
uint32_t __wrap_func_00508660(uint32_t mgr) {
    if ((int32_t)rd32(mgr + 0x210) > 0) { DC_STAT(dc_gfx_stats.shadow_cut++); func_00508C60(mgr); }
    return 0;
}

/* ---- draw distance: far x DC_GFX_FAR_SCALE at the NN view setters ----
 * Every view setter (camera viewports 0x29D540 / 0x29D710 / 0x29D780 / 0x29D950 / 0x29DF20, the projection message
 * 0x521DD0, the restore in 0x5053B0, NN init 0x5214A0) passes the camera's near / far (cam+0xA4 / +0xA8) to
 * func_00521160 (perspective matrix: a0 out, a1 fovy, f12 aspect, f13 near, f14 far) and to func_005290F0 (stores
 * near -> D_0089C794, far -> D_0089C790; its only writer). The NN cull func_005157C0 / func_005160C0 tests each
 * object's bounds against D_0089C790 before its draw packet is built. Scaling the argument (never cam+0xA8 itself)
 * keeps the camera state original and cannot compound. Not 0x29DF20: the fixed view of 2D code (near 1, far 100), in which func_000FCCB0
 * clears the depth with a full-screen quad at z -100. With far 60 that quad was beyond the far plane, its Z negative, and the low 24 bits
 * of it the nearest depth there is: everything depth-tested after it was hidden (Werehog radar outside battles, clConsoleModel). Fog func_000F62A0 (a0 cam, a1 colour, a2 n, f12 start: < 0 =
 * camera near; f13 end: < 0 = no fog) is scaled by the same factor so the cut sits in the fog; signs are kept. */
static uint8_t view_2d;                 /* inside func_0029DF20 */
extern uint32_t __real_func_0029DF20(uint32_t view);
uint32_t __wrap_func_0029DF20(uint32_t view) {
    view_2d = 1;
    const uint32_t r = __real_func_0029DF20(view);
    view_2d = 0;
    return r;
}
static inline float far_cut(float f) { return view_2d ? f : f * DC_GFX_FAR_SCALE; }
extern uint32_t __real_func_00521160(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1,
    uint32_t t2, uint32_t t3, float f12, float f13, float f14);
uint32_t __wrap_func_00521160(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1,
    uint32_t t2, uint32_t t3, float f12, float f13, float f14) {
    /* Pure: 16 words from (fovy, aspect, near, far), by a tangent and 13 calls of the software double library. About 11 calls an
     * update with a handful of different views. The leftover v0 is not a result (every caller ignores it). */
    static struct { uint32_t k[4], m[16]; } pj[8]; static unsigned pj_at;
    union { float f[4]; uint32_t u[4]; } k; k.f[0] = f12; k.f[1] = f13; k.f[2] = far_cut(f14); k.u[3] = a1 | 1u;   /* the original halves the angle first: bit 0 has no effect; 0: an empty slot */
    uint32_t *const o = (uint32_t *)(uintptr_t)a0;
    int i = 0;
    while (i < 8 && ((pj[i].k[0] ^ k.u[0]) | (pj[i].k[1] ^ k.u[1]) | (pj[i].k[2] ^ k.u[2]) | (pj[i].k[3] ^ k.u[3]))) i++;
    if (i == 8) {
        const uint32_t r = __real_func_00521160(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, k.f[2]);
        i = (int)(pj_at++ & 7);
        for (int j = 0; j < 4; j++) pj[i].k[j] = k.u[j];
        for (int j = 0; j < 16; j++) pj[i].m[j] = o[j];
        return r;
    }
    for (int j = 0; j < 16; j++) o[j] = pj[i].m[j];
    return 0;
}
/* func_00521B10 (projection matrix, mode): sets D_0089C6E0, the clip planes (0x528C40) and the depth constants of the packets. The same few
 * views come round about 11 times an update, and all that is computed depends on a few words: both results are kept for 8 views.
 * 0x528C40: from the mode, m[0], m[5], m[12], m[13] and the clip rectangle D_0089C748 / 74C, 798..7A4 the 16 plane words D_0089C0A0..DC.
 * 0x521B10 in perspective (mode 0): from m[10] = a, m[14] = b and the double k D_00873CD8, through the software double library:
 * k * -b, k * a, b / (a - 1). The parallel mode stays the original. */
#define PW(a) (*(volatile uint32_t *)(uintptr_t)(a))
extern uint32_t __real_func_00528C40(void);
uint32_t __wrap_func_00528C40(void) {
    static const uint32_t in[11] = { 0x00873CD0u, 0x0089C6E0u, 0x0089C6F4u, 0x0089C710u, 0x0089C714u, 0x0089C748u, 0x0089C74Cu, 0x0089C798u, 0x0089C79Cu, 0x0089C7A0u, 0x0089C7A4u };
    static struct { uint32_t set, k[11], p[16]; } cp[8]; static unsigned at;
    uint32_t k[11]; int i, j;
    for (j = 0; j < 11; j++) k[j] = PW(in[j]);
    for (i = 0; i < 8; i++) {
        if (!cp[i].set) continue;
        for (j = 0; j < 11 && cp[i].k[j] == k[j]; j++) ;
        if (j == 11) { for (j = 0; j < 16; j++) PW(0x0089C0A0u + 4u * j) = cp[i].p[j]; return 0; }
    }
    const uint32_t r = __real_func_00528C40();
    i = (int)(at++ & 7); cp[i].set = 1;
    for (j = 0; j < 11; j++) cp[i].k[j] = k[j];
    for (j = 0; j < 16; j++) cp[i].p[j] = PW(0x0089C0A0u + 4u * j);
    return r;
}
#define PD2 uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t
extern uint64_t func_00688688(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float);   /* float -> double */
extern uint64_t func_00688AB0(PD2), func_00688D68(PD2), func_00688B18(PD2);   /* a - b, a / b, a * b */
extern float func_00689188(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);             /* double -> float */
#define P2(x, y) (uint32_t)(x), (uint32_t)((x) >> 32), (uint32_t)(y), (uint32_t)((y) >> 32), 0, 0, 0, 0, 0, 0
#define P1(x) (uint32_t)(x), (uint32_t)((x) >> 32), 0, 0, 0, 0, 0, 0
extern uint32_t __real_func_00521B10(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t func_005182E0(uint32_t d, uint32_t s), func_00528C40(void), func_00536A40(uint32_t d), func_00536A10(uint32_t s), func_00536460(float f);
uint32_t __wrap_func_00521B10(uint32_t m, uint32_t mode, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3) {
    static struct { uint32_t set, k[4]; float f[3]; } dk[8]; static unsigned at;
    if (mode) return __real_func_00521B10(m, mode, a2, a3, t0, t1, t2, t3);
    func_005182E0(0x0089C6E0u, m);
    PW(0x00873CD0u) = mode;
    func_00528C40();
    const uint32_t k[4] = { PW(0x0089C708u), PW(0x0089C718u), PW(0x00873CD8u), PW(0x00873CDCu) };
    int i = 0;
    while (i < 8 && !(dk[i].set && dk[i].k[0] == k[0] && dk[i].k[1] == k[1] && dk[i].k[2] == k[2] && dk[i].k[3] == k[3])) i++;
    if (i == 8) {
        const union { uint32_t u; float f; } a = { k[0] }, b = { k[1] };
        const uint64_t da = func_00688688(0, 0, 0, 0, 0, 0, 0, 0, a.f), db = func_00688688(0, 0, 0, 0, 0, 0, 0, 0, b.f), one = 0x3FF0000000000000ull;
        const uint64_t s = (uint64_t)k[3] << 32 | k[2], nb = db ^ 0x8000000000000000ull, a1 = func_00688AB0(P2(da, one));
        const uint64_t q = func_00688D68(P2(db, a1)), x = func_00688B18(P2(s, nb)), y = func_00688B18(P2(s, da));
        i = (int)(at++ & 7); dk[i].set = 1;
        for (int j = 0; j < 4; j++) dk[i].k[j] = k[j];
        dk[i].f[0] = func_00689188(P1(x)); dk[i].f[1] = func_00689188(P1(y)); dk[i].f[2] = func_00689188(P1(q));
    }
    static float v[8] __attribute__((aligned(32)));
    func_00536A40((uint32_t)(uintptr_t)v);
    v[2] = dk[i].f[0]; v[6] = dk[i].f[1];
    func_00536A10((uint32_t)(uintptr_t)v);
    func_00536460(dk[i].f[2]);
    PW(0x0089C708u) = 0; PW(0x0089C718u) = 0x3F800000u;
    return 0;
}
extern void __real_func_005290F0(float zn, float zf);
void __wrap_func_005290F0(float zn, float zf) { __real_func_005290F0(zn, far_cut(zf)); }
extern uint32_t __real_func_000F62A0(uint32_t a0, uint32_t a1, uint32_t a2, float f12, float f13, float f14, float f15);
uint32_t __wrap_func_000F62A0(uint32_t a0, uint32_t a1, uint32_t a2, float f12, float f13, float f14, float f15) {
    return __real_func_000F62A0(a0, a1, a2, f12 * DC_GFX_FAR_SCALE, f13 * DC_GFX_FAR_SCALE, f14, f15);
}

#ifndef DC_NOSTATS
void dc_ns_report(void) __attribute__((weak));   /* dc_nnsphere.c */
void dc_gfx_owner_report(void) {   /* called by dc_gfx_report (gs_pvr.c) when this file is linked */
    char b[DC_GFX_HIST * 32 + 8]; int n = 0;
    const uint32_t tf = hist_tframes ? hist_tframes : 1;
    for (int i = 0; i < DC_GFX_HIST && hist[i].vt; i++)
        n += snprintf(b + n, sizeof b - n, " %08x:%u/%u", (unsigned)hist[i].vt, (unsigned)hist[i].n, (unsigned)(hist[i].ns / 1000u / tf));
    if (n) printf("GFX: draw owners since the last report (vptr:draws/us per timed frame, %u timed)%s\n", (unsigned)hist_tframes, b);
    for (int i = 0; i < DC_GFX_HIST; i++) { hist[i].vt = hist[i].n = 0; hist[i].ns = 0; }
    hist_tframes = 0;
    if (dc_ns_report) dc_ns_report();
    if (cap_game)
        printf("GFX: particles cap %u (game %u), most effects drawn in a frame %u | PARTICLE heap %u B: used %u, peak %u "
               "since the layout switch, smallest largest-free %u (%u samples)\n",
               (unsigned)rd32(D_PART_CAP), (unsigned)cap_game, (unsigned)dc_gfx_stats.part_hw, (unsigned)ph.size,
               (unsigned)ph.used, (unsigned)ph.peak, ph.minbig == ~0u ? 0u : (unsigned)ph.minbig, (unsigned)ph.samples);
}
#endif
