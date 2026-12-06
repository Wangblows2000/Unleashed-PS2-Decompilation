#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
struct Q { u8 b[0x40]; };
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx {
    u8 b[0x40];
    Mtx(const void* s) { func_001FA490(this, s); }
    Mtx(const Q& s) { func_001FA490(this, &s); }
    Mtx& operator=(const Q& s) { func_001FA490(this, &s); return *this; }
};
class UnkVirt_00941760 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
class S : public UnkVirt_00941760 {
public:
    char p0[0x594 - 0x20]; void* f594;
    char p1[0xA84 - 0x598]; s32 fA84;
    char p2[0xA90 - 0xA88]; CVector_ENM_NIGH vA90;
    char p3[0xC40 - 0xAA0]; u32 fC40;
};
struct Ps { u8 pad[0x10]; f32 x, y, z; };
struct Lst { Ps* p0; s32 n4; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983960[];
extern u8 D_0097E820[];
void func_002AF3C0(void* obj);
void func_002AF400(void* obj, s32 flags);
void func_00539F80(void* o, void* d, void* m);
s32 func_002AF780(void* mgr, s32, void*, s32, s32);
Lst* func_00212E80(s32 h);
void func_009419B0(S* self, f32 t);
void func_00943280(S* self, s32 a, s32 b, s32 c);
s32 func_0039CCF0(void* m, void* name, void* out, void* in);
}
extern "C" Q func_001FA3D0(f32 x, f32 y, f32 z);
extern "C" Q func_001FA500(const Mtx& a, const Mtx& b);
extern "C" f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D29A0(const CVector_ENM_NIGH& a, f32 s);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
static inline void* Reg() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983960);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" s32 func_00941760(S* self) {
    if (func_00212E80(self->fA84)->n4 > 0) {
        if (self->fC40) {
            func_009419B0(self, (f32)self->fC40);
        } else {
            func_009419B0(self, 5.0f);
        }
        func_00943280(self, 0x93EAE, 0, -1);
        self->fC40 = 0;
        Q r;
        Mtx m(self->v24());
        Mtx e(func_001FA3D0(2.0f, 2.0f, 2.0f));
        if (func_0039CCF0(self->f594, D_0097E820, &r, &m)) {
            ((Mtx*)&r)->operator=(func_001FA500(*(Mtx*)&r, e));
            func_002AF780(Reg(), 3, &r, 0, 1);
        }
        Ps* p = func_00212E80(self->fA84)->p0;
        CVector_ENM_NIGH v(p->x, p->y, p->z);
        f32 d = func_001F96E0(v, self->vA90);
        if (d < 0.0f) {
            CVector_ENM_NIGH w = func_008D2A00(self->vA90, func_008D29A0(v, 1.2f * d));
            func_008D0250(&self->vA90, w);
        }
        return 1;
    }
    return 0;
}
