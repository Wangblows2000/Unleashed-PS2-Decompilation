// Family template: for (i = self->n(+N0) - 1; i >= 0; i--) (*(Ent**)(self+N1))[i].o->vfn3(b); stride 8. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@SELF@ { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* b); };
struct W19Ent_@SELF@ { C_@SELF@* o; s32 x; };
struct W19S_@SELF@ { u8 pad[@N0@]; s32 n; };
extern "C" void func_@SELF@(W19S_@SELF@* self, void* b) {
    for (s32 i = self->n - 1; i >= 0; i--) (*(W19Ent_@SELF@**)((u8*)self + @N1@))[i].o->v3(b);
}
