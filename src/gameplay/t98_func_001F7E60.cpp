#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" V D_007A7090;
extern "C" void* D_00872F48;
extern "C" s32 D_0087F7C4[];
extern "C" s32 D_0087F7B0[];
extern "C" f32 D_00872F84;
extern "C" void* func_001ED790(void*, s32, s32);
extern "C" V func_0016F6D0(f32, const V&);
extern "C" V func_000DB420(const V&, const V&);
extern "C" char* func_0016C030(void*);
extern "C" s32 func_00167510(void*, void**, f32*, s32);
extern "C" f32 func_00167660(void*);
extern "C" V func_001F7E60() {
    V v = D_007A7090;
    void* r = func_001ED790(D_00872F48, 0, 0);
    s32 m = D_0087F7C4[0];
    if (r) {
        if (m == 0) {
            if (D_0087F7B0[0] == 0x58) {
                func_000DB420(v, func_0016F6D0(2.0f, v));
            } else {
                void* o;
                f32 h;
                f32 y = func_00167510(*(void**)(func_0016C030(r) + 0x114), &o, &h, 2) ? h * func_00167660(o) : D_00872F84;
                func_000DB420(v, V(0.0f, -y, 0.0f));
            }
        } else if (m == 1) {
            func_000DB420(v, func_0016F6D0(2.0f, v));
        }
    }
    return v;
}
