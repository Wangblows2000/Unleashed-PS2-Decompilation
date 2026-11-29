#include "common.h"
extern "C" int func_00681AF0(const char* s);
extern "C" int func_00681DD8(const char* a, const char* b, int n);
extern "C" int func_0038D730(const char* str, const char* pat) {
    const char* s = str;
    int i;
    int len = func_00681AF0(pat);
    for (i = 0; i < 0x40 && *s != 0; i++, s++) {
        if (func_00681DD8(s, pat, len) == 0) return 1;
    }
    return 0;
}
