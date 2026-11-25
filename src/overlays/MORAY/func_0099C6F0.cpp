#include "common.h"
struct R { u8 p0[4]; s32 unk4; s32 unk8; s32 unkC; };
struct U { u8 p0[0x10]; R* unk10; };
extern "C" void func_002F3740(R* r, s32 a);
extern "C" s32 func_0099C6F0(void* s, U* u) {
    u->unk10->unk8 = 10;
    func_002F3740(u->unk10, 1);
    u->unk10->unk4 = 0;
    return 1;
}
