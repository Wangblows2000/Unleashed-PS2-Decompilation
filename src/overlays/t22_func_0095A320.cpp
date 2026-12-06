#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
class UnkVirt_0095A320 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct O : public UnkVirt_0095A320 {
    char pad0[0xCD0 - 0x20];
    char mCD0[0xD9C - 0xCD0];
    s32 fD9C;
};
struct Self { char pad[0x5C]; s32 f5C; s32 f60; s32 f64; s32 f68; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839E0[];
extern u8 D_007C2DD0[];
O* func_00164070();
void func_002AF3C0(void* p);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF400(void* p, s32 f);
s32 func_002AF780(void* p, s32 a, void* m, s32 b, s32 c);
s32 func_00922D30(O* o, s32 a, s32 b, s32 c);
void func_00932160(O* o, s32 a, s32 b, s32 c, s32 d, f32 f);
}
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" CVector_ENM_NIGH func_001F9D00(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9CF0(const Mtx& m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 f);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_001F9D70(Mtx* m, const CVector_ENM_NIGH& v);
static inline void* mgr() {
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
extern "C" void EnmThunderMaster_CStatePiyori_vfunc04_ENM_NIGH(Self* self) {
    O* o = func_00164070();
    self->f5C = 0;
    self->f60 = 0;
    func_008D0250(o->mCD0, D_007C2DD0);
    Mtx m(o->v24());
    func_001F9D70(&m, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CF0(m), 2.0f)));
    self->f64 = func_002AF780(mgr(), 0x28, &m, 0, 1);
    self->f68 = -1;
    self->f68 = func_00922D30(o, 0xC1CAE, 0, -1);
    func_00932160(o, 0x21, 1, 0, 0, 0.2f);
    o->fD9C = 0;
}
