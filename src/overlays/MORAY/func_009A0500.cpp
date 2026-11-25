#include "common.h"
struct R { u8 p0[4]; s32 unk4; s32 unk8; s32 unkC; };
struct U { u8 p0[0x10]; R* unk10; };
struct T { u8 p0[0x5E4]; s32 unk5E4; };
extern "C" void* D_00872F48;
extern "C" void func_001ED750(void* g, s32 a, s32 b);
extern "C" void func_002F3740(R* r, s32 a);
extern "C" s32 func_009A0500(T* s, U* u) {
    u->unk10->unkC = s->unk5E4;
    func_001ED750(D_00872F48, 0, 0);
    u->unk10->unk8 = 0;
    func_002F3740(u->unk10, 1);
    u->unk10->unk4 = 1;
    return 1;
}
