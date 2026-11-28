// Family template: p = operator new(@N0@); if (p) p = func_@A0@(p, self); self->p4 = p (word at +4). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_000D6BD0(unsigned n);
extern "C" void* func_@A0@(void* p, void* o);
struct W20W_@SELF@ { u32 a; void* b; };
extern "C" void func_@SELF@(W20W_@SELF@* self) {
    void* p = func_000D6BD0(@N0@);
    if (p) p = func_@A0@(p, self);
    self->b = p;
}
