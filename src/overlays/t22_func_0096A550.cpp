#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CC_00201E80 { u32 v; CC_00201E80(void* x); };
struct S { char pad0[0xA70]; CVector_ENM_NIGH vA70; };
extern "C" {
extern void* D_00872F48;
extern void* D_00872FAC;
void func_001F94D0(CVector_ENM_NIGH* v, f32 f);
void* func_001ECFA0(void* p);
s32 func_00201E90(CC_00201E80* w, CVector_ENM_NIGH* a, CVector_ENM_NIGH* b, CVector_ENM_NIGH* c, CVector_ENM_NIGH* d, void* e);
}
extern "C" CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& a);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" s32 func_0096A550(S* s, const CVector_ENM_NIGH* p) {
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH b;
    CVector_ENM_NIGH c(*p);
    CVector_ENM_NIGH d = func_001F93C0(s->vA70);
    func_001F94D0(&d, 3.0f);
    CVector_ENM_NIGH e = func_008D1D10(c, d);
    CC_00201E80 w(func_001ECFA0(D_00872F48));
    if (func_00201E90(&w, &b, &a, &c, &e, D_00872FAC)) return 1;
    return 0;
}
