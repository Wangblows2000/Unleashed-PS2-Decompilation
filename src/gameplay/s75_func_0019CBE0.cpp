#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" void* func_00170A40(void*);
extern "C" void func_001699C0(void*, void*);
extern "C" CVector func_001F93C0(const CVector&);
extern "C" f32 func_0017F480(void*);
extern "C" void func_001873A0(void*, f32, f32);
extern "C" s32 func_00182E50(void*);
extern "C" void func_00170A50(void*, f32, f32, f32, f32, void*, s32);
extern "C" void func_00173A10(void*, f32);
extern "C" CVector func_00183720(void*);
extern "C" f32 func_001F93A0(void*);
extern "C" void func_001F97F0(f32*, f32, f32, f32);
extern "C" CVector func_0016F6E0(f32, const CVector&);
extern "C" CVector func_000DB420(const CVector&, const CVector&);
extern "C" void func_00183320(void*, void*);
extern "C" void func_001733F0(void*);
extern f32 D_008700EC;
extern f32 D_00870CFC;
extern f32 D_00870D00;
extern f32 D_00870238;
extern f32 D_00870D10;
extern f32 D_00870D04;
extern "C" void func_0019CBE0(void* s1) {
    void* s0 = func_00170A40(s1);
    CVector c90;
    func_001699C0(s1, &c90);
    CVector c80 = func_001F93C0(c90);
    func_001873A0(s0, func_0017F480(s0), D_008700EC * D_00870CFC);
    if (func_00182E50(s0)) {
        f32 f20 = D_00870D00;
        func_00170A50(s1, f20, D_00870238, f20, func_0017F480(s0), &c90, 1);
    }
    func_00173A10(s1, D_00870D10);
    {
        CVector c70 = func_00183720(s0);
        f32 v = func_001F93A0(&c70);
        func_001F97F0(&v, 0.0f, D_00870D04, func_0017F480(s0));
        {
        CVector c60 = func_001F93C0(c70);
        CVector c50 = func_0016F6E0(v, c60);
        CVector c40 = func_000DB420(c70, c50);
        }
        func_00183320(s0, &c70);
    }
    func_001733F0(s1);
}
