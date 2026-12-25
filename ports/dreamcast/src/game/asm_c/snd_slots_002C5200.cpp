/* func_002C5200 (sound object t): fade of the pause volume, volume ramp, then the 48 sound slots (60 bytes each from + 0x28).
 * Nearly all slots are idle (flags + 8 all clear): 0x2C5670 does nothing for those and 0x2C5740 only counts + 0x34 down, so
 * both are done here in the loop; slots with a flag set go through the original functions. */
#include <stdint.h>
typedef uint8_t u8; typedef int8_t s8; typedef uint16_t u16; typedef int32_t s32; typedef uint32_t u32;
struct Slot { u8 p0[8]; u16 flags; u8 pA[0x2A]; s32 wait; u8 p38[4]; };
struct Snd { u8 p0[2], paused, p3, fade; s8 vol; u8 any, p7[13]; s32 ramp; u8 p18[4]; s32 step, level; u8 p24[4]; Slot slot[48]; };
static_assert(sizeof(Slot) == 0x3C && sizeof(Snd) == 0x28 + 48 * 0x3C, "layout");
extern "C" {
void func_002C6430(void), func_002C53B0(Snd *t, s8 v), func_002C5670(Slot *e, s8 v), func_002C5740(Slot *e);
void func_002C5200(Snd *t) {
    if (!t->paused) {
        if (t->fade) { if (t->vol > 0) { const s32 v = t->vol - 15; t->vol = v < 0 ? 0 : v; } }
        else if (t->vol < 100) { const s32 v = (s8)(t->vol + 15); t->vol = v > 100 ? 100 : v; }
    }
    func_002C6430();
    if ((u32)t->ramp < 2) {
        s32 v = t->level + t->step;
        if (t->ramp == 0) { if (v > 100) v = 100; } else if (v < 0) v = 0;
        t->level = v;
        func_002C53B0(t, v);
    }
    bool any = false;
    Slot *e = t->slot;
    for (int n = 48; n; n--, e++) {
        if (__builtin_expect(e->flags == 0, 1)) { if (!t->paused && e->wait > 0) e->wait--; continue; }
        if (!(e->flags & 0xC000)) func_002C5670(e, t->vol);
        if ((e->flags & 0x8000) || !t->paused) func_002C5740(e);
        if (e->flags & 8) any = true;
    }
    t->any = any;
}
}
