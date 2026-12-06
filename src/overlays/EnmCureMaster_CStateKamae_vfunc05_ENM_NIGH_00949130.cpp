/* t73: ENM_NIGH 0x00949130, 1824 bytes. Per-frame state machine of a night enemy chase/turn action: approaches the
 * target, chooses a turn side, and starts turn/attack motions. Field roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CC_001FA490 {
    u32 m[16];
    CC_001FA490(const void* src);
    CC_001FA490() {}
};
class Owner_00949130 {
public:
    char pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char pad530[0xCB0 - 0x530];
    CVector_ENM_NIGH vCB0;
    char padCC0[0xCD0 - 0xCC0];
    CVector_ENM_NIGH vCD0;
    char padCE0[0xD34 - 0xCE0];
    s32 iD34;
    char padD38[0xD58 - 0xD38];
    f32 fD58;
    s32 iD5C;
    char padD60[0xD9C - 0xD60];
    s32 iD9C;
    s32 iDA0;
};
struct T_00949130 {
    char pad0[0x5C];
    s32 state;
    char pad60[0x4];
    f32 f64;
    char pad68[0x4];
    s32 i6C;
};
extern "C" {
extern f32 D_0087006C;
extern char D_0097F650[];
extern char D_0097F660[];
extern char D_0097F668[];
Owner_00949130* func_00164070();
f32* func_00164090(T_00949130* s);
s32 func_002F9570();
void func_0091CB80(Owner_00949130* o, const char* n);
CVector_ENM_NIGH func_00922820(Owner_00949130* o);
char* func_002EF9B0();
s32 func_00921960(Owner_00949130* o, CVector_ENM_NIGH* v, f32 f);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
s32 func_00279020(Owner_00949130* o, const CVector_ENM_NIGH& v);
s32 func_00921890(Owner_00949130* o, s32 a, s32 b, s32 c);
void func_009218E0(Owner_00949130* o);
void func_00921750(Owner_00949130* o, CVector_ENM_NIGH* v, s32 a, f32 f);
void func_0091D790(Owner_00949130* o, s32 a, s32 b, s32 c, s32 d, f32 f);
s32 func_00922910(Owner_00949130* o);
CC_001FA490 func_00922840(Owner_00949130* o);
CVector_ENM_NIGH func_001F9C80(const CC_001FA490& m);
f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
double func_00688688(f32 f);
s32 func_00539590(double a, double b);
s32 func_005395E0(double a, double b);
CVector_ENM_NIGH func_008DB220(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
f32 func_001F94F0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
s32 func_009222D0(Owner_00949130* o, const CC_001FA490& m, s32 a, s32 b, f32 f);
CC_001FA490 func_001FA490(const void* src);
CVector_ENM_NIGH func_001F9C90(const void* m);
CVector_ENM_NIGH func_001F9CA0(const void* m);
CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH& d, const CVector_ENM_NIGH& s);
void Vec3_Normalize(CVector_ENM_NIGH& v);
void func_001F94D0(CVector_ENM_NIGH& v, f32 f);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
CVector_ENM_NIGH func_008D29C0(const CVector_ENM_NIGH& v);
}
extern "C" void EnmCureMaster_CStateKamae_vfunc05_ENM_NIGH(T_00949130* s) {
    Owner_00949130* o = func_00164070();
    if (func_002F9570()) {
        func_0091CB80(o, D_0097F650);
        return;
    }
    f32 dt = D_0087006C * *func_00164090(s);
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH t = func_00922820(o);
    CVector_ENM_NIGH p(o->v520);
    s->f64 += dt;
    if (s->f64 > o->fD58) {
        if (func_00921960(o, &t, *(f32*)(func_002EF9B0() + 0x18)) == 1) {
            s->state = 0;
        } else {
            func_0091CB80(o, D_0097F660);
            return;
        }
    }
    s32 r = func_00279020(o, func_008D2A00(t, p));
    o->iD5C += func_00921890(o, o->iD5C, r, (s32)*(f32*)(func_002EF9B0() + 0x14));
    func_009218E0(o);
    switch (s->state) {
    case 0:
        func_00921750(o, &t, (s32)*(f32*)(func_002EF9B0() + 0x14), *(f32*)(func_002EF9B0() + 0xC));
        if (!func_00921960(o, &t, *(f32*)(func_002EF9B0() + 0x18))) {
            func_0091D790(o, 0x1C, 1, 0, 0, 0.2f);
            s->state = 1;
        }
        break;
    case 1:
        o->vCD0.x *= 0.92f;
        o->vCD0.z *= 0.92f;
        if (func_00921960(o, &t, *(f32*)(func_002EF9B0() + 0x1C)) == 1) {
            func_0091D790(o, 0x1E, 1, 0, 0, 0.2f);
            s->state = 0;
            return;
        }
        if (!func_00921960(o, &t, *(f32*)(func_002EF9B0() + 0x18) - 1.0f)) {
            func_0091D790(o, 0x1D, 1, 0, 0, 0.2f);
            s->state = 0x14;
            return;
        }
        if (func_00922910(o)) {
            CVector_ENM_NIGH f = func_001F9C80(func_00922840(o));
            if (func_00539590(func_00688688(func_001F96E0(o->vCB0, f)), -0.3)) {
                CVector_ENM_NIGH c = func_008DB220(o->vCB0, f);
                if (c.y < 0.0f) {
                    s->i6C = 1;
                } else {
                    s->i6C = 0;
                }
                f32 dist = func_001F94F0(t, p);
                if (!func_009222D0(o, func_001FA490(o->v24()), s->i6C, 1, dist)) {
                    s->i6C = !s->i6C;
                    if (!func_009222D0(o, func_001FA490(o->v24()), s->i6C, 1, dist) && o->iD9C) {
                        o->iDA0 = 0;
                        o->iD34 = 2;
                        func_0091CB80(o, D_0097F668);
                        return;
                    }
                }
                if (s->i6C) {
                    func_0091D790(o, 0x1F, 1, 0, 0, 0.2f);
                } else {
                    func_0091D790(o, 0x20, 1, 0, 0, 0.2f);
                }
                s->state = 2;
                return;
            }
        }
        break;
    case 2: {
        CVector_ENM_NIGH d = func_008D2A00(t, p);
        CVector_ENM_NIGH e;
        if (s->i6C) {
            func_008D0250(e, func_001F9C90(o->v24()));
        } else {
            func_008D0250(e, func_001F9CA0(o->v24()));
        }
        Vec3_Normalize(e);
        func_001F94D0(e, 5.0f);
        func_008D0250(d, func_008D1D10(d, e));
        Vec3_Normalize(d);
        f32 sp = *(f32*)(func_002EF9B0() + 0xC);
        o->vCD0.x = d.x * sp;
        o->vCD0.z = d.z * sp;
        if (func_00922910(o)) {
            CVector_ENM_NIGH f = func_001F9C80(func_00922840(o));
            if (func_005395E0(func_00688688(func_001F96E0(o->vCB0, f)), 0.2)) {
                func_0091D790(o, 0x1C, 1, 0, 0, 0.2f);
                s->state = 1;
            }
        }
        break;
    }
    case 0x14: {
        CVector_ENM_NIGH n = func_008D29C0(o->vCB0);
        o->vCD0.x = n.x * *(f32*)(func_002EF9B0() + 0x10);
        o->vCD0.z = n.z * *(f32*)(func_002EF9B0() + 0x10);
        if (func_00921960(o, &t, *(f32*)(func_002EF9B0() + 0x18)) == 1) {
            func_0091D790(o, 0x1C, 1, 0, 0, 0.2f);
            s->state = 1;
        }
        break;
    }
    }
}
