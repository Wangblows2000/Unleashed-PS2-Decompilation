#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
class UnkVirt_0095E7F0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct S : public UnkVirt_0095E7F0 {
    char pad0[0x4B0 - 0x20];
    char m4B0[0x520 - 0x4B0];
    CVector_ENM_NIGH v520;
    char pad1[0x594 - 0x530];
    s32 f594;
    s32 f598;
    char pad2[0x9D4 - 0x59C];
    f32 f9D4;
    char pad3[0x9EC - 0x9D8];
    s32 f9EC;
    char pad4[0xA10 - 0x9F0];
    void* pA10;
    char pad5[0xA2C - 0xA14];
    s32 fA2C;
    char pad6[4];
    s32 fA34;
    char pad7[0xA48 - 0xA38];
    s32 fA48;
    char pad8[0xC30 - 0xA4C];
    char mC30[0xCE0 - 0xC30];
    char mCE0[4];
};
struct G { char pad[0x34]; f32 f34; };
extern "C" double func_00688688(f32 a);
extern "C" double func_00688B18(double a, double b);
extern "C" f32 func_00689188(double a);
extern "C" void func_00388EE0(void* p);
extern "C" void func_000D9530(void* p);
extern "C" void func_000D98A0(Mtx* m, s32 a, s32 b, u32 c, s32 d, s32 e);
extern "C" void func_002F39F0(void* p);
extern "C" f32 func_00278A40(S* self);
extern "C" G* func_002EE590();
extern "C" G* func_002EE3E0();
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_0041BD50(void* p, const CVector_ENM_NIGH& v, f32 a, f32 b);
extern "C" void EnmReckLess_vfunc05_ENM_NIGH(S* self) {
    if (self->fA2C && self->fA34) {
        func_00388EE0(self->mCE0);
        func_000D9530(self->m4B0);
        Mtx m1(self->v24());
        func_000D98A0(&m1, self->f598, self->f594, 0x80000000, 0, 1);
        if (self->fA48) func_002F39F0(self->pA10);
        f32 b;
        f32 a = func_00278A40(self);
        if (self->f9EC) b = func_002EE590()->f34;
        else b = func_002EE3E0()->f34;
        func_0041BD50(self->mC30, func_008D1D10(self->v520, CVector_ENM_NIGH(0.0f, func_00689188(func_00688B18(1.5, func_00688688(self->f9D4))), 0.0f)), a, b);
    }
}
