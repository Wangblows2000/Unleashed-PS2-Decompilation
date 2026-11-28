#include "common.h"
extern "C" int func_000E1FB0(char* a, int b, int c, int d);
extern "C" int func_0047D8A0();
extern "C" s8 func_0047DB40(int x);
extern "C" void func_00502B90(char* p, int c, int d);
extern "C" void func_000E1E50(char* a, int b, int c, int d) {
    if (func_000E1FB0(a, b, c, d)) {
        if (*(u8*)(b + (int)a + 0xC00) == 1) {
            if (func_0047DB40(func_0047D8A0()) == 1) {
                func_00502B90(a + b * 0x300, c, d);
            }
        }
    }
}
