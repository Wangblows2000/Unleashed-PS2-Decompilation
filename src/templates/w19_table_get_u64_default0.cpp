// Family template: o = self->o(+N0); f(o); for i < o->n(+N2): if (o->tab(+N1)[i].key == key) return tab[i].val(u64 @+8); return R() (zero). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19R_@SELF@ { u64 v; W19R_@SELF@() : v(0) {} };
struct W19Ent_@SELF@ { s32 key; s32 a; W19R_@SELF@ val; };
struct W19Obj_@SELF@ { u8 pad[@N1@]; W19Ent_@SELF@* tab; };
struct W19S_@SELF@ { u8 pad[@N0@]; W19Obj_@SELF@* o; };
extern "C" void func_@A0@(W19Obj_@SELF@*);
extern "C" W19R_@SELF@ func_@SELF@(W19S_@SELF@* self, s32 key) {
    W19Obj_@SELF@* o = self->o;
    func_@A0@(o);
    for (s32 i = 0; i < *(s32*)((u8*)o + @N2@); i++) {
        if (o->tab[i].key == key) return o->tab[i].val;
    }
    W19R_@SELF@ z;
    return z;
}
