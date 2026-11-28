#include "common.h"
extern "C" int func_003D4FD0(int a, int b, int c, int d, int e, int f);
extern "C" int func_003D5460(int a, int b, int c, int d, int e, int f, int g) {
    int r = func_003D4FD0(a, b, c, d, e, g);
    if (r) return r;
    r = func_003D4FD0(a, b, e, f, c, g);
    if (r) return r;
    return 0;
}
