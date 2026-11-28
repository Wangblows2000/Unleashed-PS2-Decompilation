#include "common.h"
extern "C" void func_004F9400(void* a, void (*f)());
extern "C" void func_004F7240();
struct S12J { void* f0; int f4; char pad[0x70C-8]; int f70c; int f710; int f714; };
extern "C" int func_004F75E0(S12J* s, int a, int b, int c) {
    if (!s->f4) {
        s->f4 = a;
        s->f70c = b;
        s->f710 = c;
        s->f714 = -0x6E;
        func_004F9400(s->f0, func_004F7240);
        return 1;
    }
    return 0;
}
