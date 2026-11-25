#include "common.h"
struct U { u8 p0[0x10]; s32* unk10; };
extern "C" s32 func_0098B1E0(void* s, U* u) {
    *u->unk10 = 30;
    return 1;
}
