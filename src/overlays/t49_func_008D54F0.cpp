#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct O_008D54F0 {
    u8 pad0[0x520];
    CVector_ENM_DAY v520;
    u8 pad530[0xA60 - 0x530];
    CVector_ENM_DAY vA60;
};
extern "C" f32 fabsf(f32);
extern "C" f32 func_001F9500(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY* v);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" f32 func_0067B4B8(f32 y, f32 x);
extern "C" s32 func_008D54F0(O_008D54F0* self, const CVector_ENM_DAY* tgt, f32 fov, f32 range, f32 h) {
    CVector_ENM_DAY a(*tgt);
    CVector_ENM_DAY b(self->v520);
    a.y = 0.0f;
    b.y = 0.0f;
    if (func_001F9500(&a, &b) < range * range) {
        CVector_ENM_DAY d = func_008D0AE0(&a, &b);
        func_008CF260(&d, func_001F93C0(&d));
        f32 a1 = (360.0f / 65536.0f) * (f32)(s32)(10430.378f * func_0067B4B8(d.z, d.x));
        while (a1 > 360.0f) a1 -= 360.0f;
        while (a1 < 0.0f) a1 += 360.0f;
        CVector_ENM_DAY f(self->vA60);
        func_008CF260(&f, func_001F93C0(&f));
        f32 a2 = (360.0f / 65536.0f) * (f32)(s32)(10430.378f * func_0067B4B8(f.z, f.x));
        while (a2 > 360.0f) a2 -= 360.0f;
        while (a2 < 0.0f) a2 += 360.0f;
        f32 diff = a1 - a2;
        while (diff > 180.0f) diff -= 360.0f;
        while (diff < -180.0f) diff += 360.0f;
        if (fabsf(diff) < fov / 2.0f) {
            if (tgt->y >= self->v520.y - h && tgt->y <= self->v520.y + h) return 1;
        }
    }
    return 0;
}
