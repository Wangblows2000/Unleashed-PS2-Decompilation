#include "common.h"
struct U { u8 p0[0xF0]; s32 unkF0; };
struct T { u8 p0[0x994]; U* unk994; };
extern "C" s32 func_00989C60(T* s) {
    s->unk994->unkF0 = 0;
    return 1;
}
