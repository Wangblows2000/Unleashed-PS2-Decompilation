#include "common.h"
struct S { char pad[0xC0]; char a[0x1A4 - 0xC0]; int f1A4; };
extern "C" void* func_001090D0(S* s, int i);
extern "C" void func_00214DA0(void* p, void* q);
extern "C" void func_002152F0(void* p, void* q);
extern "C" void func_0044A7C0(S* s) {
    if (s->f1A4) {
        func_00214DA0(func_001090D0(s, 0), s->a);
        func_002152F0(func_001090D0(s, 1), s->a);
    }
}
