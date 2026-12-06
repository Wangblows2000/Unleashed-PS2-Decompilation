#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern "C" char D_007C2DD0[];
extern "C" void* func_00168CE0();
extern "C" s32 func_001856C0(void* o, s32 n);
extern "C" CVector func_00183720(void* o);
extern "C" f32 func_00182EB0(void* o);
extern "C" f32 func_001F93B0(const CVector& v);
extern "C" CVector func_00184270(void* o);
extern "C" CVector func_0016F6D0(const CVector& v, f32 s);
extern "C" void func_001F92E0(CVector* d, const CVector& v);
extern "C" CVector func_001842C0(void* o);
extern "C" CVector func_001835D0(void* o);
extern "C" f32 func_001F9300(const CVector& a, const CVector& b);
extern "C" f32 func_00182FA0(void* o);
extern "C" f32 func_00182F00(void* o);
extern "C" CVector func_0016FF70(const CVector& v);
extern "C" f32 func_0017F480(void* o);
extern "C" void func_001834F0(void* o, const CVector& v, f32 s);
extern "C" s32 func_0016FDB0() {
    void* o = func_00168CE0();
    if (!func_001856C0(o, 7)) {
        CVector vel(*(CVector*)D_007C2DD0);
        f32 s = func_00182EB0(o) * func_001F93B0(func_00183720(o));
        func_001F92E0(&vel, func_0016F6D0(func_00184270(o), -s));
        {
            CVector b = func_001842C0(o);
            CVector c = func_001835D0(o);
            f32 d = func_001F9300(b, c);
            if (d > 0.0f) {
                f32 k = func_00182FA0(o);
                k = k * (d * d);
                func_001F92E0(&vel, func_0016F6D0(func_0016FF70(c), k));
            }
            else {
                f32 k = func_00182F00(o);
                k = k * (d * d);
                func_001F92E0(&vel, func_0016F6D0(c, k));
            }
        }
        func_001834F0(o, vel, func_0017F480(o));
    }
    return 1;
}
