#include "common.h"
extern "C" void func_002178B0(void*, char*);
extern "C" void BasicString_AssignCStr(void*, int);
extern "C" void func_002B9660(char* self, int a) {
    char* o = *(char**)(self + 0x4C);
    void* p = *(void**)(o + 0x10);
    if (p) {
        char* s = o + 0x14;
        char* str = (*(u32*)(o + 0x14) & 1) ? *(char**)(s + 8) : s + 1;
        func_002178B0(p, str);
        BasicString_AssignCStr(*(char**)(self + 0x4C) + 0x14, a);
    }
}
