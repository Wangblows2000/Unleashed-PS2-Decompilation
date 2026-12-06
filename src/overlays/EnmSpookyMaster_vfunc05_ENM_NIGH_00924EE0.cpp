#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
class UnkVirt_00924EE0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct S : public UnkVirt_00924EE0 {
    char pad0[0x4B0 - 0x20];
    char m4B0[0x520 - 0x4B0];
    CVector_ENM_NIGH v520;
    char pad1[0x594 - 0x530];
    s32 f594;
    s32 f598;
    char pad2[0x9D0 - 0x59C];
    f32 f9D0;
    char pad3[0xA28 - 0x9D4];
    void* pA28;
    char pad4[4];
    char mA30[0xA88 - 0xA30];
    char mA88[0xB00 - 0xA88];
    char mB00[0xD60 - 0xB00];
    s32 fD60;
    s32 fD64;
    bool a() const { return fD60 != 0; }
    bool b() const { return fD64 != 0; }
    s32 fD68;
    char pad5[0xD84 - 0xD6C];
    s32 fD84;
    char pad6[0xDB8 - 0xD88];
    s32 fDB8;
    char pad7[0xF10 - 0xDBC];
    char mF10[0x20];
    char mF30[0x40];
};
struct G { char pad[0x24]; f32 f24; };
extern "C" void func_00388EE0(void* p);
extern "C" void func_0029BBF0(void* p);
extern "C" void func_0029BC40(void* p);
extern "C" void func_000D9530(void* p);
extern "C" void func_000D98A0(Mtx* m, s32 a, s32 b, u32 c, s32 d, s32 e);
extern "C" void func_000D9580(Mtx* m, s32 a, u32 b, s32 c);
extern "C" void func_002F39F0(void* p);
extern "C" f32 func_00278A40(S* self);
extern "C" G* func_002EF2E0();
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_0041BD50(void* p, const CVector_ENM_NIGH& v, f32 a, f32 b);
extern "C" void EnmSpookyMaster_vfunc05_ENM_NIGH(S* self) {
    if (!self->b() || !self->a()) return;
    {
        func_00388EE0(self->mA30);
        func_0029BBF0(self->mB00);
        Mtx m1(self->v24());
        func_000D9530(self->m4B0);
        func_000D98A0(&m1, self->f598, self->f594, 0x80000000, 0, 1);
        Mtx m2(self->mF30);
        func_000D9530(self->mF10);
        func_000D9580(&m2, self->fDB8, 0x80000000, 0);
        func_0029BC40(self->mB00);
        if (self->fD68) func_002F39F0(self->pA28);
        f32 b;
        f32 a = func_00278A40(self);
        b = func_002EF2E0()->f24;
        f32 k = 2.5f;
        if (self->fD84) k = 1.0f;
        func_0041BD50(self->mA88, func_008D1D10(self->v520, CVector_ENM_NIGH(0.0f, k * self->f9D0, 0.0f)), a, b);
    }
}
