#include "common.h"
extern "C" const s8* func_00113EA0(void* unused, const s8* s, int* out) {
    if (!s) return 0;
    *out = 0;
    int c;
    for (; (c = *s) != 0; s++) {
        if (c >= '0' && c <= '9') *out = (c - '0') + *out * 10;
        else return s;
    }
    return 0;
}
