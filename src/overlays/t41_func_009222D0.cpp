#include "common.h"
extern "C" void func_001F94C0(void* v);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    virtual ~CVector_ENM_NIGH() {}
};
struct B16 { u8 b[16]; B16() {} };
extern "C" void* D_00872F48;
extern "C" void* D_00872FAC;
extern "C" void* func_001ECFA0(void* p);
extern "C" void func_00201E80(void* h, void* p);
extern "C" s32 func_00201E90(void* h, CVector_ENM_NIGH& c, CVector_ENM_NIGH& a, CVector_ENM_NIGH& b, CVector_ENM_NIGH& d, void* k);
extern "C" void* func_001FE690(B16*);
extern "C" void* func_001FE9D0(B16*, s32, s32);
extern "C" void* func_001FEF90(void* a, void* b, void* c);
extern "C" CVector_ENM_NIGH func_001F9D00(const void* m);
extern "C" CVector_ENM_NIGH func_001F9C90(const void* m);
extern "C" CVector_ENM_NIGH func_001F9CA0(const void* m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 s);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
extern "C" f32 func_001F94F0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" s32 func_009222D0(void* self, const void* m, s32 flag, s32 chk, f32 lim) {
    u32 h;
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH b = func_001F9D00(m);
    CVector_ENM_NIGH c;
    if (flag) {
        func_008D0250(&c, func_008D1D10(b, func_008D29B0(func_001F9C90(m), 3.0f)));
    } else {
        func_008D0250(&c, func_008D1D10(b, func_008D29B0(func_001F9CA0(m), 3.0f)));
    }
    b.y += 0.5f;
    c.y += 0.5f;
    CVector_ENM_NIGH d;
    func_00201E80(&h, func_001ECFA0(D_00872F48));
    void* ka = func_001FE690(&B16());
    if (func_00201E90(&h, d, a, b, c, func_001FEF90(D_00872FAC, ka, func_001FE9D0(&B16(), 7, 8)))) {
        if (chk) {
            if (func_001F94F0(b, d) <= lim) return 0;
        }
        return 0;
    }
    return 1;
}
