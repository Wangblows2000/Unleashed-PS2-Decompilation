#include "common.h"
struct S { s32 unk0; };
struct P { u8 unk0[0x10]; S* unk10; };
struct O { u8 unk0[0xA48]; f32 unkA48; };
extern void* D_00872F48;
extern "C" void func_001ECC90(void*, s32);
extern "C" s32 func_009943A0(O* s, P* p) {
    s32 v;
    if (s->unkA48 <= 0.0f) { func_001ECC90(D_00872F48, 0); v = 1; } else v = 0;
    p->unk10->unk0 = v;
    return 1;
}
