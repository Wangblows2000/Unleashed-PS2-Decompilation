#include "common.h"
struct T { u8 p0[0x6A8]; s32 unk6A8; s32 unk6AC; u8 p1[0x704-0x6B0]; s32 unk704; };
extern "C" void func_0023B100(T* s, s32 a, s32 b, s32 c);
extern "C" void func_00992660(T* s) {
    s->unk6A8 = 0;
    s->unk6AC = 0;
    func_0023B100(s, 0, s->unk704, 0);
}
