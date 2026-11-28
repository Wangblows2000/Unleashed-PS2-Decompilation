#include "common.h"
struct S12M { char pad[4]; int a; int b; };
extern "C" void* func_0067ECC8(void* p, int v, int n);
extern "C" void* func_004FA2F0(S12M* s, int a, int b) {
    int x = a < 0 ? s->a : a;
    int y = b < 0 ? s->b : b;
    int i = x << 4;
    int j = y << 4;
    return func_0067ECC8((char*)s + i + j + 0x340, 0, 0x10);
}
