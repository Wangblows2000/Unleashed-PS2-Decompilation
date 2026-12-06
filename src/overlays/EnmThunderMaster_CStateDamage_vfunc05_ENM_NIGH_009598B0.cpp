#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct P594_009598B0 { char pad0[0x110]; f32 f110; };
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
class UnkVirt_009598B0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct Owner_009598B0 : public UnkVirt_009598B0 {
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char pad530[0x594 - 0x530];
    P594_009598B0* p594;
    char pad598[0x9EC - 0x598];
    f32 f9EC;
    char pad9F0[0xA54 - 0x9F0];
    s32 iA54;
    char padA58[0xA68 - 0xA58];
    f32 fA68;
    f32 fA6C;
    char padA70[0xCB0 - 0xA70];
    CVector_ENM_NIGH vCB0;
    CVector_ENM_NIGH vCC0;
    CVector_ENM_NIGH vCD0;
    char padCE0[0xD10 - 0xCE0];
    CVector_ENM_NIGH vD10;
    char padD20[0xD34 - 0xD20];
    s32 iD34;
    char padD38[0xD50 - 0xD38];
    f32 fD50;
    f32 fD54;
    char padD58[0xD74 - 0xD58];
    s32 iD74;
    s32 iD78;
    s32 iD7C;
    char padD80[0xD8C - 0xD80];
    s32 iD8C;
    char padD90[0xD9C - 0xD90];
    s32 iD9C;
    s32 iDA0;
};
struct T_009598B0 {
    char pad0[0x5C];
    f32 f5C;
    f32 f60;
    s32 state;
    s32 i68;
    s32 i6C;
    s32 i70;
    char pad74[0x80 - 0x74];
    CVector_ENM_NIGH v80;
};
extern "C" {
extern f32 D_0087006C;
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839E0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 h);
void func_002AFA30(void* m, s32 h, Mtx* mtx);
void func_002AFC50(void* m, s32 h);
void func_001F9D70(Mtx* m, const CVector_ENM_NIGH& v);
CVector_ENM_NIGH func_001F9D00(const Mtx& m);
CVector_ENM_NIGH func_001F9CF0(const Mtx& m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern char D_00980648[];
extern char D_00980650[];
extern char D_00980658[];
extern char D_00980678[];
extern char D_00980698[];
extern char D_009806A0[];
Owner_009598B0* func_00164070();
f32* func_00164090(T_009598B0* s);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
f32 func_001F93B0(const CVector_ENM_NIGH& v);
f32 func_001F93A0(const CVector_ENM_NIGH& v);
void Vec3_Normalize(CVector_ENM_NIGH& v);
f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
f32 func_0039C0D0(P594_009598B0* p);
void func_0039C070(P594_009598B0* p, f32 f);
s32 func_00922910(Owner_009598B0* o);
s32 func_00278A50(Owner_009598B0* o);
s32 func_009229F0(Owner_009598B0* o);
void func_00931600(Owner_009598B0* o, const char* n);
void func_00932160(Owner_009598B0* o, s32 a, s32 b, s32 c, s32 d, f32 f);
void func_00922D30(Owner_009598B0* o, s32 id, s32 f, s32 h);
char* func_002EF490();
s32 func_00921960(Owner_009598B0* o, CVector_ENM_NIGH* v, f32 f);
s32 func_00922850(Owner_009598B0* o, f32 f);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839E0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
inline bool Far_009598B0(Owner_009598B0* o) { f32 r = func_0039C0D0(o->p594); return o->p594->f110 > r - 10.0f; }
extern "C" void EnmThunderMaster_CStateDamage_vfunc05_ENM_NIGH(T_009598B0* s) {
    Owner_009598B0* o = func_00164070();
    f32 dt = D_0087006C * *func_00164090(s);
    if (o->iD78) {
        o->vCD0.x *= 0.9f;
        o->vCD0.z *= 0.9f;
    }
    s32 st = s->state;
    if (st == 0) {
        switch (o->iA54) {
        case 0:
            if (s->i70) {
                s->f5C += dt;
                CVector_ENM_NIGH d = func_008D2A00(o->v520, s->v80);
                d.y = 0.0f;
                f32 r = o->fA68;
                if (s->f5C > 1.0f || func_001F93B0(d) >= r * r) s->i70 = 0;
            }
            if (s->i70) {
                CVector_ENM_NIGH w(o->vCD0);
                w.y = 0.0f;
                Vec3_Normalize(w);
                o->vCD0.x = w.x * o->fA6C;
                o->vCD0.z = w.z * o->fA6C;
            } else if (Far_009598B0(o) || func_00922910(o)) {
                s->state = 100;
            }
            break;
        case 1: {
            CVector_ENM_NIGH v(o->vCD0);
            v.y = 0.0f;
            f32 len = func_001F93A0(v);
            s->f5C += dt;
            if (s->i68 == 0) {
                if (s->f5C > 0.4f && len >= 10.0f && func_00278A50(o) && func_009229F0(o)) s->i68 = 1;
            }
            if (s->f5C > 1.5f) {
                if (func_00278A50(o)) {
                    if (o->iD9C) {
                        o->iDA0 = 0;
                        o->iD34 = 2;
                        func_00931600(o, D_00980678);
                        break;
                    }
                } else {
                    o->iD8C = 1;
                    func_00931600(o, D_00980698);
                    break;
                }
            }
            if (o->iD78) {
                func_00922D30(o, 0x81CAE, 0, -1);
                if (func_001F96E0(o->vD10, o->vCB0) > 0.0f) {
                    func_00932160(o, 0x11, 0, 1, 0, 1.0f);
                } else {
                    func_00932160(o, 0x13, 0, 1, 0, 1.0f);
                }
                func_0039C070(o->p594, 15.0f);
                s->f5C = 0.0f;
                s->state = 1;
            }
            break;
        }
        case 2:
            if (o->vCD0.y < 0.0f || o->iD78) {
                func_00932160(o, 0, 0, 1, 0, 1.0f);
                s->state = 10;
            }
            break;
        case 3:
            if (Far_009598B0(o)) {
                func_00931600(o, D_009806A0);
                return;
            }
            break;
        case 5: {
            o->vCD0.x *= 0.9f;
            o->vCD0.z *= 0.9f;
            s->f5C += dt;
            Mtx m(o->v24());
            func_001F9D70(&m, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CF0(m), 1.0f)));
            func_002AFA30(GetMgr(), s->i6C, &m);
            if (s->f5C > 2.0f) {
                if (func_002AF860(GetMgr(), s->i6C)) func_002AFC50(GetMgr(), s->i6C);
                o->iD74 = 1;
                func_00932160(o, 0, 0, 1, 0, 1.0f);
                s->f60 = 20.0f;
                s->state = 11;
            }
            break;
        }
        case 4:
        default:
            s->state = 10;
            break;
        }
    } else if (st == 1) {
        if (func_00922910(o)) {
            if (func_00278A50(o)) {
                func_00932160(o, 0x14, 1, 0, 0, 0.2f);
                s->state = 2;
                return;
            }
            func_00931600(o, D_00980698);
            return;
        }
    } else if (st == 2) {
        s->f5C += dt;
        if (s->f5C > 1.0f) {
            func_00932160(o, 0x27, 0, 0, 0, 0.2f);
            s->state = 3;
            return;
        }
    } else if (st == 3) {
        if (Far_009598B0(o)) s->state = 100;
    } else if (st == 10) {
        if (func_00922910(o)) {
            func_00932160(o, 1, 1, 1, 0, 1.0f);
            s->state = 11;
        }
    } else if (st == 11) {
        s->f5C += dt;
        if (s->f5C > 0.4f) {
            if (func_00278A50(o)) {
                if (o->iD9C) {
                    o->iDA0 = 0;
                    o->iD34 = 2;
                    func_00931600(o, D_00980678);
                    return;
                }
            } else {
                o->iD8C = 1;
                func_00931600(o, D_00980698);
                return;
            }
        }
        if (o->iD78) {
            if (o->iA54 == 4) {
                func_00922D30(o, 0xA1CAE, 0, -1);
            } else {
                func_00922D30(o, 0x81CAE, 0, -1);
            }
            func_00932160(o, 0x13, 0, 1, 0, 1.0f);
            func_0039C070(o->p594, s->f60);
            s->state = 1;
        }
    } else if (st == 100) {
        if (func_00921960(o, &o->vCC0, *(f32*)(func_002EF490() + 0x20)) == 1) {
            func_00931600(o, D_00980658);
            return;
        }
        if (func_00922850(o, o->f9EC)) {
            func_00931600(o, D_00980650);
            return;
        }
        func_00931600(o, D_00980648);
        return;
    }
    if (o->iD7C && !o->iD78) o->fD50 = 30.0f;
    if (o->fD54 > 0.0f) {
        o->fD54 = o->fD54 * 1.5f;
        if (o->fD54 > *(f32*)(func_002EF490() + 0x44)) o->fD54 = *(f32*)(func_002EF490() + 0x44);
    }
}
