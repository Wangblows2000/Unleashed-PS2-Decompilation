#include "common.h"
struct E8 { s32 a; s32 b; };
struct H { char p[8]; s32 n; };
struct T { s32 on; H* h; char p8[0x14]; E8* e; };
extern "C" void func_003631C0(T* t) {
    if (t->on) {
        E8* e = t->e;
        for (int i = 0; i < t->h->n; i++) {
            e->a = 0;
            e++;
        }
    }
}
