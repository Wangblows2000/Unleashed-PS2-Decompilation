/* w17: ENM_NIGH 0x008DFDF0, 256 bytes. Build several vector locals (a default one, a copy of the argument, a derived one and another default one), query a global helper handle and return 1 when a final query over them succeeds, otherwise 0; roles TENTATIVE. */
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
extern "C" s32 func_008DFDF0(u8* self, void* src) {
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH b(src);
    CVector_ENM_NIGH d = func_008D1D10(b, CVector_ENM_NIGH(0.0f, -2.0f, 0.0f));
    CVector_ENM_NIGH c;
    u32 h;
    func_00201E80(&h, func_001ECFA0(D_00872F48));
    if (func_00201E90(&h, c, a, b, d, D_00872FAC)) return 1;
    return 0;
}
