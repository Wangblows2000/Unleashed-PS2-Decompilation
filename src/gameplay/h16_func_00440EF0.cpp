#include "common.h"
struct H440EF0 { void* p0; s32 pad4; void* p8; };
extern "C" void func_004409E0(void* p);
extern "C" void func_000D6700(void* p);
extern "C" void func_00440EF0(H440EF0* s) {
    if (s->p0 != 0) {
        func_004409E0(s->p0);
        s->p0 = 0;
    }
    if (s->p8 != 0) {
        func_000D6700(s->p8);
        s->p8 = 0;
    }
}
