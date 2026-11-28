/*
 * func_000DBEB0 -- SLUS_218.46, 0x000DBEB0, 92 bytes. Names are placeholders.
 * if self->0x14: func_000D6700(self->0x14), clear it; if self->0x10: func_000D6700(self->0x10), clear it; clear self->4, 8, 0xC.
 * TENTATIVE: parameter type; meaning of fields.
 */
#include "common.h"
extern "C" void func_000D6700(void* p);
struct H1DBEB0 {
    void* f0;
    void* f4;
    void* f8;
    void* fC;
    void* f10;
    void* f14;
};
extern "C" void func_000DBEB0(H1DBEB0* s) {
    if (s->f14 != 0) {
        func_000D6700(s->f14);
        s->f14 = 0;
    }
    if (s->f10 != 0) {
        func_000D6700(s->f10);
        s->f10 = 0;
    }
    s->f4 = 0;
    s->f8 = 0;
    s->fC = 0;
}
