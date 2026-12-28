/* The Werehog's two rows of marks under the gauges (0x3A3A80 life, 0x3A45B0 the shield's): every step of the HUD the original writes the
 * picture number of each mark twice, first "empty" into all of them, then "full" into the ones he has, about 38 times a name printed, a
 * scene and a node looked up by name and a counted pointer made and dropped; and because the number does change twice, the nodes were
 * calculated and drawn anew as well. Here each mark gets its last number only, and only when it does not have it (0x281850's own question),
 * through the cast kept in dc_csdmemo.c (dc_csd_keep: dropped with the memory it lies in or when a scene comes or goes). */
#pragma once
#include "shared.h"
#include "hk_vu.h"
#define GP_ 0x00877F70u
#define CX (W(s + 0x50))
#define PIP_ROW 6u
#define PIP_SCENES 3u
extern "C" u32 func_001ED790(u32, u32, u32), func_00681230(u32, u32, ...);
extern "C" void func_00218A70(u32, u32, u32, u32), func_00281850(u32, f32), func_003A3DE0(u32), func_003A4030(u32), func_003A4260(u32), func_003A4430(u32);
/* kept casts: { project, cast (0 not looked up, 1 the project has no such node) }, src/mem/dc_csdmemo.c */
extern "C" u32 dc_csd_kept[][2], dc_csd_keep(u32 i, u32 m, u32 scene, u32 name);
/* the cast t shows number `to`. What is applied (+ 0x40) may have been moved by an animation: the original's change of a mark he has (`own`:
 * set to empty first) puts it back, that of an empty one does not */
SH_INL void pip_set(u32 t, f32 to, int own) {
    const u32 o = W(t + 0xC);
    if ((W(o + 0x74) & 0x40) && F(W(o + 0x78) + 0x18) == to) {
        if (!own || F(o + 0x40) == to) return;
        func_00281850(t, 0.0f);
    }
    func_00281850(t, to);
}
static __attribute__((noinline)) void pip_named(u32 i, u32 self, u32 m, u32 scene, u32 fmt, u32 no, u32 v, int own) {
    static char name[16];   /* static: a 32-bit address on the host test too */
    func_00681230((u32)(uintptr_t)name, fmt, no);
    if (i != ~0u && dc_csd_keep(i, m, scene, (u32)(uintptr_t)name) > 1) {
        pip_set(dc_csd_kept[i][1], (f32)(v + v * 10000), own);
        return;
    }
    func_00218A70(self, scene, (u32)(uintptr_t)name, v);   /* makes the node when it is asked for the first time */
}
/* marks 1 .. max(row, n): number `rest(i)` from n on, 1 below, 2 for the last one he has */
template <class R> static inline __attribute__((always_inline)) void pip_row(u32 s, u32 first, u32 list, u32 fmt, u32 row, u32 n, R rest) {
    const u32 self = W(CX + 0x86C), m = W(self), nm[4] = {W(list), W(list + 4), W(list + 8), W(list + 12)};
    if (!m) return;
    for (u32 i = 0; i < row || i < n; i++) {
        const u32 v = i >= n ? rest(i) : i + 1 == n ? 2 : 1;
        const f32 to = (f32)(v + v * 10000);
        for (u32 j = 0; j < 4 && nm[j]; j++) {
            const u32 k = i < PIP_ROW && j < PIP_SCENES ? first + i * PIP_SCENES + j : ~0u;   /* < 36: IX_KN of dc_csdmemo.c */
            if (k != ~0u && dc_csd_kept[k][0] == m && dc_csd_kept[k][1]) {
                const u32 t = dc_csd_kept[k][1];
                if (t != 1) pip_set(t, to, i < n);
            } else pip_named(k, self, m, nm[j], fmt, i + 1, v, i < n);
        }
    }
}
struct Gauge { u32 a[3], table; f32 now, part, max; u32 n; f32 b[2]; u32 on, pad; };   /* what the player's object fills in (0x30 bytes) */
#ifndef GAUGE
#define GAUGE Gauge
#endif
SH_INL void gauge_value(const Gauge *g, u32 to, u32 percent) {
    const f32 q = percent ? 100.0f * divf(g->part, g->max) : g->part;
    F(to) = g->now; F(to + 4) = q; F(to + 8) = g->max;
}
SH_INL void gauge_moved(u32 cx, u32 was, u32 n) { if (was < n) func_003A3DE0(cx); else if (was != n) func_003A4030(cx); }
