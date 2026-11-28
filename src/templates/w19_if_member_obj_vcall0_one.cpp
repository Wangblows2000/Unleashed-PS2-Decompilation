// Family template: if (s && &s->o && s->o) s->o->vfn0(1) where o is at +4 and the pointer arg is unused. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19O_@SELF@ { virtual void v0(s32 f); };
struct W19S_@SELF@ { s32 x; W19O_@SELF@* o; };
extern "C" void func_@SELF@(void* u, W19S_@SELF@* s) {
    if (s) {
        if (&s->o) {
            if (s->o) s->o->v0(1);
        }
    }
}
