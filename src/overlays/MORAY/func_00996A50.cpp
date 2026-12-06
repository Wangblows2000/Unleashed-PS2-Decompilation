#include "common.h"
struct U { u8 p0[4]; s16 h4; };
struct Q { u8 b[16]; };
struct CO_00990B00_00991A50 { u32 unk0, unk4, unk8; CO_00990B00_00991A50(u32 a); ~CO_00990B00_00991A50(); };
extern u8 D_009A4670[];
struct S { u8 p0[0xC0]; u8 uC0[0x10]; u8 p1[0x204 - 0xD0]; void* w204; void* w208; };
extern "C" void* D_00872F58;
extern "C" void func_0023AD20(S*);
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpSphereShape_Construct(void*, f32);
extern "C" void* func_001FE690(Q*);
extern "C" void* Bitset128_ConstructWithBit(Q*, s32);
extern "C" void* func_001FEE70(void*, void*);
extern "C" void* func_0023AD70(S*, CO_00990B00_00991A50*, void*, void*, void*);
extern "C" void func_0023B070(S*, void*, s32);
extern "C" void func_0023B100(S*, s32, void*, s32);
extern "C" void func_00996A50(S* s) {
    func_0023AD20(s);
    U* u = (U*)func_00552A30(D_00872F58, 0x20, 0x26);
    u->h4 = 0x20;
    void* r = u;
    if (u) r = hkpSphereShape_Construct(u, 3.0f);
    s->w204 = r;
    {
        CO_00990B00_00991A50 a((u32)D_009A4670);
        Q b;
        void* x = func_001FE690(&b);
        Q c;
        void* y = func_001FEE70(x, Bitset128_ConstructWithBit(&c, 0x23));
        s->w208 = func_0023AD70(s, &a, s->w204, y, s->uC0);
    }
    func_0023B070(s, s->w208, 0);
    func_0023B100(s, 0, s->w208, 0);
}
