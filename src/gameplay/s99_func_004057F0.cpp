#include "common.h"
extern "C" void func_0067EB10(void*, void*, int);
extern "C" int func_004057F0(char* self, int* dst, int rem) {
    int total = 0;
    char* e = *(char**)(self + 0xE4);
    for (int i = 0; i < *(int*)(self + 0xE0); i++, e += 0x50) {
        if (*(int*)(e + 4) == 1) {
            if (*(int*)(e + 0xC) < rem)
                func_0067EB10(dst, e + 0x10, *(int*)(e + 0xC) << 2);
            total += *(int*)(e + 0xC);
            rem -= *(int*)(e + 0xC);
            dst += *(int*)(e + 0xC);
        }
    }
    return total;
}
