#include "common.h"
extern "C" void func_0069A218(s32 ch, s32 v);
static inline s32 scale(s32 v) {
    if (v > 0) return v * 6300 / 100;
    return v * 6400 / 100;
}
extern "C" void func_002C68C0(s32 ch, s32 v) {
    if (ch <= 0 || ch > 0xFF) return;
    func_0069A218(ch, scale(v));
}
