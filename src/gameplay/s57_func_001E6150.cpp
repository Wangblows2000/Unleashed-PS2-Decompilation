#include "common.h"
extern "C" int func_001E6A50(void*);
extern "C" void func_001E6220(void*, int, void*, f32);
extern "C" void func_001E6150(char* s, int a) {
    if (func_001E6A50(s)) {
        int m = *(int*)(s + 0x113C);
        if (m == 1) {
            f32 f = *(f32*)(s + 0x116C);
            func_001E6220(s, a, s + 0x11B0, -f / 2.0f);
            func_001E6220(s, a, s + 0x11C0, *(f32*)(s + 0x116C) / 2.0f);
        } else if (m == 0) {
            func_001E6220(s, a, s + 0x11D0, 0.0f);
        }
    }
}
