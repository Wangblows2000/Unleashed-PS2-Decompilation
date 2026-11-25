#include "common.h"
struct U { u8 p0[4]; s16 unk4; };
extern "C" void* D_00872F58;
extern "C" U* func_00552A30(void* m, s32 id, s32 k);
extern "C" void func_00989550(s32 id) {
    U* u = func_00552A30(D_00872F58, id, 0x26);
    u->unk4 = id;
}
