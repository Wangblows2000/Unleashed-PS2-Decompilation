#include "common.h"
extern "C" void func_0028DF20(void* p);
struct S12I { char pad[0x14]; void* f14; int f18; };
extern "C" void func_004F6930(S12I* s) {
    if (s->f14) {
        func_0028DF20(s->f14);
        s->f14 = 0;
    }
    s->f18 = 0;
}
