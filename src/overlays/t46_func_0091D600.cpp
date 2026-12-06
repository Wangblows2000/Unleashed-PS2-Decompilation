#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct B16 { u8 b[16]; };
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
struct S {
    u8 p0[0x4D0]; u8 u4D0[0x10];
    u8 p1[0xA70 - 0x4E0]; f32 uA70;
    u8 p2[0xA90 - 0xA74]; H* uA90; H* uA94;
    u8 p3[0xA9C - 0xA98]; s32 uA9C[7];
};
extern "C" void* D_00872F58;
extern "C" u32 D_0093C050[];
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" H* hkpSphereShape_Construct(H* p, f32 r);
extern "C" H* hkpCapsuleShape_Construct(H* p, V4* a, V4* b, f32 r);
extern "C" void func_0023AD20(S* s);
extern "C" void* func_001FE730(B16*, s32);
extern "C" void* func_001FE6E0(B16*);
extern "C" void* func_001FE690(B16*);
extern "C" void* Bitset128_ConstructWithBit(B16*, s32);
extern "C" void* func_001FEE70(void*, void*);
extern "C" s32 func_0023AD70(S*, CO_008D2510_008D3660*, H*, void*, void*);
extern "C" void func_0023AF90(S*, s32, s32);
extern "C" void func_0091D600(S* s) {
    if (s->uA90 == 0) {
        H* u = func_00552A30(D_00872F58, 0x20, 0x26);
        u->sz = 0x20;
        if (u) u = hkpSphereShape_Construct(u, 2.0f * s->uA70);
        s->uA90 = u;
    }
    if (s->uA94 == 0) {
        f32 r = 0.95f * s->uA70;
        V4 a(r / 2.0f, 0.0f, 0.0f, 0.0f);
        V4 b(-r / 2.0f, 0.0f, 0.0f, 0.0f);
        H* p = func_00552A30(D_00872F58, 0x40, 0x26);
        p->sz = 0x40;
        if (p) p = hkpCapsuleShape_Construct(p, &a, &b, r);
        s->uA94 = p;
    }
    func_0023AD20(s);
    void* filt;
    H* shape;
    s32 flag;
    s32 i;
    for (i = 0; i < 7; i++) {
        if (i < 5) {
            B16 q1;
            void* x = func_001FE730(&q1, 0x12);
            B16 q2;
            filt = func_001FEE70(x, func_001FE6E0(&q2));
            shape = (i < 3) ? s->uA90 : s->uA94;
            flag = 1;
        } else {
            B16 q3;
            void* x = func_001FE690(&q3);
            B16 q4;
            filt = func_001FEE70(x, Bitset128_ConstructWithBit(&q4, 0x10));
            shape = s->uA94;
            flag = 0;
        }
        {
            CO_008D2510_008D3660 co(D_0093C050[i]);
            s->uA9C[i] = func_0023AD70(s, &co, shape, filt, s->u4D0);
        }
        func_0023AF90(s, s->uA9C[i], flag != 0);
    }
}
