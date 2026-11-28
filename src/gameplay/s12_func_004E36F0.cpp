#include "common.h"
extern "C" int func_004E3800(void* p, int a);
extern "C" int func_004E37D0(void* p, int a);
extern "C" void func_004E3A20(void* p, int a);
extern "C" void func_004E39E0(void* p, int a);
extern "C" void func_004E36F0(int* s) {
    if (func_004E37D0(s, s[3])) {
        if (func_004E3800(s, 0x40000)) func_004E3A20(s, 1);
        else func_004E39E0(s, 0);
    }
}
