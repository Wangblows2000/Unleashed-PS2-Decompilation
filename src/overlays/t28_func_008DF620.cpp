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
struct S {
    u8 pad0[0x520];
    u8 m520[0x9A8 - 0x520];
    f32 f9A8;
    u8 pad9AC[0xA40 - 0x9AC];
    void* pA40;
    u8 padA44[0xB10 - 0xA44];
    CVector_ENM_NIGH vB10;
    u8 padB20[0xB80 - 0xB20];
    u8 mB80[0xBA8 - 0xB80];
    f32 fBA8;
    u8 padBAC[0xBD8 - 0xBAC];
    s32 fBD8;
};
extern "C" f32 D_008709B4;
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
extern "C" void func_008DF620(S* s, f32 dt) {
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH b;
    func_008D0250(&a, s->m520);
    func_008D0250(s->mB80, &a);
    func_00212DD0(s->pA40, &a);
    func_002119A0(s->pA40, &s->vB10);
    func_0020F470(s->pA40, func_001EC4E0(dt));
    func_008D0250(&b, &func_00212E20(s->pA40));
    Hit hit;
    func_00211A00(s->pA40, &hit, func_008D29C0(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f)), 1, D_008709B4);
    if (hit.hit) {
        if (func_001F96E0(&hit.n, &s->vB10) < 0.0f) {
            func_001F9A70(&s->vB10, &s->vB10, &hit.n);
            func_001F94D0(&s->vB10, 0.2f);
            s->fBD8 = 1;
            s->fBA8 = s->f9A8;
            func_001F92E0(&b, func_008D29B0(s->vB10, D_008709B4));
        }
    } else {
        s->fBD8 = 0;
    }
    func_00278B40(s, &b);
}
