/* Game behaviour policy (ld --wrap, Makefile GAME_WRAPS): user-approved cuts that change WHEN game work runs, never
 * what gameplay computes (docs/ROADMAP_30FPS.md "Game behaviour policy"). Unlike src/platform/dc_gamefast.c these are
 * not exact replacements: the HUD animates at half rate and the Havok pool is collected less often. Plain C, no KOS
 * headers: tests/asm_c/test_gamecut.sh links this file with stub originals.
 *
 * HUD half rate. func_003B5FA0 = CsdDisp_vfunc03(this, dt), the CsdDisp task's update slot (+0x14), does all HUD work
 *   once per frame: 3B5D50 / 3B6110 (lock-on and event edges), CockpitHud_UpdateCounters 3B52E0 (scene-by-key lookups,
 *   sprintf, MsgGet* queries) and 3A8590 (~25 x 218440 -> 284150 cast walks filling the node vertex buffers and the
 *   node+0x140 ready flags). Drawing is separate (scene vfunc +0x24 -> 28C0A0) and reads those persistent buffers, so
 *   the HUD is still drawn every frame. In steady play every 2nd call returns at once and adds its dt to a carry; the
 *   next call passes carry + dt, so the HUD clock gets the same total time. Steady play = all of:
 *   - the mode manager D_00872C08 exists and its +0x28 == 4 (action stage), the task's +4 bit 4 is clear,
 *   - not busy: this+0x50 -> +0xA40 == 0 (the original then does nothing),
 *   - no dt override: *(f32 *)(D_00872F48 + 8) == 0 (3A8590 replaces dt with it: those frames run at full rate),
 *   - this is the task CsdDisp_vfunc02 (start) last ran for, and >= 360 dt units (dt is in 60 Hz frames: 6 s) have
 *     passed since: the Ready / Go countdown runs at full rate,
 *   - the game is not paused (D_00873338 bit 2) and the pad has no new press in this update: 3A8590 -> 3B3DF0 also runs the
 *     HUD's state machine, which reads the pad's edge word (one update long): pause menu 3B9EE0 / 3B8550 / 3B83E0 /
 *     3B9930, item and mission windows 3AD6A0, 3ADAD0, 3B0780, 3B2ED4, 3B339C, 3C74B4, 442DFC, 4442A0, 445364. A press
 *     in a skipped update was lost: a pause opened on the wrong one of two updates took no button,
 *   - no node rebuild since the last update: func_0028E420 or func_0028E300 (they clear node+0x140) ran outside
 *     the HUD update (ring level-up, HUD events, item count text) -> the next call runs, so no element blinks.
 *   Never two skips in a row. Any other call delivers carry + dt (a busy / h4 frame drops it, as the original drops
 *   its own dt). Game state is untouched: the HUD reads game state only through queries and writes HUD / CSD memory.
 *
 * Havok pool GC throttle. func_001F0DB0 calls the hkPoolMemory singleton D_00872F64's vtable +0x34 (551310
 *   garbageCollect: sorts the pages, bins every free block into its page, rebuilds the 16 free lists, moves fully free
 *   pages to +0xA1C, page count +0xD2C down) and +0x3C (551670: those pages back to the game heap), every frame from
 *   the ModeActionSonic update (0ED450 / 0EE6E0 / 0EEE70). In steady play (mode word 0x0087099C == 4 and the action
 *   mode object [0x00872CAC]+0x1C == 8, play_watch's test in src/mem/dc_cold.c) only 1 call in 16 runs it; it also
 *   runs when the pool page count grew by 2 or more pages (16 KiB) since the last run, when the pool object changed,
 *   and on every call outside steady play (stage load, EvilSonic_InitMotionSet 25ED80 / 25F130). Data values are
 *   unchanged; later pool blocks get other (equally valid) addresses, and up to 15 frames of free pages stay pooled. */
#include <stdint.h>
#include <stdio.h>

#define GC_W32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define GC_W16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define GC_W8(a)  (*(volatile uint8_t *)(uintptr_t)(a))
#define GC_F32(a) (*(volatile float *)(uintptr_t)(a))
#define GC_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19

uint32_t dc_game_section(void) { return GC_W32(0x0087F7CCu); }   /* its section, + 0x1C */
uint32_t dc_game_title(void) { return GC_W32(0x0087099Cu) == 9; }   /* MTitle (src/pvr/gs_pvr.c) */
uint32_t dc_game_stage(void) { return GC_W32(0x0087F7B0u); }   /* CGameSetting stage id (PVR-PEAK line, src/pvr/pvr_ta.c) */

#define HUD_MGR   0x00872C08u   /* D_00872C08 (gp-0x5368): mode manager, +0x28 = mode */
#define HUD_DTO   0x00872F48u   /* D_00872F48: dt override object, f32 at +8 */
#define GM_PAUSE  0x00873338u   /* D_00873338 (u16): pause flags, bit 2 = the pause menu (func_00324B20) */
#define PAD_MGR   0x00872CC0u   /* D_00872CC0: pad manager; [+0x2C0][0] = pad 0's state (func_000E19A0), +8 = new presses */
#define HUD_RUNIN 360.0f        /* dt units (60 Hz frames) at full rate after the HUD start */
#define GM_MODE   0x0087099Cu   /* mode word: 4 = MActionSonic */
#define GM_TITLE  9u            /* MTitle */
#define GM_MS     0x00872CACu   /* action mode object; +0x1C = state word, 8 = play */
int dc_title_shown(void) { return GC_W32(GM_MODE) == GM_TITLE; }   /* the title's mode runs: logo, Press Start, its menu (src/pvr/pvr_ta.c ta_scene) */
#define HK_POOL   0x00872F64u   /* D_00872F64 hkPoolMemory singleton; +0xD2C = page count */
#define GC_EVERY  16u
#define GC_GROW   2u

struct dc_gamecut_stats { uint32_t hud_run, hud_skip, hud_forced, gc_run, gc_skip, gc_grow; } dc_gamecut_st;

/* ---- HUD ---- */
static uint32_t hud_obj, hud_skipped, hud_dirty, hud_in;
static float hud_acc, hud_since;
static int hud_input(void) {   /* the HUD's state machine must see this update */
    if (GC_W16(GM_PAUSE) & 4u) return 1;
    uint32_t p = GC_W32(PAD_MGR);
    if (p && (p = GC_W32(p + 0x2C0))) p = GC_W32(p);
    return p && GC_W32(p + 8);
}
uint32_t __real_func_003B5FA0(GC_ARGS);
uint32_t __wrap_func_003B5FA0(GC_ARGS) {
    const uint32_t mgr = GC_W32(HUD_MGR);
    int steady = 0;
    if (mgr && a0 == hud_obj && GC_W32(mgr + 0x28) == 4u && !(GC_W16(a0 + 4) & 4u)) {
        const uint32_t p50 = GC_W32(a0 + 0x50), dto = GC_W32(HUD_DTO);
        steady = p50 && !GC_W8(p50 + 0xA40) && dto && GC_F32(dto + 8) == 0.0f;
        if (hud_input()) steady = 0;
    }
    if (a0 == hud_obj && hud_since < HUD_RUNIN) hud_since += f12;
    if (steady && hud_since >= HUD_RUNIN) {
        if (!hud_skipped && !hud_dirty) {
            hud_acc += f12; hud_skipped = 1; dc_gamecut_st.hud_skip++;
            return 0;
        }
        if (!hud_skipped) dc_gamecut_st.hud_forced++;
    }
    const float dt = hud_skipped ? hud_acc + f12 : f12;
    hud_acc = 0.0f; hud_skipped = 0; hud_dirty = 0; dc_gamecut_st.hud_run++;
    hud_in = 1;
    const uint32_t v = __real_func_003B5FA0(a0, a1, a2, a3, t0, t1, t2, t3, dt, f13, f14, f15, f16, f17, f18, f19);
    hud_in = 0;
    return v;
}
void __real_func_003A8470(uint32_t self);
void __wrap_func_003A8470(uint32_t self) {   /* CsdDisp_vfunc02 (called through its vtable), task start: a new HUD, full rate for HUD_RUNIN */
    __real_func_003A8470(self);
    hud_obj = self; hud_since = 0.0f; hud_acc = 0.0f; hud_skipped = 0; hud_dirty = 0;
}
uint32_t __real_func_0028E420(GC_ARGS);
uint32_t __wrap_func_0028E420(GC_ARGS) {   /* node (re)build: clears node+0x140 until the next cast walk */
    if (!hud_in) hud_dirty = 1;
    return __real_func_0028E420(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
uint32_t __real_func_0028E300(GC_ARGS);
uint32_t __wrap_func_0028E300(GC_ARGS) {   /* the same for the cast types 0 and 1 */
    if (!hud_in) hud_dirty = 1;
    return __real_func_0028E300(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}

/* ---- Havok pool GC ---- */
static uint32_t gc_pool, gc_pages, gc_n;
void __real_func_001F0DB0(void);
void __wrap_func_001F0DB0(void) {
    const uint32_t pool = GC_W32(HK_POOL);
    if (pool && pool == gc_pool && GC_W32(GM_MODE) == 4u) {
        const uint32_t ms = GC_W32(GM_MS);
        if (ms && GC_W32(ms + 0x1C) == 8u) {
            if ((int32_t)(GC_W32(pool + 0xD2C) - gc_pages) >= (int32_t)GC_GROW) dc_gamecut_st.gc_grow++;
            else if (++gc_n < GC_EVERY) { dc_gamecut_st.gc_skip++; return; }
        }
    }
    __real_func_001F0DB0();
    gc_n = 0; dc_gamecut_st.gc_run++;
    gc_pool = GC_W32(HK_POOL);
    gc_pages = gc_pool ? GC_W32(gc_pool + 0xD2C) : 0;
}

void dc_meshcull_report(void) __attribute__((weak));   /* src/platform/dc_meshcull.c (not in tests/asm_c/test_gamecut.sh) */
void dc_gamecut_report(void) {   /* PROF windows (src/prof/dc_prof.c) */
    printf("gamecut: hud %lu run, %lu skipped, %lu forced by node rebuilds; hkgc %lu run, %lu skipped, %lu forced by "
           "page growth\n", (unsigned long)dc_gamecut_st.hud_run, (unsigned long)dc_gamecut_st.hud_skip,
           (unsigned long)dc_gamecut_st.hud_forced, (unsigned long)dc_gamecut_st.gc_run,
           (unsigned long)dc_gamecut_st.gc_skip, (unsigned long)dc_gamecut_st.gc_grow);
    if (dc_meshcull_report) dc_meshcull_report();
}
