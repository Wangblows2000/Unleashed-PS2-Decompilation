#include "common.h"
struct Z { s8 v; };
extern "C" int func_001F4390(Z);
extern "C" int func_001F4550(Z, int, int);
extern "C" int func_0030AC90(int* out, int a, int b) {
    Z z = { 0 };
    if (func_001F4390(z)) {
        Z z2 = { 0 };
        *out = func_001F4550(z2, a, b);
        return 1;
    }
    return 0;
}
