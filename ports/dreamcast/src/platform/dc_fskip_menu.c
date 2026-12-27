/* Options screen 'Frame Skip' (ld --wrap, Makefile GAME_WRAPS). The vibration row of ui_option_ps2_us is repurposed:
 * label 'Frame Skip', item 1 shows the current value, item 2 'OFF' (build-time texture edit,
 * assets/tools/vmutext/fskip_menu.py: AUTO in the ON row, 2..12 in ui_option_txt0300/0301, 14 / 16 in 0100/0101).
 * The original menu code is unchanged; the vibration byte (settings singleton func_0047D8A0 +3, lb/sb, saved with the
 * game's settings) now holds 0 = Off, 1 = Auto, N = draw 1 of N frames (2..16).
 *   func_0047DB50 (setter): the original item 0 (ON) writes 1 -> the value item 1 shows (Auto or N); item 1 (OFF) 0.
 *                 Only for the settings themselves: func_0047D8B0 also gives a new save record its defaults (func_0034DCD0).
 *   dc_fskip_sync: at every counted frame end (dc_gfx_policy.c dc_fskip_flip) a byte different from the last one seen is mapped to
 *                 dc_fskip_mode (0 -> 0, 1 -> -1, N -> N); a test's poke of dc_fskip_mode stays until the byte changes. The byte
 *                 itself decides, not who wrote it: a loaded save is copied over the settings (func_0034E2A0, 7 bytes), and
 *                 the getter, where this was looked at before, is read by the options screen and by rumble only. So a saved
 *                 Off stood in the menu and Auto ran in the stages (disc 8682dc014 on the console), and every new save record
 *                 put Auto back.
 *   func_00453DA0 (UpdateOptionMenu, per frame): with the cursor on row 3 (+0x174) and item 1 (+0x17C == 0), D-pad
 *                 Left / Right cycle Auto, Off, 2, 4 .. 16 and store it at once; item 1's picture follows.
 * Picture: the CSD sub-image records {u32 tex, f32 u0, v0, u1, v1} of the loaded project that show ON
 * (tex 14..25 = txt0301 / txt0300 x 6 languages, u 0..1, v 72/256..96/256) are found by a scan of the CSD arena
 * (src/mem/dc_csdarena.c: the CSD library's project blocks) on entering row 3, cached, and rewritten to the value's
 * rect (v = top/256 .. (top+24)/256; 14 / 16: tex + 12 = txt0101 / txt0100 of the same language). A cached record is
 * only written while it still holds one of these rects. Not found (project outside the arena): item 1 keeps AUTO,
 * the value still applies. Serial: 'FSKIP: n records (m cached)' once per scan. */
#include <stdint.h>
#include <stdio.h>
#include "../mem/dc_csdarena.h"

extern int dc_fskip_mode;
int dc_csdarena_on(void);
uint16_t dc_rpc_pad_told(void);    /* dc_rpc_pad.c: the buttons the game's last pad read got (taps latched) */
#define FS_LEFT  0x0080u           /* PS2 pad bits */
#define FS_RIGHT 0x0020u

#define FS_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define FS_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
#define FS_F8   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f
#ifndef FS_SETTINGS
#define FS_SETTINGS 0x008737F8u    /* the game's settings (func_0047D8A0) */
#endif
#define FS_BYTE()    ((int)*(volatile int8_t *)(uintptr_t)(FS_SETTINGS + 3))
#define FS_SET(o, v) __real_func_0047DB50((o), (uint32_t)(v), 0, 0, 0, 0, 0, 0, FS_F8)

uint32_t __real_func_0047DB50(FS_ARGS);
uint32_t __real_func_00453DA0(FS_ARGS);

static const int8_t fs_cycle[10] = { 1, 0, 2, 4, 6, 8, 10, 12, 14, 16 };
static int fs_seen = -2;           /* last byte mapped */
static int fs_shown = 1;           /* value item 1 shows (0 only while Off was picked with Left / Right) */
static int fs_row3;                /* cursor was on row 3 last frame */
static uint32_t fs_pad;            /* last D-pad bits */
#define FS_MAXREC 64
static uint32_t fs_rec[FS_MAXREC];
static int fs_nrec;

static int top_of(int v, int *texadd)   /* value byte -> rect top row (texture px), texture index offset */
{
    *texadd = 0;
    if (v == 0) return 95;
    if (v == 1) return 72;
    if (v >= 14) { *texadd = 12; return v == 14 ? 189 : 210; }
    return 117 + 20 * (v / 2 - 1);
}

static void fs_apply(int v)
{
    fs_seen = v;
    dc_fskip_mode = v == 0 ? 0 : v == 1 ? -1 : v;
    if (v) fs_shown = v;
}

static float fv(uint32_t a) { return *(volatile float *)(uintptr_t)a; }
static uint32_t uw(uint32_t a) { return *(volatile uint32_t *)(uintptr_t)a; }

/* record at a holds one of the value rects (base texture index in 14..25 returned, else -1) */
static int rec_base(uint32_t a)
{
    uint32_t tex = uw(a);
    if (fv(a + 4) != 0.0f || fv(a + 12) != 1.0f || tex < 14 || tex > 37) return -1;
    for (int i = 0; i < 10; i++) {
        int add, top = top_of(fs_cycle[i], &add);
        if (fv(a + 8) == top / 256.0f && fv(a + 16) == (top + 24) / 256.0f && tex >= 14u + add && tex <= 25u + add)
            return (int)tex - add;
    }
    return -1;
}

static void fs_scan(void)
{
    /* records still showing ON = a freshly loaded project: they replace the cache; none -> keep the cache (the same
     * project, its records already show a value; each is re-validated by rec_base before a write) */
    const float v0 = 72 / 256.0f, v1 = 96 / 256.0f;
    int n = 0;
    if (!dc_csdarena_on()) return;
    for (uint32_t a = CA_VA; a + 20 <= CA_VA + CA_SIZE && n < FS_MAXREC; a += 4) {
        uint32_t tex = uw(a);
        if (tex < 14 || tex > 25 || fv(a + 4) != 0.0f || fv(a + 8) != v0 || fv(a + 12) != 1.0f || fv(a + 16) != v1) continue;
        if (n == 0) fs_nrec = 0;
        fs_rec[fs_nrec++] = a; n++;
    }
    printf("FSKIP: %d records (%d cached)\n", n, fs_nrec);
}

static void fs_show(void)
{
    int add, top = top_of(fs_shown, &add);
    for (int i = 0; i < fs_nrec; i++) {
        uint32_t a = fs_rec[i];
        int base = rec_base(a);
        if (base < 0) continue;
        *(volatile uint32_t *)(uintptr_t)a = (uint32_t)(base + add);
        *(volatile float *)(uintptr_t)(a + 8) = top / 256.0f;
        *(volatile float *)(uintptr_t)(a + 16) = (top + 24) / 256.0f;
    }
}

uint32_t __wrap_func_0047DB50(FS_ARGS)
{
    if (a0 == FS_SETTINGS && (int8_t)a1 == 1) a1 = (uint32_t)fs_shown;     /* original item 0 'ON' -> the value item 1 shows */
    return __real_func_0047DB50(FS_PASS);
}

void dc_fskip_sync(void)
{
    const int v = FS_BYTE();
    if (v != fs_seen) fs_apply(v);
}

uint32_t __wrap_func_00453DA0(FS_ARGS)
{
    uint32_t r = __real_func_00453DA0(FS_PASS);
    int row3 = *(volatile int32_t *)(uintptr_t)(a0 + 0x174) == 3;
    const uint32_t pad = dc_rpc_pad_told() & (FS_LEFT | FS_RIGHT);
    if (row3 && !fs_row3) {                     /* entering the Frame Skip row: find the records, show the value */
        const int v = FS_BYTE();
        fs_shown = v ? v : fs_shown ? fs_shown : 1;
        fs_scan();
        fs_show();
    }
    if (row3 && *(volatile int32_t *)(uintptr_t)(a0 + 0x17C) == 0) {
        uint32_t edge = pad & ~fs_pad;
        if (edge) {
            int i = 0, cur = FS_BYTE();
            while (i < 10 && fs_cycle[i] != cur) i++;
            if (i == 10) i = 0;
            i = (edge & FS_RIGHT) ? (i + 1) % 10 : (i + 9) % 10;
            FS_SET(FS_SETTINGS, fs_cycle[i]);
            fs_shown = fs_cycle[i];             /* Off picked here: item 1 shows OFF (Cross on it keeps Off) */
            fs_show();
        }
    }
    fs_pad = pad;
    fs_row3 = row3;
    return r;
}
