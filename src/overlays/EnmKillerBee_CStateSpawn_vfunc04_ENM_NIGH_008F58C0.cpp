#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
struct M40 { char b[0x40]; };
struct It { void* p; It(void* q) : p(q) {} It(const It& o) : p(o.p) {} };
class UnkVirt_008F58C0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct O : public UnkVirt_008F58C0 {
    u8 p20[0x594 - 0x20];
    void* p594;
    u8 p598[0x9E0 - 0x598];
    s32 i9E0;
    void* p9E4;
    u8 p9E8[0xA14 - 0x9E8];
    s32 iA14;
    u8 pA18[0xA48 - 0xA18];
    s32 iA48;
    u8 pA4C[0xA90 - 0xA4C];
    u8 mA90[0xB14 - 0xA90];
    u8 mB14[4];
    u8 mB18[4];
    void* pB1C;
};
struct T { u8 p0[0x5C]; s32 i5C; s32 i60; s32 i64; u8 p68[0x94 - 0x68]; f32 f94; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009835D0[];
extern u8 D_007C2DD0[];
extern char D_009764C0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, void* b, s32 c);
O* func_00164070(void* p);
void func_008F14D0(O* o);
CVector_ENM_NIGH func_008D0250(const void* a, const void* b);
void func_008F1960(O* o, s32 a, s32 b, s32 c, f32 k);
It func_008F49E0(void* l, It a, It b);
s32 func_0039CCF0(void* a, const char* n, M40* out, Mtx* m);
void func_001FA0D0(M40* m, f32 x, f32 y, f32 z);
CVector_ENM_NIGH func_001F9D00(const M40* m);
CVector_ENM_NIGH func_001F9C80(const M40* m);
CVector_ENM_NIGH func_001F9CF0(const M40* m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 k);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F9D70(M40* m, const CVector_ENM_NIGH& v);
void func_001FA090(M40* m, f32 x, f32 y, f32 z);
It func_008F9630(void* l, It pos, const s32& v);
void func_002F9510(void* a, O* o);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009835D0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmKillerBee_CStateSpawn_vfunc04_ENM_NIGH(T* self) {
    O* o = func_00164070(self);
    self->i64 = 0;
    self->i5C = 0;
    self->f94 = 1.5f;
    func_008F14D0(o);
    func_008D0250(o->mA90, D_007C2DD0);
    o->iA14 = 0;
    if (o->i9E0 == 0) {
        o->iA14 = 1;
        func_008F1960(o, 0x13, 0, 0, 0.2f);
        self->i5C = 0;
    } else if (o->i9E0 == 1) {
        func_008F1960(o, 0x16, 1, 0, 0.2f);
        self->i5C = 100;
    } else if (o->i9E0 == 2) {
        func_008F1960(o, 0x16, 1, 0, 0.2f);
        self->i5C = 500;
    }
    func_008F49E0(o->mB14, It(o->pB1C), It(o->mB18));
    for (u32 i = 0; i < 2; i++) {
        M40 out;
        Mtx m(o->v24());
        func_0039CCF0(o->p594, D_009764C0, &out, &m);
        func_001FA0D0(&out, 0.21f, -0.00639f, 0.0f);
        func_001F9D70(&out, func_008D1D10(func_008D1D10(func_001F9D00(&out), func_008D29B0(func_001F9C80(&out), -0.1f)),
                                          func_008D29B0(func_001F9CF0(&out), (f32)(s32)(-0.5f * (f32)i))));
        func_001FA090(&out, 1.3f, 1.3f, 1.3f);
        s32 h = -1;
        h = func_002AF780(GetMgr(), 0x27, &out, o, 0);
        func_008F9630(o->mB14, It(o->pB1C), h);
    }
    o->iA48 = 1;
    if (o->p9E4) func_002F9510(o->p9E4, o);
}
