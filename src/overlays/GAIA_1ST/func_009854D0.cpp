#include "common.h"
struct T { u8 p0[0xEDC]; u32 unkEDC[4][3]; };
extern "C" void func_003F9020(u32 a);
extern "C" void func_009854D0(T* s, s32 idx) {
    for (s32 i = 0; i < 3; i++) func_003F9020(s->unkEDC[idx][i]);
}
