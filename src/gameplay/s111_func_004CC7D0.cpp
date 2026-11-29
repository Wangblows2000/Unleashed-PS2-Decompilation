#include "common.h"
struct S004CC7D0 { char pad0[0x2D0]; s32 f2D0; s32 f2D4; s32 f2D8; f32 f2DC; f32 f2E0; f32 f2E4; s32 f2E8; s32 f2EC; u8 f2F0; u8 f2F1; u8 f2F2; u8 f2F3; };
struct G4790 { char pad[0x6D8]; s32 f6D8; };
extern "C" S004CC7D0* D_00873940;
extern "C" G4790* D_008737E0;
extern "C" s32 D_0087C334[];
extern "C" void func_004CC8E0(void*);
extern "C" void func_004CD160(void*, s32);
extern "C" S004CC7D0* func_004CC7D0(S004CC7D0* p) {
    p->f2D4 = 0; p->f2D8 = 0; p->f2DC = 1.0f; p->f2E8 = 0; p->f2EC = 0;
    p->f2F0 = 0; p->f2F2 = 0; p->f2F3 = 0;
    D_00873940 = p;
    *(s32*)p = 0; *(s32*)((char*)p + 4) = 0;
    p->f2D0 = 0; p->f2E0 = 1.0f;
    p->f2F1 = D_008737E0->f6D8;
    p->f2E4 = (f32)(p->f2F1 * D_0087C334[0] * 2);
    func_004CC8E0(p);
    for (s32 i = 0; i < 8; i++) func_004CD160(p, i);
    return p;
}
