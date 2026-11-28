#include "common.h"
extern "C" void func_001F8130(void*, int);
extern "C" void func_00403A50(void*, int, int, int);
extern "C" void* D_008735EC;
struct S { void* a; int b; int c; };
extern "C" void func_002FB200(S* s) {
    if (s->a) {
        if (s->b <= 0 && s->c == 1) {
            func_001F8130(s->a, 0);
            s->a = 0;
            s->c = 0;
            if (D_008735EC) func_00403A50(D_008735EC, 0, 1, -1);
        }
    }
}
