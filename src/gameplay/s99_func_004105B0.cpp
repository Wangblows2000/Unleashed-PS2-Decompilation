#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" void func_00119170(void*, int, int*);
extern "C" void func_000E1FE0(int);
extern "C" int func_004105B0(void* self, void* a) {
    int n = func_00119AD0(a);
    if (n == 2) {
        int x = 0;
        if (n >= 2) func_00119170(a, 2, &x);
        switch (x) {
        case 0: func_000E1FE0(0); break;
        case 1: func_000E1FE0(1); break;
        case 2: func_000E1FE0(2); break;
        }
        return 0;
    }
    return -1;
}
