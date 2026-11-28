#include "common.h"
struct S12M { char pad[4]; int a; int b; };
extern "C" bool func_004FA270(S12M* s, int a, int b) {
    int x = a < 0 ? s->a : a;
    int y = b < 0 ? s->b : b;
    int i = x << 4;
    int j = y << 4;
    return *(int*)(j + (i + (int)s) + 0x348) == 1;
}
