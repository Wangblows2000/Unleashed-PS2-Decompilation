#include "common.h"
extern "C" f32 func_001F7E30();
extern "C" void func_003D80C0(void* p, f32 f);
extern "C" int func_003D8530(void* p);
extern "C" void func_004DE790(char* s) {
    func_003D80C0(s + 0x1DC, func_001F7E30());
    if (!func_003D8530(s + 0x1DC)) {
        s[0x204] = 2;
        s[0x205] = 0;
    }
}
