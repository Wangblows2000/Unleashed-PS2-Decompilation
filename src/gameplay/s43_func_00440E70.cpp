#include "common.h"
struct H { int a; int b; };
extern "C" void func_00440EF0();
extern "C" int func_00440DD0(int, int, int);
extern "C" void func_00440E70(H** t, int a, int b, int c) {
    if (*t) {
        if (b == (*t)->b) return;
        func_00440EF0();
    }
    *(int*)t = func_00440DD0(a, b, c);
}
