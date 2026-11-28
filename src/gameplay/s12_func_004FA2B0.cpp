#include "common.h"
struct S12M { char pad[4]; int a; int b; };
extern "C" u8 func_004FA2B0(S12M* s, int a, int b) {
    int x = a < 0 ? s->a : a;
    int y = b < 0 ? s->b : b;
    int i = x << 4;
    int j = y << 4;
    return *(u8*)(j + (i + (int)s) + 0x34C);
}
