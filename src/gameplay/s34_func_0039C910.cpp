#include "common.h"
extern "C" void func_0039C9A0(void* t);
extern "C" void func_00399FB0(void* p);
extern "C" void func_00440F40(void* a, u32 b, void* c, s32 d);
extern "C" void func_0039C910(char* t, u32 i, char* s, s32 d) {
    u32 n = *(u32*)(t + 0x104);
    s32 c = i < n;
    if (c) {
        func_0039C9A0(t);
        if (*(char**)(s + 0x68) != s + 0x1C) func_00399FB0(s + 0x1C);
        func_00440F40(t + 0x140, i, s, d);
    }
}
