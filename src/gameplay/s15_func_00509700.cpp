#include "common.h"
extern "C" void func_0051F1E0(void* p);
struct S { int w0; int w4; void* p8; };
extern "C" void func_00509700(S* s) {
    if (s->p8) { func_0051F1E0(s->p8); s->p8 = 0; s->w4 = 0; }
}
