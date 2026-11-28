#include "common.h"
extern "C" s32 func_000E7D50(void* p);
extern "C" s32 func_000E7490(void* p);
extern "C" void func_000FDA10(void* p, s32 n);
extern char D_0087F7B0[];
extern "C" void func_000EFFB0(char* a) {
    if (func_000E7D50(D_0087F7B0) == 1 && func_000E7490(D_0087F7B0) != 0x58 && func_000E7490(D_0087F7B0) != 0x57) {
        func_000FDA10(a + 0x17C, 5);
    } else if (func_000E7490(D_0087F7B0) == 0x2E) {
        func_000FDA10(a + 0x7B0, 1);
    } else {
        func_000FDA10(a + 0xCC, 3);
    }
}
