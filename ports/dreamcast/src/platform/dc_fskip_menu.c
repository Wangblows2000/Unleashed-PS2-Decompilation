/* Options screen 'Frame Skip' (ld --wrap, Makefile GAME_WRAPS). The vibration row of ui_option_ps2_us is repurposed
 * (the port has no rumble): its label reads 'Frame Skip' and its two items 'AUTO' / 'OFF' (build-time texture edit,
 * assets/tools/vmutext/fskip_menu.py). The original menu code is unchanged: OptionMenu_ApplyVibrationSelection
 * (0x00455B10) still stores item 0 as 1 and item 1 as 0 through the vibration setter func_0047DB50 (singleton
 * func_0047D8A0, field saved with the game's settings), and the highlight still reads the getter func_0047DB40.
 * Here the stored value drives dc_fskip_mode (src/pvr/dc_gfx_policy.c): 1 -> -1 (Auto), 0 -> 0 (Off).
 *   setter: every write maps the new value.
 *   getter: a read that sees a value different from the last one seen maps it, so a settings save loaded from the
 *           VMU takes effect at the next read of the field without overriding other writers of dc_fskip_mode on
 *           every call.
 * Default (fresh settings: vibration on) = Auto. */
#include <stdint.h>

extern int dc_fskip_mode;

#define FS_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define FS_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19

uint32_t __real_func_0047DB50(FS_ARGS);
uint32_t __real_func_0047DB40(FS_ARGS);

static int fs_seen = -2;

static void fs_apply(uint32_t v)
{
    int b = v != 0;
    fs_seen = b;
    dc_fskip_mode = b ? -1 : 0;
}

uint32_t __wrap_func_0047DB50(FS_ARGS)
{
    uint32_t r = __real_func_0047DB50(FS_PASS);
    fs_apply(a1 & 0xFF);
    return r;
}

uint32_t __wrap_func_0047DB40(FS_ARGS)
{
    uint32_t r = __real_func_0047DB40(FS_PASS);
    if ((int)((r & 0xFF) != 0) != fs_seen) fs_apply(r & 0xFF);
    return r;
}
