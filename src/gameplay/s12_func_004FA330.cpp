#include "common.h"
struct S12M { char pad[4]; int a; int b; };
extern "C" int* func_004FA330(S12M* s, int a, int b) {
    int x = a < 0 ? s->a : a;
    int y = b < 0 ? s->b : b;
    int i = x << 4;
    int j = y << 4;
    return (int*)((char*)((char*)s + i) + j + 0x344);
}
