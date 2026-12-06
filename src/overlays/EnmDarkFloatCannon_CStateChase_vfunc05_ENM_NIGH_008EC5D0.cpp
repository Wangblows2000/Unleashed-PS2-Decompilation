#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Q { f32 x, y, z, w; };
struct M { f32 m[16]; };
struct Prm { u8 p0[0xC]; f32 fC; f32 f10; f32 f14; };
struct T { u8 p0[0x5C]; s32 f5C; f32 f60; f32 f64; };
extern "C" {
extern f32 D_0087006C;
extern u8 D_00880F30[];
extern void* const D_009755F0[];
u8* func_00164070(void* p);
f32* func_00164090(void* p);
s32 func_002F9570();
s32 func_008E5A50(void* o);
void func_008E5A70(void* o, void* a);
Prm* func_002EEC50();
CVector_ENM_NIGH func_008DFEF0(void* o);
void func_008DF8C0(void* o, const CVector_ENM_NIGH& v, s32 n);
void func_00516E40(Q* out, void* p);
M func_001F8A30(const Q* q);
CVector_ENM_NIGH func_008D0240(const M& m, const void* v);
s32 func_008DF940(void* o, CVector_ENM_NIGH* d);
s32 func_008DF980(void* o, s32 cur, s32 want, s32 lim);
void func_008DF9D0(void* o);
bool func_008DFA50(void* o, CVector_ENM_NIGH* v, f32 thr, s32 flag);
s32 func_00680488();
void func_008DFF80(void* o);
}
#define F(o, x) (*(f32*)((o) + (x)))
#define I(o, x) (*(s32*)((o) + (x)))
inline void Leave(u8* o, void* str) { I(o, 0xC8C) = 0; func_008E5A70(o, str); }
inline f32 GetDt(void* s) { return *func_00164090(s); }
extern "C" void EnmDarkFloatCannon_CStateChase_vfunc05_ENM_NIGH(T* self) {
    u8* o = func_00164070(self);
    if (func_002F9570()) {
        I(o, 0xC80) = 0;
        F(o, 0xBB4) = 8.5f;
        F(o, 0xBB8) = 8.0f;
    } else {
        I(o, 0xC8C) = 1;
        F(o, 0xBB4) = 4.0f;
        F(o, 0xBB8) = 3.5f;
    }
    if (!func_008E5A50(o)) {
        Leave(o, D_009755F0[0]);
        return;
    }
    if (I(o, 0xC80) < 3) {
        if (I(o, 0xBE8) == 0) {
            s32 n = (s32)func_002EEC50()->f14;
            func_008DF8C0(o, func_008DFEF0(o), n);
        } else {
            Q q;
            func_00516E40(&q, o + 0x9B0);
            CVector_ENM_NIGH d = func_008D0240(func_001F8A30(&q), D_00880F30);
            s32 want = func_008DF940(o, &d);
            I(o, 0xBBC) += func_008DF980(o, I(o, 0xBBC), want, (s32)func_002EEC50()->f14);
            func_008DF9D0(o);
        }
    }
    f32 k = func_002EEC50()->fC;
    CVector_ENM_NIGH t = func_008DFEF0(o);
    if (self->f5C == 0) {
        if (func_008DFA50(o, &t, F(o, 0xBB4), 1)) {
            F(o, 0xB10) = F(o, 0xAF0) * k;
            F(o, 0xB18) = F(o, 0xAF8) * k;
        } else {
            F(o, 0xB10) *= 0.9f;
            F(o, 0xB18) *= 0.9f;
        }
        if (!func_008DFA50(o, &t, F(o, 0xBB4) - 1.5f, 1)) self->f5C = 1;
    } else if (self->f5C == 1) {
        if (!func_008DFA50(o, &t, F(o, 0xBB8), 1)) {
            f32 g = func_002EEC50()->f10;
            F(o, 0xB10) = -F(o, 0xAF0) * g;
            F(o, 0xB18) = -F(o, 0xAF8) * g;
        } else {
            self->f5C = 0;
        }
    }
    self->f60 = self->f60 + D_0087006C * GetDt(self);
    if (self->f64 < self->f60) {
        self->f60 = 0.0f;
        self->f64 = 1.0f + 3.0f * (4.656613e-10f * (f32)func_00680488());
        func_008DFF80(o);
    }
}
