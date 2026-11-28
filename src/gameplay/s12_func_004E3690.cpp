#include "common.h"
extern "C" int func_004E3800(void* p, int a);
extern "C" int func_004E37D0(void* p, int a);
extern "C" void func_004E3A20(void* p, int a);
extern "C" void func_004E39E0(void* p, int a);
extern "C" void func_004E3690(int* s) {
    if (func_004E3800(s, 0x100000)) {
        func_004E3A20(s, 1);
    } else if (func_004E37D0(s, s[3])) {
        func_004E39E0(s, 1);
    }
}
