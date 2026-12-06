#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001FA490(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER() { func_001F94C0(this); }
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
typedef CVector_KEEPER V;
struct M40 {
    u8 b[0x40];
    M40() {}
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
struct R4 { s32 v; R4(const R4& o) : v(o.v) {} };
struct P { u8 p[0x10]; s32 u10; };
struct O {
    char p0[0x4D0]; M40 u4D0; V u510; V u520;
    char p1[0x594 - 0x530]; void* u594;
    char p2[0xCE8 - 0x598]; s32 uCE8; s32 uCEC; s32 uCF0; s32 uCF4;
    char p3[0xD70 - 0xCF8]; V uD70;
    char p4[0x1190 - 0xD80]; V u1190;
    char p5[0x123C - 0x11A0]; s32 u123C; s32 p1240; s32 p1244; s32 p1248; P* u124C;
    V u1250; V u1260;
    char p6[0x1280 - 0x1270]; f32 f1280; s32 u1284; s32 u1288;
};
extern "C" CVector_KEEPER func_00984890(void*, const V&);
extern "C" s32 func_0039CCB0(void*, s32, void*, void*);
extern "C" V func_001F9D00(const M40&);
extern "C" f32 func_001F94F0(const V*, const V*);
extern "C" s32 func_009852C0(O*);
extern "C" V func_00984C20(const V&, const V&);
extern "C" V func_001F93C0(const V&);
extern "C" void func_001F94D0(V*, f32);
extern "C" s32 func_001ECFA0(char*);
extern "C" R4 func_00201E80(s32);
extern "C" s32 func_00201E90(R4*, V*, V*, V*, V*, s32);
extern "C" char* D_00872F48;
extern "C" s32 D_00872FAC;
extern "C" void Vec3_Normalize(V*);
extern "C" V func_00985F60(const V&, const V&);
extern "C" V func_00985F50(const V&, f32);
extern "C" V func_009849B0(O*);
extern "C" V func_009848E0(O*);
extern "C" void func_00298CE0(s32, s32, V*, V*, V*, f32);
static inline u8 hit(V* a, V* b, V* c, V* d) {
    R4 x = func_00201E80(func_001ECFA0(D_00872F48));
    return func_00201E90(&x, a, b, c, d, D_00872FAC);
}
extern "C" void func_009853F0(O* s) {
    f32 spd = 0.01f;
    M40 m;
    V c0;
    V c1;
    V c2;
    V c3;
    V c4;
    V c5;
    V c6;
    func_00984890(&c2, V(0.0f, 1.0f, 0.0f));
    s32 a = s->u124C->u10;
    if (s->u594 == 0 || func_0039CCB0(s->u594, a, &m, &s->u4D0) == 0) {
        m = s->u4D0;
    }
    V p = func_001F9D00(m);
    V q1(s->u1190.x, 0.0f, s->u1190.z);
    V q2(p.x, 0.0f, p.z);
    func_001F94F0(&q1, &q2);
    s32 mode = func_009852C0(s);
    s->u1288 = 1;
    switch (mode) {
    case 0:
    case 4: {
        func_00984890(&c5, func_00984C20(p, s->u1190));
        c5.y = 0.0f;
        func_00984890(&c5, func_001F93C0(c5));
        func_001F94D0(&c5, 5.0f);
        func_00984890(&c4, V(p.x, s->u520.y + 1.5f, p.z));
        V r1(s->u1190.x - c5.x, s->u1190.y + c5.y + 1.5f, s->u1190.z - c5.z);
        V r2;
        V r3;
        if (mode == 4 && hit(&r2, &r3, &c4, &r1)) {
            func_00984890(&c1, V(r2.x, r2.y + 6.0f, r2.z));
            V d = func_00984C20(s->u520, s->u1190);
            Vec3_Normalize(&d);
            func_00984890(&c4, func_00985F60(s->u1190, d));
        } else {
            func_00984890(&c1, V(s->u1190.x - c5.x, s->u1190.y + c5.y + 1.5f, s->u1190.z - c5.z));
        }
        func_00984890(&c0, func_00985F60(s->u1260, func_00985F50(func_00984C20(c1, s->u1260), 0.5f)));
        func_00984890(&c3, func_00985F60(s->u1250, func_00985F50(func_00984C20(c4, s->u1250), 0.7f)));
        break;
    }
    case 3: {
        V a3 = func_009849B0(s);
        V b3 = func_009848E0(s);
        func_00984890(&c5, func_00984C20(b3, a3));
        func_00984890(&c5, func_001F93C0(c5));
        func_001F94D0(&c5, 10.0f);
        func_00984890(&c3, V(a3.x, a3.y, a3.z));
        func_00984890(&c0, V(a3.x + c5.x, a3.y + 3.0f, a3.z + c5.z));
        spd = 0.01f;
        break;
    }
    case 5: {
        V a5 = func_00984C20(p, s->u1190);
        func_001F94D0(&a5, 0.5f);
        V b5 = func_00984C20(p, a5);
        V e5 = func_009849B0(s);
        V d5 = func_009848E0(s);
        func_00984890(&c5, func_00984C20(d5, b5));
        Vec3_Normalize(&c5);
        func_001F94D0(&c5, 10.0f);
        func_00984890(&c4, V(b5.x, s->u520.y + 1.5f, b5.z));
        func_00984890(&c1, V(b5.x + c5.x, e5.y + 1.5f, b5.z + c5.z));
        func_00984890(&c0, func_00985F60(s->u1260, func_00985F50(func_00984C20(c1, s->u1260), 0.3f)));
        func_00984890(&c3, func_00985F60(s->u1250, func_00985F50(func_00984C20(c4, s->u1250), 0.7f)));
        break;
    }
    case 2:
        func_00984890(&c5, s->uD70);
        func_00984890(&c5, func_001F93C0(c5));
        func_001F94D0(&c5, 14.0f);
        func_00984890(&c3, V(s->u520.x, s->u520.y + 5.0f, s->u520.z));
        func_00984890(&c0, V(s->u520.x + c5.x, s->u520.y - 1.0f, s->u520.z + c5.z));
        break;
    case 1:
        break;
    }
    if (s->uCE8 != mode) {
        if (s->u1288 != 0) {
            s->u1284 = 1;
            s->f1280 = 0.0f;
        }
        s->uCEC = s->uCE8;
        s->uCE8 = mode;
    }
    if (s->u1284 != 0) {
        if (s->f1280 < 1.0f) {
            V d = func_00984C20(c0, s->u1260);
            func_001F94D0(&d, s->f1280);
            func_00984890(&s->u1260, func_00985F60(s->u1260, d));
            func_00984890(&d, func_00984C20(c3, s->u1250));
            func_001F94D0(&d, s->f1280);
            func_00984890(&s->u1250, func_00985F60(s->u1250, d));
            s->f1280 = s->f1280 + spd;
        } else {
            s->u1284 = 0;
            s->f1280 = 0.0f;
            func_00984890(&s->u1260, c0);
            func_00984890(&s->u1250, c3);
        }
    } else {
        func_00984890(&s->u1260, c0);
        func_00984890(&s->u1250, c3);
    }
    if (s->u123C != 0 || s->uCE8 == 0xFFE) return;
    func_00298CE0(s->uCF0, s->uCF4, &s->u1260, &c2, &s->u1250, -1.0f);
}
