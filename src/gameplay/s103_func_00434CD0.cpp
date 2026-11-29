#include "common.h"
extern "C" int D_007F9AF0[];
extern "C" char* func_001F7D20(int);
extern "C" char* func_000FDA10(char*, int);
extern "C" void func_003D7B70(char*, int, int);
extern "C" void func_000DA540(char*, char*, char*);
extern "C" void func_00434CD0(char* self) {
    char* x = func_001F7D20(D_007F9AF0[*(int*)(self + 0x1A0)]);
    unsigned i = 0;
    do {
        int a = *(int*)(func_000FDA10(func_000FDA10(x, 0), i) + 0x14);
        char* p = self + (i << 5) + 0x1A8;
        func_003D7B70(p, a, 0);
        func_000DA540(self + 0x248, p, func_000FDA10(x, 1));
        i++;
    } while (i < 5);
}
