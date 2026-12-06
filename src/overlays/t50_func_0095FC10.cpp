#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct MR { u8 b[0x40]; };
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx {
    u8 b[0x40];
    Mtx() {}
    Mtx(const MR& o) { func_001FA490(this, &o); }
    Mtx(const void* o) { func_001FA490(this, o); }
    Mtx& operator=(const MR& o) { func_001FA490(this, &o); return *this; }
};
class UnkVirt_0095FC10 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
class O : public UnkVirt_0095FC10 {
public:
    u8 p20[0x520 - 0x20]; CVector_ENM_NIGH v520;
    u8 p530[0x594 - 0x530]; void* p594;
    u8 p598[0xA90 - 0x598]; CVector_ENM_NIGH vA90;
    u8 pAA0[0xB34 - 0xAA0]; u32 uB34;
    u8 pB38[0xCA0 - 0xB38]; void* pCA0;
};
struct R1 { u8 p[0x10]; f32 x, y, z; };
struct R0 { R1* p; s32 n; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983A30[];
extern s32 D_008713BC;
extern char D_00980C80[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32, void*, s32, s32);
}
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983A30);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" R0* func_00212E80(void* p);
extern "C" void func_001F94D0(CVector_ENM_NIGH* v, f32 s);
extern "C" s32 func_002C5D30(s32, CVector_ENM_NIGH, f32, s32, s32);
extern "C" void func_00278870(O* s, f32 f);
extern "C" MR func_001FA3D0(f32, f32, f32);
extern "C" MR func_001FA500(const Mtx*, const Mtx*);
extern "C" s32 func_0039CCF0(void*, const char*, Mtx*, Mtx*);
extern "C" f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D29A0(const CVector_ENM_NIGH& a, f32 s);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
inline void snd(const CVector_ENM_NIGH& p) { func_002C5D30(0xA1CAE, p, 0.0f, 0, 0); }
extern "C" s32 func_0095FC10(O* s) {
    if (func_00212E80(s->pCA0)->n > 0) {
    func_001F94D0(&s->vA90, 0.4f);
    if (D_008713BC) {
        snd(s->v520);
    }
    if (s->uB34) {
        func_00278870(s, (f32)s->uB34);
    } else {
        func_00278870(s, 5.0f);
    }
    s->uB34 = 0;
    Mtx m3;
    Mtx m1(s->v24());
    Mtx m2(func_001FA3D0(2.0f, 2.0f, 2.0f));
    if (func_0039CCF0(s->p594, D_00980C80, &m3, &m1)) {
        m3 = func_001FA500(&m3, &m2);
        func_002AF780(GetMgr2(), 3, &m3, 0, 1);
    }
    R1* r = func_00212E80(s->pCA0)->p;
    CVector_ENM_NIGH e(r->x, r->y, r->z);
    f32 d = func_001F96E0(e, s->vA90);
    if (d < 0.0f) {
        CVector_ENM_NIGH t = func_008D2A00(s->vA90, func_008D29A0(e, 1.2f * d));
        func_008D0250(&s->vA90, t);
    }
    return 1;
    }
    return 0;
}
