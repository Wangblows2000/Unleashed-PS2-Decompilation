#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F8AC0(void* q, const CVector_ENM_NIGH* axis, s32 ang);
struct Q {
    f32 v[4];
    Q() {}
    Q(const CVector_ENM_NIGH& axis, s32 ang) { func_001F8AC0(this, &axis, ang); }
};
struct O {
    char pad0[0xD0];
    s32 iD0;
    char padD4[0x520 - 0xD4];
    CVector_ENM_NIGH v520;
    char pad530[0x594 - 0x530];
    void* p594;
    char pad598[0xA10 - 0x598];
    u8 bA10;
    char padA11[0xA1A - 0xA11];
    u8 bA1A;
    char padA1B;
    u8 bA1C;
    u8 bA1D;
    char padA1E[0xA21 - 0xA1E];
    u8 bA21;
    u8 bA22;
    char padA23[0xA38 - 0xA23];
    s32 iA38;
    s32 iA3C;
    char padA40[0xA54 - 0xA40];
    f32 fA54;
    char padA58[0xCC0 - 0xA58];
    f32 fCC0;
    f32 fCC4;
    f32 fCC8;
    char padCCC[0xDD4 - 0xCCC];
    s32 iDD4;
};
struct S {
    char pad0[4];
    f32 f4;
};
extern "C" {
extern u16 D_0087F838[];
s32 func_00278A50(O* o);
void func_00278B40(O* o, const CVector_ENM_NIGH& v);
void func_00278BB0(O* o, const Q& q);
void func_00278190(O* o);
s32 func_0039CC40(void* p);
s32 func_008D2A10(O* o);
void func_008D4910(O* o, s32 a);
void func_008D1D70(O* o, s32 a, s32 b);
void func_008D1ED0(O* o, s32 a, s32 b, f32 f, f32 g);
void func_008DC400(S* s, O* o, s32 k);
void func_008D4CB0(O* o);
void func_008D4DF0(O* o);
f32 func_0067B4B8(f32 y, f32 x);
f32 Vec3_Normalize(CVector_ENM_NIGH& v);
}
extern "C" CVector_ENM_NIGH func_00214E20(s32 a);
extern "C" Q func_00214EA0(s32 a);
extern "C" CVector_ENM_NIGH func_00215030(s32 a);
extern "C" Q func_001F8970();
extern "C" CVector_ENM_NIGH func_008D2AF0(O* o);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void CStateReleased_vfunc01_ENM_NIGH(S* s, O* o) {
    CVector_ENM_NIGH v;
    s32 flag = 0;
    if (o->bA1C == 0) {
        func_00278B40(o, func_00214E20(o->iD0));
        func_00278BB0(o, func_00214EA0(o->iD0));
    }
    if ((u8)func_00278A50(o) == 0) {
        switch (func_0039CC40(o->p594)) {
        case 0xD:
            if (func_008D2A10(o)) {
                func_008D4910(o, 0xF);
                return;
            }
        }
    }
    s32 st = o->iA38;
    if (st == 0) {
        CVector_ENM_NIGH w = func_00215030(o->iD0);
        Vec3_Normalize(w);
        if (w.y < -0.9f) {
            s->f4 += o->fA54;
            if (s->f4 > 0.5f) o->iA38 = 1;
        } else {
            s->f4 = 0.0f;
        }
        if (func_008D2A10(o)) func_008D1D70(o, 0xE, 0);
    } else if (st == 1) {
        s->f4 += o->fA54;
        if (s->f4 > 5.0f) {
            func_00278190(o);
            flag = 1;
            o->bA1C = 1;
            Q q = func_001F8970();
            func_00278BB0(o, q);
        }
    } else if (st == 5) {
        f32 k = 0.0f;
        s->f4 += o->fA54;
        if (o->bA10 != 0) {
            o->fCC0 *= 0.6f;
            o->fCC8 *= 0.6f;
            k = 0.2f;
        } else if (s->f4 > 3.0f) {
            k = 0.1f;
        }
        if (k > 0.0f) {
            s32 t = o->iDD4;
            if (t == 4 || t == 6) {
                o->iA3C = (s32)(10430.378f * func_0067B4B8(-o->fCC8, o->fCC0)) - 0x4000;
                Q q(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f), o->iA3C);
                func_00278BB0(o, q);
                func_008D1ED0(o, 0xC, 1, 1.0f, 0.2f);
                o->bA22 = 1;
                func_008D4910(o, 9);
                return;
            }
            if (t == 3) {
                func_008DC400(s, o, 0x8000);
                func_008D1ED0(o, 0x10, 1, 1.0f, 0.2f);
                o->bA22 = 1;
                func_008D4910(o, 9);
                return;
            }
            if (func_0039CC40(o->p594) != 0xE) {
                func_008DC400(s, o, 0);
                func_008D1ED0(o, 0xE, 1, 1.0f, 0.2f);
            }
            if (s->f4 > 2.0f && o->bA10 == 1) {
                if ((u8)func_00278A50(o) == 0) {
                    func_008D4910(o, 0xF);
                    return;
                }
                func_008D1D70(o, 0x21, 0);
                o->iA38 = 6;
            }
        } else {
            o->bA21 = 1;
        }
    } else if (st == 6) {
        if (func_008D2A10(o)) flag = 1;
    } else if (st == 100) {
        CVector_ENM_NIGH a = func_008D2AF0(o);
        CVector_ENM_NIGH d = func_008D2A00(o->v520, a);
        s32 ang = (s32)(10430.378f * func_0067B4B8(-d.z, d.x)) - 0x4000;
        Q q(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f), ang);
        func_00278BB0(o, q);
        o->iA3C = ang;
        o->bA1A = 0;
        CVector_ENM_NIGH p(o->v520);
        func_00278B40(o, p);
        func_008D1ED0(o, 0x13, 1, 1.0f, 0.2f);
        o->bA1C = 1;
        o->iA38 = 10;
    } else if (st == 10) {
        if (func_008D2A10(o)) flag = 1;
    } else if (st == 0xF) {
        CVector_ENM_NIGH a = func_008D2AF0(o);
        CVector_ENM_NIGH d = func_008D2A00(a, o->v520);
        s32 ang = (s32)(10430.378f * func_0067B4B8(-d.z, d.x)) - 0x4000;
        Q q(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f), ang);
        func_00278BB0(o, q);
        o->iA3C = ang;
        o->bA1A = 0;
        func_008D1ED0(o, 0xE, 1, 1.0f, 0.2f);
        o->bA1C = 1;
        o->iA38 = 0x10;
    } else if (st == 0x10) {
        s->f4 += o->fA54;
        if (s->f4 > 1.0f) {
            o->bA22 = 1;
            func_008D4910(o, 9);
            o->fCC0 = 0.0f;
            o->fCC8 = 0.0f;
            return;
        }
    } else if (st == 0x14) {
        s->f4 += o->fA54;
        if (s->f4 > 1.0f) {
            o->bA22 = 1;
            func_008D4910(o, 9);
            o->fCC0 = 0.0f;
            o->fCC8 = 0.0f;
            return;
        }
    }
    if (o->bA1D) func_008D4CB0(o);
    if (s->f4 > 0.3f) func_008D4DF0(o);
    if (flag) {
        if (func_00278A50(o)) {
            if (D_0087F838[0] == 0x14) {
                func_008DC400(s, o, 0);
                func_008D1ED0(o, 0x2A, 1, 1.0f, 0.2f);
                func_008D4910(o, 10);
            } else {
                func_008DC400(s, o, 0);
                func_008D1ED0(o, 0x2A, 1, 1.0f, 0.2f);
                func_008D4910(o, 6);
            }
        } else {
            func_008D4910(o, 0xF);
        }
    }
}
