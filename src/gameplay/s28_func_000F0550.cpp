#include "common.h"
struct A { char pad[0x5C]; s32 n; };
extern "C" s32 func_000E77B0();
extern "C" s32 func_000F0130(void* a, s32 b);
extern "C" s32 func_000F01E0(void* a, s32 b);
extern "C" void* func_000ED090(void* out, s32 x);
extern "C" void func_0025A300(void* p, s32 a, s32 b, s32 c, void* d, s32 e);
extern "C" s32 func_0025A3E0(void* p);
extern "C" u8 func_000F0550(A* a, s32 b) {
    if (a->n == 0) {
        s32 s2 = func_000E77B0();
        s32 s1 = func_000F0130(a, b);
        char out[0x40];
        func_0025A300((char*)a + 0x6EC, s2, b, s1, func_000ED090(out, func_000F01E0(a, b)), 1);
        a->n = a->n + 1;
    } else {
        return func_0025A3E0((char*)a + 0x6EC);
    }
    return 0;
}
