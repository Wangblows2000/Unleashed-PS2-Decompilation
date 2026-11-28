#include "common.h"
extern "C" char D_007F48F8[], D_007F4B30[];
extern "C" int func_002173B0(void*, char*);
extern "C" int func_00217440(void*, char*, char*);
extern "C" void func_00218350(void*, char*, int);
extern "C" void func_002178B0(void*, char*);
extern "C" int func_00364F90();
extern "C" void func_00365470(int, int);
extern "C" void func_003DF580(char* s) {
    if (func_002173B0(s + 0x4FC, D_007F48F8)) {
        if (func_00217440(s + 0x4FC, D_007F48F8, D_007F4B30)) {
            func_00218350(s + 0x4FC, D_007F48F8, 0);
            func_002178B0(s + 0x4FC, D_007F48F8);
            func_00365470(func_00364F90(), 0x22);
        }
    }
}
