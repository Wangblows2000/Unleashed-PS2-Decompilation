#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER() { func_001F94C0(this); }
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
extern "C" void func_001FA490(void*, const void*);
struct M40 { u8 b[0x40]; M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; } };
struct E8 { s32 a; s32 b; };
struct P { s32 u0; };
struct E90 { u8 b[0x90]; };
class V594 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(f32);
};
class M594 : public V594 { public: char pad[0x10C]; f32 f110; };
class VS {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(f32);
};
struct O {
    char p0[0x4D0]; M40 u4D0; char p0a[0x10]; CVector_KEEPER u520; u8 u530[0x10];
    char p1[0x594 - 0x540]; M594* u594;
    char p2[0xA10 - 0x598]; u8 uA10[0x10];
    char p3[0xD04 - 0xA20]; s32 uD04; s32 pD08; s32 uD0C;
    char p4[0xD24 - 0xD10]; f32 fD24;
    char p5[0xD40 - 0xD28]; CVector_KEEPER uD40; CVector_KEEPER uD50;
    char p6[0xDC0 - 0xD60]; E90 uDC0[1];
    char p7[0x1000 - 0xE50]; M40 u1000; char p8[0x1048 - 0x1040]; s32 u1048;
    char p9[0x1180 - 0x104C]; CVector_KEEPER u1180; CVector_KEEPER u1190; s32 u11A0; f32 f11A4; s32 u11A8;
    char pa[0x1220 - 0x11AC]; f32 f1220; s32 u1224; char pb[0x1230 - 0x1228]; s32 u1230;
    char pc[0x123C - 0x1234]; s32 u123C; char pd[0x1244 - 0x1240]; f32 f1244; char pe[0x124C - 0x1248]; P* u124C;
    char pf[0x12FC - 0x1250]; VS* u12FC;
    char pg[0x1440 - 0x1300]; VS* u1440;
};
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" const CVector_KEEPER D_007C2DD0;
extern "C" char* D_00872F48;
extern "C" f32 D_008709B4;
extern "C" void func_0098FE20(O*);
extern "C" void func_00993B90(O*, f32);
extern "C" s32 func_0039CC10(void*);
extern "C" E8 D_0099DB54[];
extern "C" E8 D_0099DB50[];
extern "C" s32 D_0099DD20[];
extern "C" CVector_KEEPER func_0098CBE0(void*);
extern "C" CVector_KEEPER func_001FA620(void*, const CVector_KEEPER&);
extern "C" void func_009846C0(O*, f32);
extern "C" void func_00279180(O*);
extern "C" void func_001FA0A0(void*);
extern "C" M40 func_001F8A30(void*);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_0029BE40(void*, s32, f32);
extern "C" s32 func_0039CCB0(void*, s32, void*, void*);
extern "C" void func_0023B040(O*, s32, void*);
extern "C" void func_002F7670(void*, void*, void*, O*);
extern "C" CVector_KEEPER func_001F9D00(void*);
extern "C" void func_009853F0(O*);
extern "C" void func_009862B0(O*);
extern "C" void func_0098A5D0(O*, f32);
static inline void timers(O* s, f32 dt) {
    if (s->u1224 == 0) {
        if (s->f1244 > 0.0f) {
            f32 t = s->f1244 - dt;
            s->f1244 = t;
            if (t < 0.0f) s->f1244 = 0.0f;
        }
    }
    if (s->f1220 > 0.0f) {
        f32 t = s->f1220 - dt;
        s->f1220 = t;
        if (t < 0.0f) {
            s->f1220 = 0.0f;
            func_00984890(&s->uD50, D_007C2DD0);
        }
    }
    s->uD04 = (s32)((f32)s->uD04 + dt);
    func_00984890(&s->u1180, s->u1190);
    func_00984890(&s->u1190, *(CVector_KEEPER*)(D_00872F48 + 0xD0));
}
static inline void mat(O* s) {
    s32 a = s->u124C->u0;
    M40 mm;
    if (s->u594 == 0 || func_0039CCB0(s->u594, a, &mm, &s->u4D0) == 0) {
        mm = s->u4D0;
    }
    func_0023B040(s, s->u1230, &mm);
}
extern "C" void func_0098C7A0(O* s, f32 dt) {
    timers(s, dt);
    func_00984890(&s->uD40, s->uD50);
    func_0098FE20(s);
    func_00993B90(s, dt);
    f32 h = 0.5f * dt;
    s->u594->v13(h * s->f11A4);
    if (s->u12FC != 0 && s->u123C != 0) {
        s->u12FC->v11(h);
        s->u1440->v11(h);
    } else {
        if (func_0039CC10(s->u594)) {
            if (s->f1220 == 0.0f && D_0099DB54[s->u11A0].a != 0 && s->u11A8 != 0) {
                f32 k = dt / 60.0f;
                CVector_KEEPER v = func_0098CBE0((char*)s->u594 + 0x20);
                CVector_KEEPER w(v.x / k, v.z / k, -v.y / k);
                CVector_KEEPER u;
                func_00984890(&u, func_001FA620(&s->u4D0, w));
                s->uD50.x = u.x;
                s->uD50.z = u.z;
            }
        }
        if (s->uD0C != 0) {
            s->uD50.y = s->fD24 * D_008709B4;
        } else {
            s->uD50.y = s->uD50.y + s->fD24 * D_008709B4;
        }
        func_009846C0(s, dt);
    }
    func_00279180(s);
    func_001FA0A0(&s->u1000);
    s->u1000 = func_001F8A30(s->u530);
    func_001FA090(&s->u1000, 2.5f, 2.5f, 2.5f);
    func_001F9D70(&s->u1000, &s->u520);
    if (s->u594 != 0) {
        func_0029BE40(s->uA10, D_0099DB50[s->u11A0].a, s->u594->f110);
    }
    mat(s);
    s32 i = s->u1048;
    if (i != -1) {
        s32 k = D_0099DD20[i];
        if (k >= 0) func_002F7670(&s->uDC0[k], s->u594, &s->u1000, s);
    }
    func_001F9D00(&s->u4D0);
    func_009853F0(s);
    func_009862B0(s);
    func_0098A5D0(s, dt);
}
