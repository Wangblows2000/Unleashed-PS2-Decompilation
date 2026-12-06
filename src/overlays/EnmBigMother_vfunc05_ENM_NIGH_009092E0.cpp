#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
class UnkVirt_009092E0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct S : public UnkVirt_009092E0 {
    char pad0[0x4B0 - 0x20];
    char m4B0[0x520 - 0x4B0];
    CVector_ENM_NIGH v520;
    char pad1[0x594 - 0x530];
    s32 f594;
    s32 f598;
    char pad2[0x9D4 - 0x59C];
    f32 f9D4;
    char pad3[0xA5C - 0x9D8];
    char mA5C[0xC6C - 0xA5C];
    char mC6C[0xD84 - 0xC6C];
    s32 fD84;
    s32 fD88;
    char pad4[0xDA8 - 0xD8C];
    s32 fDA8;
    bool a() const { return fD84 != 0; }
    bool b() const { return fD88 != 0; }
};
struct G { char pad[0x1C]; f32 f1C; };
extern "C" void func_00388EE0(void* p);
extern "C" void func_000D9530(void* p);
extern "C" void func_000D98A0(Mtx* m, s32 a, s32 b, u32 c, s32 d, s32 e);
extern "C" CVector_ENM_NIGH func_001F9D00(const Mtx* m);
extern "C" CVector_ENM_NIGH func_001F9CF0(const Mtx* m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
extern "C" void func_001F9D70(Mtx* m, const CVector_ENM_NIGH& v);
extern "C" f32 func_00278A40(S* self);
extern "C" G* func_002EE080();
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_0041BD50(void* p, const CVector_ENM_NIGH& v, f32 a, f32 b);
extern "C" void EnmBigMother_vfunc05_ENM_NIGH(S* self) {
    if (!self->a() || !self->b()) return;
    func_000D9530(self->m4B0);
    func_00388EE0(self->mA5C);
    Mtx m1(self->v24());
    if (self->fDA8) {
        func_001F9D70(&m1, func_008D1D10(func_001F9D00(&m1), func_008D29B0(func_001F9CF0(&m1), -0.5f)));
    }
    func_000D98A0(&m1, self->f598, self->f594, 0x80000000, 0, 1);
    f32 b;
    f32 a = func_00278A40(self);
    b = func_002EE080()->f1C;
    func_0041BD50(self->mC6C, func_008D1D10(self->v520, CVector_ENM_NIGH(0.0f, 4.4f * self->f9D4, 0.0f)), a, b);
}
