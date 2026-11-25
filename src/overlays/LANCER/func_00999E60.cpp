#include "common.h"
struct T { u8 p0[0x5CC]; s32 unk5CC; u8 p1[0x670 - 0x5D0]; s32 unk670; u8 p2[0x69C - 0x674]; void* unk69C; };
extern "C" void func_002F39F0(void* p);
extern "C" void func_00999E60(T* s) {
    if (s->unk670 && !s->unk5CC && s->unk69C) func_002F39F0(s->unk69C);
}
