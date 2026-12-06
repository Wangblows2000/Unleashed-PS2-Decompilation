#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH();
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F94C0(CVector_ENM_NIGH* v);
inline CVector_ENM_NIGH::CVector_ENM_NIGH() { func_001F94C0(this); }
struct Hit {
    u8 hit;
    u8 pad[0xF];
    CVector_ENM_NIGH n;
    CVector_ENM_NIGH p;
    u8 tail[0x10];
    Hit() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
class UnkVirt_00921490 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct S : public UnkVirt_00921490 {
    u8 pad20[0x520 - 0x20];
    u8 m520[0xA3C - 0x520];
    void* pA3C;
    u8 padA40[0xC04 - 0xA40];
    s32 fC04;
    u8 padC08[0xCD0 - 0xC08];
    CVector_ENM_NIGH vCD0;
    u8 padCE0[0xD78 - 0xCE0];
    s32 fD78;
    s32 fD7C;
};
extern "C" {
extern f32 D_008709B4;
extern f32 D_007A7094[];
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983770[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, Mtx* m, s32 b, s32 c);
s32 func_00405D70(s32 id);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983770);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" CVector_ENM_NIGH func_008D0250(const void* a, const void* b);
extern "C" void func_00212DD0(void* o, CVector_ENM_NIGH* v);
extern "C" void func_002119A0(void* o, CVector_ENM_NIGH* v);
extern "C" f32 func_001EC4E0(f32 dt);
extern "C" void func_0020F470(void* o, f32 v);
extern "C" CVector_ENM_NIGH func_00212E20(void* o);
extern "C" CVector_ENM_NIGH func_008D29C0(const CVector_ENM_NIGH& v);
extern "C" void func_00211A00(void* o, Hit* h, const CVector_ENM_NIGH& d, s32 n, f32 k);
extern "C" f32 func_001F96E0(CVector_ENM_NIGH* a, CVector_ENM_NIGH* b);
extern "C" void func_001F9A70(CVector_ENM_NIGH* d, CVector_ENM_NIGH* a, CVector_ENM_NIGH* n);
extern "C" void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 k);
extern "C" void func_001F92E0(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
extern "C" void func_00278B40(S* s, CVector_ENM_NIGH* v);
extern "C" void func_00922870(S* s, s32 a, f32 k);
extern "C" void func_00921490(S* s, f32 dt) {
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH b;
    func_008D0250(&a, s->m520);
    func_00212DD0(s->pA3C, &a);
    func_002119A0(s->pA3C, &s->vCD0);
    func_0020F470(s->pA3C, func_001EC4E0(dt));
    func_008D0250(&b, &func_00212E20(s->pA3C));
    Hit hit;
    func_00211A00(s->pA3C, &hit, func_008D29C0(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f)), 1, D_008709B4);
    if (hit.hit) {
        f32 d = func_001F96E0(&hit.n, &s->vCD0);
        if (d < 0.0f) {
            func_001F9A70(&s->vCD0, &s->vCD0, &hit.n);
            func_001F94D0(&s->vCD0, 0.2f);
            if (s->fD78 == 0 && d < -4.0f) {
                Mtx m(s->v24());
                s32 id = s->fC04;
                func_002AF780(GetMgr(), func_00405D70(id), &m, 0, 1);
            }
            s->fD78 = 1;
            func_001F92E0(&b, func_008D29B0(s->vCD0, D_008709B4));
            if (s->fD7C) {
                func_00922870(s, 0, D_007A7094[0]);
            }
        }
    } else {
        s->fD78 = 0;
    }
    func_00278B40(s, &b);
}
