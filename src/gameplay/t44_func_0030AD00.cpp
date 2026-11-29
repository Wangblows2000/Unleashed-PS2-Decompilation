#include "common.h"
struct Z { s8 v; };
extern "C" int func_001F4360(Z);
extern "C" f32 func_001F4520(Z, int, int);
extern "C" int func_0030AD00(f32* out, int a, int b) {
    Z z = { 0 };
    if (func_001F4360(z)) {
        Z z2 = { 0 };
        *out = func_001F4520(z2, a, b);
        return 1;
    }
    return 0;
}
