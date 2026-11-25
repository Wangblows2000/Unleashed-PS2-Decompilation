#include "common.h"
struct E { u8 b[0x110]; };
struct T { u8 p0[0xC]; E* unkC; };
extern "C" E* func_00991C00(T* s, s32 i) {
    return &s->unkC[i];
}
