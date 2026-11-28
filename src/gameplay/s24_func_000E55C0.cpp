#include "common.h"
extern "C" int func_00681AF0(char* s);
extern "C" char* func_000E55C0(char* s, int upper) {
    int n = func_00681AF0(s);
    int i;
    if (upper) {
        for (i = 0; i < n; i++) {
            char* p = s + i;
            if (*p >= 0x61 && *p < 0x7B) *p = *p - 0x20;
            if (*p == 0) break;
        }
    } else {
        for (i = 0; i < n; i++) {
            char* p = s + i;
            if (*p >= 0x41 && *p < 0x5B) *p = *p + 0x20;
            if (*p == 0) break;
        }
    }
    return s;
}
