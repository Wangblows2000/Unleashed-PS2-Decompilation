#include "common.h"
extern "C" int func_000E7D50(void*);
extern "C" int func_000E7490(void*);
extern "C" void func_000FDA10(void*, int);
extern char D_0087F7B0[];
extern "C" void func_000F0060(char* s) {
    if (func_000E7D50(D_0087F7B0) == 1 && func_000E7490(D_0087F7B0) != 0x58 && func_000E7490(D_0087F7B0) != 0x57) {
        func_000FDA10(s + 0x17C, 6);
    } else {
        func_000FDA10(s + 0xCC, 4);
    }
}
