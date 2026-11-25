#include "common.h"
struct T { u8 p0[0x1C]; void* unk1C; u8 p1[0x78 - 0x20]; s32 unk78; };
extern "C" void func_00298C50(void* a, s32 b, s32 c);
extern "C" void func_009947B0(T* s) {
    if (s->unk1C) func_00298C50(s->unk1C, s->unk78, 0);
}
