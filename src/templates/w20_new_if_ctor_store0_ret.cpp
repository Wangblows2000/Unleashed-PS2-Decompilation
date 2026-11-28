// Family template: p = operator new(@N0@); if (p) func_@A0@(p, a); self->p0 = p; return self. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_000D6BD0(unsigned n);
extern "C" void func_@A0@(void* p, void* a);
struct W20W_@SELF@ { void* p; };
extern "C" W20W_@SELF@* func_@SELF@(W20W_@SELF@* self, void* a) {
    void* p = func_000D6BD0(@N0@);
    if (p) func_@A0@(p, a);
    self->p = p;
    return self;
}
