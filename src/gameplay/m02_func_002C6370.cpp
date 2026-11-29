#include "common.h"
extern "C" void func_006986B0(s32 ch, s32 v);
static inline s32 scale(s32 v) {
    if (v > 0) return v * 6300 / 100;
    return v * 6400 / 100;
}
extern "C" void func_002C6370(s32 idx, s32 v) {
    s32 ch = (u8)(idx + 1);
    if (ch <= 0 || ch > 0xFF) return;
    func_006986B0(ch, scale(v));
}
