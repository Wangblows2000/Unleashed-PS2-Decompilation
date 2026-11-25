#include "common.h"
struct V { u8 p0[0x128]; s32 unk128; };
struct T { u8 p0[0x594]; V* unk594; };
struct U { u8 p0[0x10]; u8* unk10; };
extern "C" s32 func_00991520(T* s, U* u) {
    if (s->unk594->unk128 != 0 ? 1 : 0) {
        *u->unk10 = 1;
        return 1;
    }
    *u->unk10 = 0;
    return 0;
}
