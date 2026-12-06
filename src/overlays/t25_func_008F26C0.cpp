#include "common.h"
struct CVector_ENM_DAY {
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M8F26C0 { f32 m[16]; };
extern "C" s32 func_002A6730(s32 a, void* b);
extern "C" f32 func_001F93A0(const CVector_ENM_DAY* v);
extern "C" M8F26C0 func_001F8A30(void* src);
extern "C" CVector_ENM_DAY func_001F9C80(const M8F26C0& m);
extern "C" CVector_ENM_DAY func_008CF2B0(const CVector_ENM_DAY& a);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 s);
extern "C" CVector_ENM_DAY func_008CF260(void* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008D0AE0(void* a, void* b);
extern "C" s32 func_00680488();
extern "C" const CVector_ENM_DAY D_007C2DD0;
extern "C" void func_008F26C0(u8* self, void* ctl, const CVector_ENM_DAY* dir) {
    u8 a = func_002A6730(4, ctl);
    u8 b = func_002A6730(3, ctl);
    if (a) {
        f32 s = func_001F93A0(dir); s *= 1.1f;
        func_008CF260(self + 0xAD0, func_008CF250(func_008CF2B0(func_001F9C80(func_001F8A30(self + 0x530))), s));
        *(f32*)(self + 0xAD4) += 3.0f + (f32)(func_00680488() % 4);
    } else if (b) {
        CVector_ENM_DAY d = func_008D0AE0(self + 0xBA0, self + 0xBB0);
        f32 s = 1.0f;
        d.y = 0.0f;
        f32 len = func_001F93A0(&d);
        if (len <= 5.0f) s = 5.0f / len;
        func_008CF260(self + 0xAD0, func_008CF250(d, s));
        *(f32*)(self + 0xAD4) = 3.0f + (f32)(func_00680488() % 3);
    } else {
        func_008CF260(self + 0xAD0, D_007C2DD0);
    }
}
