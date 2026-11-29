#include "common.h"
extern "C" s32 func_004AFB30(void*);
extern "C" s32 func_004BD990();
extern "C" s32 func_004BDD20();
extern "C" s32 func_004BE280();
extern "C" void* func_0040E580();
extern "C" s32 func_0040E5E0(void*);
extern "C" s32 func_004AFA00(char* s) {
    s32 r = 0;
    s16 base = func_004AFB30(s);
    s16 m = *(s16*)(s + 0x678);
    if (m == 0) {
        r = (s16)func_004BD990();
    } else if (m == 1) {
        r = (s16)func_004BDD20();
    } else if (m == 2) {
        int n = func_0040E5E0(func_0040E580()) & 0xFFFF;
        r = (s16)(n % 12);
        if (*(u8*)(s + 0x61C)) {
            *(u8*)(s + 0x61C) = 0;
            r = 10;
        }
    } else if (m == 3) {
        r = (s16)func_004BE280();
    }
    if (*(s16*)(s + 0x678) != 2) {
        r = (s16)(r - (s16)(base * 12));
        if (r < 0 || r >= 12) r = 0;
    }
    return r;
}
