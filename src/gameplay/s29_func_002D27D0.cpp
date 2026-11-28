#include "common.h"
struct R { char pad[0x38]; u16 f38; u8 f3a; };
struct Q { R* r; };
struct T { u8 p0; u8 f1; char pad[2]; Q* q; };
extern "C" void func_002D4380(Q*);
extern "C" void func_000D6BF0(void*);
extern "C" T* func_002D27D0(T* t, short fl) {
    if (t) {
        R* r = t->q->r;
        if (!(u8)(r->f3a & 5)) {
            if ((u16)(r->f38 & 0x2000)) {
                if (!t->f1) func_002D4380(t->q);
            }
        }
        if (fl > 0) func_000D6BF0(t);
    }
    return t;
}
