#include "common.h"
struct Z { s8 v; };
extern "C" int func_001F4300(Z);
extern "C" int sq_getinteger_Wrapper4(Z, int, int);
extern "C" int func_0030ADE0(int* out, int a, int b) {
    Z z = { 0 };
    if (func_001F4300(z)) {
        Z z2 = { 0 };
        *out = sq_getinteger_Wrapper4(z2, a, b);
        return 1;
    }
    return 0;
}
