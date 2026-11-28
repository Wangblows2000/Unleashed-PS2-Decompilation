// Family template: if (self->p(+N0) && *p != -1) func_@A0@(self, *p, 0). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19S_@SELF@ { u8 pad[@N0@]; s32* p; };
extern "C" void func_@A0@(void* s, s32 id, s32 z);
extern "C" void func_@SELF@(W19S_@SELF@* s) {
    if (s->p) {
        s32 id = *s->p;
        if (id != -1) func_@A0@(s, id, 0);
    }
}
