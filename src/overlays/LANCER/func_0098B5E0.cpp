#include "common.h"
struct T { u8 p0[0x9F8]; s32 unk9F8; };
struct U { u8 p0[0x10]; s32* unk10; };
extern "C" s32 func_0098B5E0(T* s, U* u) {
    if (s->unk9F8 == -1) *u->unk10 = 40;
    else *u->unk10 = -1;
    return 1;
}
