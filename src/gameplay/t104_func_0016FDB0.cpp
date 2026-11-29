#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" char D_007C2DD0[];
extern "C" void* func_00168CE0();
extern "C" s32 func_001856C0(void* o, s32 n);
extern "C" C_0084A2C0 func_00183720(void* o);
extern "C" f32 func_00182EB0(void* o);
extern "C" f32 func_001F93B0(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_00184270(void* o);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 s);
extern "C" void func_001F92E0(C_0084A2C0* d, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_001842C0(void* o);
extern "C" C_0084A2C0 func_001835D0(void* o);
extern "C" f32 func_001F9300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_00182FA0(void* o);
extern "C" f32 func_00182F00(void* o);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0& v);
extern "C" f32 func_0017F480(void* o);
extern "C" void func_001834F0(void* o, const C_0084A2C0& v, f32 s);
extern "C" s32 func_0016FDB0() {
    void* o = func_00168CE0();
    if (!func_001856C0(o, 7)) {
        C_0084A2C0 vel(*(C_0084A2C0*)D_007C2DD0);
        f32 s = func_00182EB0(o) * func_001F93B0(func_00183720(o));
        func_001F92E0(&vel, func_0016F6D0(func_00184270(o), -s));
        {
            C_0084A2C0 b = func_001842C0(o);
            C_0084A2C0 c = func_001835D0(o);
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
