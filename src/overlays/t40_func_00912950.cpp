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
    u8 m520[0xA70 - 0x520];
    void* pA70;
    u8 padA74[0x1090 - 0xA74];
    CVector_ENM_NIGH v1090;
    u8 pad10A0[0x10F0 - 0x10A0];
    CVector_ENM_NIGH v10F0;
    u8 pad1100[0x1154 - 0x1100];
    s32 f1154;
};
extern "C" f32 D_008709B4;
extern "C" CVector_ENM_NIGH func_008D0250(const void* a, const void* b);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_00212DD0(void* o, CVector_ENM_NIGH* v);
extern "C" void func_002119A0(void* o, CVector_ENM_NIGH* v);
extern "C" f32 func_001EC4E0(f32 dt);
extern "C" void func_0020F470(void* o, f32 v);
extern "C" CVector_ENM_NIGH func_00212E20(void* o);
extern "C" void func_00361250(void* o, CVector_ENM_NIGH* v);
extern "C" CVector_ENM_NIGH func_008D29C0(const CVector_ENM_NIGH& v);
extern "C" void func_00211A00(void* o, Hit* h, const CVector_ENM_NIGH& d, s32 n, f32 k);
extern "C" f32 func_001F96E0(CVector_ENM_NIGH* a, CVector_ENM_NIGH* b);
extern "C" void func_001F9A70(CVector_ENM_NIGH* d, CVector_ENM_NIGH* a, CVector_ENM_NIGH* n);
extern "C" s32 func_00278A50(S* s);
extern "C" void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 k);
extern "C" void func_001F92E0(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
extern "C" void func_00278B40(S* s, CVector_ENM_NIGH* v);
extern "C" void func_00912950(S* s, f32 dt) {
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH b;
    func_008D0250(&a, s->m520);
    CVector_ENM_NIGH d = func_008D1D10(s->v1090, s->v10F0);
    func_00212DD0(s->pA70, &a);
    func_002119A0(s->pA70, &d);
    func_0020F470(s->pA70, func_001EC4E0(dt));
    func_008D0250(&b, &func_00212E20(s->pA70));
    func_00361250(s->pA70, &s->v10F0);
    Hit hit;
    func_00211A00(s->pA70, &hit, func_008D29C0(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f)), 1, D_008709B4);
    if (hit.hit) {
        if (func_001F96E0(&hit.n, &s->v1090) < 0.0f) {
            func_001F9A70(&s->v1090, &s->v1090, &hit.n);
            if (func_00278A50(s)) {
                func_001F94D0(&s->v1090, 0.2f);
            }
            s->f1154 = 1;
            func_001F92E0(&b, func_008D29B0(s->v1090, D_008709B4));
        }
    } else {
        s->f1154 = 0;
    }
    func_00278B40(s, &b);
}
