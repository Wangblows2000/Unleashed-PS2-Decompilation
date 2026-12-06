#include "common.h"
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CO_0098D2F0_0098F3A0 {
    char pad[0xC];
    CO_0098D2F0_0098F3A0(const char* s);
    ~CO_0098D2F0_0098F3A0();
};
extern "C" void func_001F94C0(void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE() { func_001F94C0(this); }
    CVector_BEETLE(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct G { u8 p0[0xA0]; f32 uA0; };
struct M { u8 p0[0x994]; G* u994; };
struct O {
    u8 p0[0x594]; M* u594; u8 pp[0x5A0 - 0x598]; u8 u5A0[0x600 - 0x5A0]; u8 u600[0x10]; u8 u610[0x7D4 - 0x610];
    f32 u7D4; u8 p1[0x7E0 - 0x7D8]; CVector_BEETLE u7E0; s32 u7F0; s32 u7F4; s32 u7F8;
};
struct T { u8 p0[0x5C]; O* u5C; };
extern "C" char D_009991E8[];
extern "C" void func_00987430(M*, CVector_BEETLE*, s32);
extern "C" void func_001F92E0(void*, void*);
extern "C" CVector_BEETLE func_00986E70(CVector_BEETLE*, void*);
extern "C" CVector_BEETLE func_00984AF0(CVector_BEETLE*, const CVector_BEETLE&);
extern "C" void func_00278B40(O*, CVector_BEETLE*);
extern "C" void func_00994F90(O*, s32);
extern "C" SP func_001620C0(void*, const CO_0098D2F0_0098F3A0&, f32);
extern "C" void func_00995190(O*, CVector_BEETLE*, void*);
extern "C" void BossEggBeetleMissile_CStateFire_vfunc05_BEETLE(T* s) {
    CVector_BEETLE a;
    CVector_BEETLE b;
    func_00987430(s->u5C->u594, &a, s->u5C->u7F8);
    func_001F92E0(s->u5C->u610, s->u5C->u600);
    func_00984AF0(&b, func_00986E70(&a, s->u5C->u610));
    func_00278B40(s->u5C, &b);
    s->u5C->u7F0++;
    if (s->u5C->u7F0 > 45) {
        func_00994F90(s->u5C, 2);
        s->u5C->u7F0 = 0;
        s->u5C->u7D4 = s->u5C->u594->u994->uA0;
        if (s->u5C->u7F4 == 0) {
            s->u5C->u7D4 += 6.0f;
            func_00984AF0(&s->u5C->u7E0, CVector_BEETLE(5.0f, 0.0f, 0.0f));
        } else {
            s->u5C->u7D4 -= 6.0f;
            func_00984AF0(&s->u5C->u7E0, CVector_BEETLE(-5.0f, 0.0f, 0.0f));
        }
        CO_0098D2F0_0098F3A0 c(D_009991E8);
        func_001620C0(s->u5C->u5A0, c, 0.0f);
    }
    func_00995190(s->u5C, &a, s->u5C->u610);
}
