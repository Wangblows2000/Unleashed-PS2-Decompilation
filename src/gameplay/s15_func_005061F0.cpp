#include "common.h"
extern "C" void func_000D6700(void* p);
extern "C" void func_0051F1E0(void* p);
struct S { void* p0; char pad[0x6C]; int w70; void* p74; };
extern "C" void func_005061F0(void* unused, S* s) {
    if (s->p74) { func_000D6700(s->p74); s->p74 = 0; }
    s->w70 = 0;
    if (s->p0) func_0051F1E0(s->p0);
}
