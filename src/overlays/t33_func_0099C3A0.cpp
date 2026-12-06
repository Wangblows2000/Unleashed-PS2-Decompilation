#include "common.h"
struct U { u8 p0[4]; s16 h4; };
struct Q { u8 b[16]; };
struct CO_00993B40_009968C0 { u32 unk0, unk4, unk8; CO_00993B40_009968C0(void* a); ~CO_00993B40_009968C0(); };
struct S { u8 p0[0x54]; void* u54; u8 p1[0x60 - 0x58]; u8 u60[0x40]; void* uA0; };
extern "C" void* D_00872F58;
extern "C" void* D_00872B20;
extern "C" void func_0023AD20(S*);
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpSphereShape_Construct(void*, f32);
extern "C" void* func_001FE690(Q*);
extern "C" void* Bitset128_ConstructWithBit(Q*, s32);
extern "C" void* func_001FEE70(void*, void*);
extern "C" void* func_0023AD70(S*, CO_00993B40_009968C0*, void*, void*, void*);
extern "C" void func_0023B100(S*, s32, void*, s32);
extern "C" void func_0099C3A0(S* s) {
    func_0023AD20(s);
    if (s->u54 == 0) {
        U* u = (U*)func_00552A30(D_00872F58, 0x20, 0x26);
        u->h4 = 0x20;
        void* r = u;
        if (u) r = hkpSphereShape_Construct(u, 2.2f);
        s->u54 = r;
    }
    {
        Q b;
        void* x = func_001FE690(&b);
        Q c;
        void* y = func_001FEE70(x, Bitset128_ConstructWithBit(&c, 0x10));
        CO_00993B40_009968C0 a(D_00872B20);
        s->uA0 = func_0023AD70(s, &a, s->u54, y, s->u60);
    }
    func_0023B100(s, 1, s->uA0, 0);
}
