#include "common.h"
struct Z { s8 v; };
extern "C" int func_001F4330(Z);
extern "C" int sq_getinteger_Wrapper5(Z, int, int);
extern "C" int func_0030AD70(int* out, int a, int b) {
    Z z = { 0 };
    if (func_001F4330(z)) {
        Z z2 = { 0 };
        *out = sq_getinteger_Wrapper5(z2, a, b);
        return 1;
    }
    return 0;
}
