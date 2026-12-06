#include "common.h"
extern "C" void func_001F94C0(void* v);
extern "C" void func_001F9760(void* v, void* src);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(void* src) { func_001F9760(this, src); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void* D_00872F48;
extern "C" s32 D_00872FAC;
extern "C" void* func_001ECFA0(void* p);
extern "C" void func_00201E80(void* h, void* p);
extern "C" s32 func_00201E90(void* h, CVector_ENM_NIGH& c, CVector_ENM_NIGH& a, CVector_ENM_NIGH& b, CVector_ENM_NIGH& d, s32 k);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(void* p, CVector_ENM_NIGH& c);
extern "C" CVector_ENM_NIGH func_00922820(u8* self);
extern "C" s32 func_00922070(u8* self, void* src) {
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH b(src);
    CVector_ENM_NIGH d = func_008D1D10(b, CVector_ENM_NIGH(0.0f, -5.0f, 0.0f));
    CVector_ENM_NIGH c;
    u32 h;
    func_00201E80(&h, func_001ECFA0(D_00872F48));
    if (func_00201E90(&h, c, a, b, d, D_00872FAC)) {
        func_008D0250(self + 0xCF0, c);
    } else {
        *(f32*)(self + 0xCF4) = func_00922820(self).y;
    }
    return 1;
}
