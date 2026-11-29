#include "common.h"
struct S_00107DC0 { int a; f32 b; f32 c; int d; f32 e; int f; f32 g; int h; };
struct O_00107DC0 { char pad[0x50]; S_00107DC0 s; };
static inline void clr(void* p) {
    char* c = (char*)p;
    u32 n = 32;
    if (c) {
        do {
            *c = 0;
            n--;
            c++;
        } while (n);
    }
}
extern "C" void func_00107DC0(O_00107DC0* o) {
    S_00107DC0 t;
    clr(&t);
    o->s = t;
}
