#include "common.h"
struct Z { s8 v; };
extern "C" int func_001F43C0(Z);
extern "C" int func_001F4580(Z, int, int);
extern "C" int func_0030AC20(int* out, int a, int b) {
    Z z = { 0 };
    if (func_001F43C0(z)) {
        Z z2 = { 0 };
        *out = func_001F4580(z2, a, b);
        return 1;
    }
    return 0;
}
