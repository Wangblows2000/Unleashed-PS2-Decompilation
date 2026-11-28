#include "common.h"
extern "C" char D_007F48F0[], D_007F48B0[];
extern "C" void func_00681230(void*, char*, char*, int);
extern "C" int func_003E4750(void*, int);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002178B0(void*, void*);
extern "C" void func_003E4450(char* s) {
    char buf[0x20];
    for (u32 i = 0; i < 4; i++) {
        func_00681230(buf, D_007F48F0, D_007F48B0, i + 1);
        if (func_003E4750(s, i) == 2) func_00217920(s + 0x4FC, buf);
        else func_002178B0(s + 0x4FC, buf);
    }
}
