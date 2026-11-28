#include "common.h"
extern "C" char* func_000FC7F0(int);
extern "C" void func_005182E0(void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" int func_001F7FF0(void* s) {
    char* o = func_000FC7F0(0);
    if (o) {
        char b[0x40];
        func_005182E0(b, *(char**)(o + 0xDC) + 0x100);
        func_001FA490(s, b);
        return 1;
    }
    return 0;
}
