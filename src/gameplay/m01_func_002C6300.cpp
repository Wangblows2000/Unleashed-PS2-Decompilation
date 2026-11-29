#include "common.h"
extern "C" void func_00698560(s32 ch, s32 v);
extern "C" void func_002C6300(s32 a, s32 b) {
    s32 ch = (u8)(a + 1);
    if (ch <= 0 || ch > 0xFF) return;
    s32 v = (b * 127) / 100;
    if (v < 0) v = 0;
    if (v > 0x7F) v = 0x7F;
    func_00698560(ch, v);
}
