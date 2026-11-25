#include "common.h"
extern "C" void* D_00872F48;
extern "C" void func_001ECC90(void* g, s32 a);
struct T { u8 p0[0xC8]; f32 unkC8; u8 p1[0x121C - 0xCC]; s32 unk121C; };
struct U { u8 p0[0x10]; s32* unk10; };
extern "C" s32 func_00991560(T* s, U* u) {
    s32 v;
    if (s->unkC8 <= 0.0f) {
        func_001ECC90(D_00872F48, 0);
        v = 2;
    } else {
        v = s->unk121C;
        if (v == 2) v = 1;
    }
    *u->unk10 = v;
    return 1;
}
