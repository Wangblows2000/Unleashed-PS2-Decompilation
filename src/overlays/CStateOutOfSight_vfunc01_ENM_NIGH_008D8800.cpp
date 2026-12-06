#include "common.h"
extern "C" void func_00517E30(void* out, const void* in);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const void* in, bool) { func_00517E30(this, in); }
    virtual ~CVector_ENM_NIGH() {}
};
struct M40 { f32 m[16]; };
struct Q { f32 v[4]; Q(const Q& o); };
struct S { char pad0[4]; f32 t4; f32 t8; s32 flagC; char pos[0x10]; };
extern "C" {
extern u8 D_00880F30[];
CVector_ENM_NIGH func_008D2A00(const void* a, const void* b);
f32 func_001F93B0(CVector_ENM_NIGH* v);
s32 func_008D2A10(void* o);
void func_008D4910(void* o, s32 a);
CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
u8* func_002ED320();
void func_008D4090(void* o, CVector_ENM_NIGH* v, s32 a, f32 k);
Q func_00516E40(void* p);
M40 func_001F8A30(const Q& q);
CVector_ENM_NIGH func_008D0240(const M40& m, const void* v);
s32 func_008D2A30(void* o, CVector_ENM_NIGH* v);
s32 func_008D2D30(void* o, s32 a, s32 b, s32 c);
void func_008D2DD0(void* o);
void func_008D1AD0(void* o, s32 a);
void func_008D1D70(void* o, s32 a, s32 b);
void func_008D2A20(void* o);
s32 func_008D4AA0(void* o, f32 k);
s32 func_00680488();
}
extern "C" void CStateOutOfSight_vfunc01_ENM_NIGH(S* s, u8* o) {
    f32 k = 1.0f;
    s32 id = -1;
    CVector_ENM_NIGH d = func_008D2A00(o + 0xD00, o + 0x520);
    func_001F93B0(&d);
    switch (*(s32*)(o + 0xA38)) {
    case 0:
        k = -0.15f;
        if (func_008D2A10(o)) {
            id = 0x2A;
            *(s32*)(o + 0xA38) = 1;
        } else if (s->flagC != 0) {
            func_008D4910(o, 0xE);
            return;
        }
        *(f32*)(o + 0xCC0) *= 0.8f;
        *(f32*)(o + 0xCC0) *= 0.8f;
        break;
    case 1: {
        CVector_ENM_NIGH p(o + 0x99C, true);
        k = 0.1f;
        if (func_008D2A10(o)) {
            if (s->flagC != 0) {
                func_008D4910(o, 6);
                return;
            }
            CVector_ENM_NIGH e = func_008D2A00(&p, o + 0x520);
            if (func_001F93B0(&e) < 1.0f) {
                id = 0x13;
                *(s32*)(o + 0xA38) = 2;
            } else {
                func_008D0250(&e, func_008D2A00(o + 0x520, s->pos));
                if (func_001F93B0(&e) < 0.08999999f) {
                    id = 0x13;
                    *(s32*)(o + 0xA38) = 2;
                } else {
                    id = 0x2A;
                }
            }
            func_008D0250(s->pos, *(CVector_ENM_NIGH*)(o + 0x520));
        } else {
            id = 0x2A;
        }
        f32 f;
        if (*(s32*)(o + 0x9E8) != 1) {
            f = *(f32*)(func_002ED320() + 0x10);
        } else {
            f = *(f32*)(func_002ED320() + 0x80);
        }
        func_008D4090(o, &p, 0x800, f);
        break;
    }
    case 2: {
        Q q = func_00516E40(o + 0x9A8);
        CVector_ENM_NIGH v = func_008D0240(func_001F8A30(q), D_00880F30);
        *(s32*)(o + 0xA3C) += func_008D2D30(o, *(s32*)(o + 0xA3C), func_008D2A30(o, &v), 0x400);
        func_008D2DD0(o);
        *(f32*)(o + 0xCC0) *= 0.8f;
        *(f32*)(o + 0xCC0) *= 0.8f;
        if (s->flagC != 0) {
            func_008D1AD0(o, 0x12AAE);
            func_008D4910(o, 6);
            return;
        }
        s->t4 = s->t4 + 0.016666668f;
        if (s->t4 > 2.0f) {
            func_008D4910(o, 1);
            return;
        }
        break;
    }
    }
    if (id >= 0) {
        func_008D1D70(o, id, 0);
        func_008D2A20(o);
    }
    s->t8 = s->t8 - 0.016666668f;
    if (s->t8 <= 0.0f) {
        if (func_008D4AA0(o, k)) {
            s->flagC = 1;
            s->t8 = 10000;
        } else {
            s->t8 = 0.5f + 0.5f * (4.656613e-10f * (f32)func_00680488());
        }
    }
}
