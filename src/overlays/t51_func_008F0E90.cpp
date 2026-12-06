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
class UnkVirt_008F0E90 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct Q { f32 x, y, z, w; Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct S : public UnkVirt_008F0E90 {
    u8 pad20[0x520 - 0x20];
    u8 m520[0x530 - 0x520];
    Q q530;
    u8 pad540[0xA18 - 0x540];
    s32 fA18;
    u8 padA1C[0xA50 - 0xA1C];
    s32 fA50;
    u8 padA54[0xA90 - 0xA54];
    CVector_ENM_NIGH vA90;
    u8 padAA0[0xC40 - 0xAA0];
    void* pC40;
    u8 padC44[0xCBC - 0xC44];
    s32 fCBC;
};
extern "C" {
extern f32 D_008709B4;
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009835C0[];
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
            func_00539F80(D_00983290, (void*)func_002AF400, D_009835C0);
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
extern "C" void func_00211690(void* o, Q* q);
extern "C" void func_008F0E90(S* s, f32 dt) {
    if (s->pC40) {
        CVector_ENM_NIGH a;
        CVector_ENM_NIGH b;
        func_008D0250(&a, s->m520);
        Q q = s->q530;
        func_00212DD0(s->pC40, &a);
        func_00211690(s->pC40, &q);
        func_002119A0(s->pC40, &s->vA90);
        func_0020F470(s->pC40, func_001EC4E0(dt));
        func_008D0250(&b, &func_00212E20(s->pC40));
        Hit hit;
        func_00211A00(s->pC40, &hit, func_008D29C0(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f)), 1, D_008709B4);
        if (hit.hit) {
            f32 d = func_001F96E0(&hit.n, &s->vA90);
            if (d < 0.0f) {
                func_001F9A70(&s->vA90, &s->vA90, &hit.n);
                if (s->fA50 == 0) {
                    func_001F94D0(&s->vA90, 0.2f);
                }
                if (s->fA18 == 0 && d < -4.0f) {
                    Mtx m(s->v24());
                    s32 id = s->fCBC;
                    func_002AF780(GetMgr(), func_00405D70(id), &m, 0, 1);
                }
                s->fA18 = 1;
                func_001F92E0(&b, func_008D29B0(s->vA90, D_008709B4));
            }
        } else {
            s->fA18 = 0;
        }
        func_00278B40(s, &b);
    }
}
