#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" f32 func_001F93B0(const C_0084A2C0&);
extern "C" int func_003ED6F0(char* s, f32 dt) {
    u32 m = *(u32*)(s + 0x40) | 1;
    *(u32*)(s + 0x40) = m;
    if ((m & 0x1F) != 0x1F) return 0;
    u32 idx = *(u32*)(s + 0x48);
    C_0084A2C0 acc(0.0f, 0.0f, 0.0f);
    int k = 0;
    do {
        C_0084A2C0* arr = (C_0084A2C0*)s;
        u32 n = (idx - 1) & 3;
        func_000DB420(acc, func_000ED2F0(arr[idx], arr[n]));
        idx = n;
        k++;
    } while (k < 3);
    s32 b = 0;
    if (func_001F93B0(acc) < 0.00249999971f) b = 1;
    if (b) {
        f32 t = *(f32*)(s + 0x44) + dt;
        *(f32*)(s + 0x44) = t;
        if (t > 0.4f) return 1;
    } else {
        *(f32*)(s + 0x44) = 0.0f;
    }
    return 0;
}
