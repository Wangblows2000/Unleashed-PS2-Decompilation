#include "common.h"
struct R { u8 p0[4]; s32 unk4; s32 unk8; s32 unkC; };
struct U { u8 p0[0x10]; R* unk10; };
struct T { u8 p0[0x250]; u8 unk250[4]; };
extern "C" s32 func_002F37E0(void* p);
extern "C" void func_002F3740(R* r, s32 a);
extern "C" s32 func_00997790(T* s, U* u) {
    u->unk10->unkC = func_002F37E0(s->unk250);
    u->unk10->unk8 = 0;
    func_002F3740(u->unk10, 0);
    u->unk10->unk4 = 0;
    return 1;
}
