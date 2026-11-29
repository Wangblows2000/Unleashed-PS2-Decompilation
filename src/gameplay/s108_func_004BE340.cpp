#include "common.h"
extern "C" int func_00364F90();
extern "C" int func_003653E0(int);
extern "C" int func_000FD720(void*);
extern "C" void func_000FD460(void*, int, int, int, int);
extern "C" void func_004BE340(char* s) {
    if (func_003653E0(func_00364F90()) == 3) {
        if (func_000FD720(s + 0x6F8) == 0) func_000FD460(s + 0x6F8, 0xC, 9, 0, 0);
    } else {
        if (func_000FD720(s + 0x6F8) == 0) func_000FD460(s + 0x6F8, 0xC, 0xB, 0, 0);
    }
    if (func_000FD720(s + 0x740) == 0) func_000FD460(s + 0x740, 0x18, 0xB, 0, 0);
}
