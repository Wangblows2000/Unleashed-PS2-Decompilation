#include "common.h"
extern "C" {
int func_006A29F8(int);
int func_006A2370(int, int, int);
int func_006A2D00(int);
void func_006A62F8();
struct S116I { char pad[0x50]; int h; };
int func_00502080(int a0, int a1, S116I* a2, int a3) {
    if (a3) {
        int w = func_006A29F8(a2->h);
        func_006A2370(a2->h, w, a0);
        return 1;
    }
    int v = func_006A29F8(a2->h);
    int r = func_006A2370(a2->h, v, a0);
    for (;;) {
        if (func_006A2D00(a2->h) == 3) break;
        func_006A62F8();
    }
    if (r > 0) return (a1 + 0x1F) & ~0x1F;
    return -1;
}
}
