#include "common.h"
struct E24 { char b[24]; };
struct E32 { char b[32]; };
struct O { char p0[0x1BC]; E32 a[3]; E24 b[3]; };
extern "C" void func_000DA190(void*);
extern "C" void func_003D7B40(void*);
extern "C" void func_003EA200(O* s) {
    for (u32 i = 0; i < 3; i++) {
        func_000DA190(&s->b[i]);
        func_003D7B40(&s->a[i]);
    }
}
