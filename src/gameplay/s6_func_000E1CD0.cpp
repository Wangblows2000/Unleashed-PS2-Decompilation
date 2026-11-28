#include "common.h"
extern "C" int func_000E1FB0(void*, int);
extern "C" int func_0047D8A0();
extern "C" s8 func_0047DB40(int);
extern "C" void func_00502A80(void*);
struct S { char pad[0xC00]; u8 f[1]; };
extern "C" void func_000E1CD0(char* s, int i) {
    if (func_000E1FB0(s, i)) {
        if (*(u8*)((int)i + (int)s + 0xC00) == 1) {
            int r = func_0047D8A0();
            if (func_0047DB40(r) == 1) func_00502A80(s + i * 0x300);
        }
    }
}
