#include "common.h"
struct E24 { char b[24]; };
struct E32 { char b[32]; };
struct O { char p0[0x1B0]; E32 a[2]; E24 b[2]; char p220[1]; };
extern "C" void func_003D7F00(void*);
extern "C" void func_000DA190(void*);
extern "C" void func_003D7B40(void*);
extern "C" void func_003DA530(O* s) {
    func_003D7F00(s->p220);
    for (int i = 0; i < 2; i++) {
        func_000DA190(&s->b[i]);
        func_003D7B40(&s->a[i]);
    }
}
