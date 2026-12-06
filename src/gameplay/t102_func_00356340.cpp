#include "common.h"
// Squirrel-glue binding (TENTATIVE): 3, 4 or 5 arguments forwarded to func_003462C0 or func_00344CB0.
extern "C" int func_00119AD0(void* L);
extern "C" int func_0030A6E0(int* out, void* L, int i);
extern "C" int func_0030A6F0(int* out, void* L, int i);
extern "C" void func_003462C0(void* self, int key, bool v, int max);
extern "C" void func_00344CB0(void* self, int key, int nth, int idx, bool v);
extern "C" int func_00356340(void* self, void* L) {
    int n = func_00119AD0(L);
    if (n == 3) {
        int a;
        int b;
        if (func_0030A6E0(&a, L, 2) && func_0030A6E0(&b, L, 3)) {
            func_003462C0(self, a, b != 0, -1);
            return 0;
        }
    }
    if (n == 4) {
        int a;
        int b;
        int c;
        if (func_0030A6E0(&a, L, 2) && func_0030A6E0(&b, L, 3) && func_0030A6E0(&c, L, 4)) {
            func_003462C0(self, a, b != 0, c);
            return 0;
        }
    }
    if (n == 5) {
        int a;
        int b;
        int c;
        int d;
        if (func_0030A6F0(&a, L, 2) && func_0030A6F0(&b, L, 3) && func_0030A6F0(&c, L, 4) &&
            func_0030A6E0(&d, L, 5)) {
            func_00344CB0(self, a, b, c, d != 0);
            return 0;
        }
    }
    return -1;
}
