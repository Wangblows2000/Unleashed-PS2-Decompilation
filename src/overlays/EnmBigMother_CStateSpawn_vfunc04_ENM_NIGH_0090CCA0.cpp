#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o);
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F9760(CVector_ENM_NIGH* d, const CVector_ENM_NIGH* s);
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx {
    u8 b[0x40];
    Mtx(const void* s) { func_001FA490(this, s); }
};
class UnkVirt_0090CCA0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
class O : public UnkVirt_0090CCA0 {
public:
    char p0[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char p1[0x9E0 - 0x530]; s32 f9E0;
    char p2[0xD00 - 0x9E4]; CVector_ENM_NIGH vD00;
    char p3[0xD88 - 0xD10]; s32 fD88;
};
struct St {
    u8 pad0[0x5C];
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
};
extern "C" {
extern u8 D_007C2DD0[];
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009836D0[];
void func_002AF3C0(void* obj);
void func_002AF400(void* obj, s32 flags);
void func_00539F80(void* o, void* d, void* m);
s32 func_002AF780(void* mgr, s32, void*, s32, s32);
O* func_00164070(St* st);
void func_00909BE0(O* o);
void func_00909DD0(O* o, s32 a);
void func_00909EB0(O* o, s32 a, s32 b, s32 c, f32 t);
void func_00278B40(O* o, CVector_ENM_NIGH* v);
void func_001FA090(Mtx* m, f32 x, f32 y, f32 z);
}
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_001F9D00(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9CF0(const Mtx& m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 s);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_001F9D70(Mtx* m, const CVector_ENM_NIGH& v);
static inline void* Reg() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009836D0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmBigMother_CStateSpawn_vfunc04_ENM_NIGH(St* st) {
    O* o = func_00164070(st);
    st->f68 = 0;
    st->f64 = 0;
    o->fD88 = 1;
    func_008D0250(&o->vD00, *(CVector_ENM_NIGH*)D_007C2DD0);
    func_00909BE0(o);
    func_00909DD0(o, 0);
    if (o->f9E0 == 0) {
        CVector_ENM_NIGH c(o->v520);
        c.y += 25.0f;
        func_00278B40(o, &c);
        func_00909EB0(o, 0xD, 1, 0, 1.0f);
        st->f5C = 0;
    } else if (o->f9E0 == 1) {
        Mtx m(o->v24());
        func_001F9D70(&m, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CF0(m), 0.05f)));
        func_001FA090(&m, 2.0f, 2.0f, 2.0f);
        st->f60 = func_002AF780(Reg(), 0x29, &m, 0, 1);
        func_00909EB0(o, 0xF, 0, 0, 1.0f);
        func_00909DD0(o, 1);
        st->f5C = 2;
    } else if (o->f9E0 == 2) {
        func_00909EB0(o, 0xB, 1, 0, 0.2f);
        st->f5C = 3;
    }
}
