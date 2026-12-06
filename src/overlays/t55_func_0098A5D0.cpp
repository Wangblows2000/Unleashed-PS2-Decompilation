#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER() { func_001F94C0(this); }
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
extern "C" void func_001FA490(void*, const void*);
struct M40 { u8 b[0x40]; M40(const M40& o) { func_001FA490(this, &o); } };
struct CC_0099AF40 {
    f32 f00; s32 f04; s32 f08; s32 f0C; CVector_KEEPER v10; CVector_KEEPER v20;
    CC_0099AF40();
};
extern "C" void* func_000D6BD0(unsigned int);
struct CC_0099B180 {
    char pad[0x640];
    CC_0099B180(const CC_0099AF40&);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct Obj { u8 p0[4]; u16 u4; u8 p1[0x634 - 6]; s32 u634; };
struct Slot { s32 used; Obj* obj; };
struct R4 { s32 v; R4(const R4& o) : v(o.v) {} };
struct O {
    char p0[0x520]; CVector_KEEPER u520;
    char p1[0xC04 - 0x530]; s32 uC04[6]; s32 uC1C; s32 uC20;
    char p2[0xD70 - 0xC24]; CVector_KEEPER uD70;
    char p3[0xDB0 - 0xD80]; u8 uDB0[4];
    char p4[0x1110 - 0xDB4]; s32 u1110; s32 u1114; s32 u1118; f32 f111C; f32 f1120; s32 u1124; Slot slots[9];
    char p5[0x1190 - 0x1170]; CVector_KEEPER u1190;
    char p6[0x11F0 - 0x11A0]; s32 u11F0;
};
extern "C" s32 func_00680488();
extern "C" M40 func_001FA2C0(s32);
extern "C" CVector_KEEPER func_00984C10(const M40&, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_001F93C0(const CVector_KEEPER&);
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" void func_001F94D0(CVector_KEEPER*, f32);
extern "C" CVector_KEEPER func_00985F60(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_00984C20(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" s32 func_002F37E0(void*);
extern "C" s32 func_001ECFA0(char*);
extern "C" R4 func_00201E80(s32);
extern "C" s32 func_00201E90(R4*, CVector_KEEPER*, CVector_KEEPER*, CVector_KEEPER*, CVector_KEEPER*, s32);
extern "C" R4 func_002F3800(void*, s32);
extern "C" char* D_00872F48;
extern "C" s32 D_00872FAC;
static inline Slot* alloc(O* s) {
    for (u32 i = 0; i < 9; i++) {
        Slot* p = &s->slots[i];
        if (p->used == 0) {
            p->used = 1;
            return p;
        }
    }
    return 0;
}
extern "C" void func_0098A5D0(O* s, f32 dt) {
    s32 ok;
    if (s->u1110 != 0) {
        f32 t = s->f1120 + dt;
        s->f1120 = t;
        if (t >= s->f111C) {
            CC_0099AF40 prm;
            prm.f0C = s->uC20;
            prm.f08 = s->uC1C;
            prm.f00 = (f32)s->uC04[s->u11F0];
            if (s->u1124 == 0) {
                f32 a = (f32)(func_00680488() % 360);
                f32 sc = (f32)(func_00680488() % 4);
                M40 m = func_001FA2C0((s32)(182.04443f * a));
                CVector_KEEPER d = func_00984C10(m, s->uD70);
                func_00984890(&d, func_001F93C0(d));
                func_001F94D0(&d, sc);
                func_00984890(&prm.v10, func_00985F60(s->u1190, d));
            } else {
                f32 a = (f32)(func_00680488() % 360) - 180.0f;
                f32 sc = (f32)(func_00680488() % 15 + 5);
                M40 m = func_001FA2C0((s32)(182.04443f * (a / 2.0f)));
                CVector_KEEPER d = func_00984C10(m, s->uD70);
                func_00984890(&d, func_001F93C0(d));
                func_001F94D0(&d, sc);
                func_00984890(&prm.v10, func_00985F60(s->u520, d));
            }
            func_00984890(&prm.v20, func_00984C20(s->u1190, prm.v10));
            prm.f04 = func_002F37E0(s->uDB0);
            ok = 1;
            {
                R4 x = func_00201E80(func_001ECFA0(D_00872F48));
                CVector_KEEPER c1;
                CVector_KEEPER c2;
                CVector_KEEPER c3;
                CVector_KEEPER c4;
                func_00984890(&c3, prm.v10);
                c3.y = c3.y + 1.0f;
                func_00984890(&c4, CVector_KEEPER(prm.v10.x, prm.v10.y - 100.0f, prm.v10.z));
                if (func_00201E90(&x, &c1, &c2, &c3, &c4, D_00872FAC)) func_00984890(&prm.v10, c1);
                else ok = 0;
            }
            if (ok) {
                Slot* p = alloc(s);
                if (p) {
                    p->obj = (Obj*)new CC_0099B180(prm);
                    func_002F3800(s->uDB0, 0);
                    if (s->u1124 == 0) {
                        s32 n = s->u1114 + 1;
                        s->u1114 = n;
                        if (n >= s->u1118) s->u1110 = 0;
                    }
                }
            }
            s->f1120 = 0.0f;
        }
    }
    for (u32 i = 0; i < 9; i++) {
        Slot* p = &s->slots[i];
        if (p->used != 0 && p->obj->u634 == 0) {
            p->used = 0;
            p->obj->u4 |= 1;
        }
    }
}
