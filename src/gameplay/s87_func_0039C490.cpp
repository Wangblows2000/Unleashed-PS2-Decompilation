#include "common.h"
struct A { char pad0[4]; int f4; char pad[0xF0 - 8]; int fF0; };
struct O { char pad[0x13C]; u8* p; };
extern "C" void func_00529110(char* d, int a, int b, int c);
extern "C" void func_005182E0(char* a, char* b);
extern "C" int func_0039C490(O* self, char* dst, A* a) {
    int v;
    if (self->p && a && (v = a->fF0)) {
        func_00529110(dst, a->f4, v, 0);
        u8* p = self->p;
        int i = 0;
        goto test;
    body:
        if (*p != 0xFF) func_005182E0(dst + ((*p & 0xFF) << 6), dst + (i << 6));
        i++;
        p++;
    test:
        if (*p != 0xFE) goto body;
        return 1;
    }
    return 0;
}
