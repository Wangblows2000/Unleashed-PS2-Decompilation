#include "common.h"
extern "C" void func_006819D8(void*, void*);
extern "C" void func_000D6BF0(void*);
extern char D_007A6E18[];
struct S { int f0; char p[0xC]; int f10, f14, f18, f1C, f20, f24, f28, f2C, f30; char q[0x10]; int f44, f48; };
static inline void init(S* s) {
    if (s) {
        s->f0 = 0; s->f10 = 0; s->f14 = 0; s->f18 = 0; s->f24 = 0; s->f20 = 0; s->f28 = 0; s->f1C = 0;
        s->f44 = 0; s->f48 = 0; s->f2C = 0;
        s->f30 = 0;
        func_006819D8((char*)s + 0x4C, D_007A6E18);
    }
}
extern "C" S* func_000E3CC0(S* s, s16 n) {
    if (s) {
        init(s);
        if (n > 0) func_000D6BF0(s);
    }
    return s;
}
