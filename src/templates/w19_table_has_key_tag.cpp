// Family template: o = self->o(+N0); f(o); return any(o->tab(+N1)[i].key == key for i < o->n(+N2)) with stride 16. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Ent_@SELF@ { s32 key; s32 a, b, c; };
struct W19Obj_@SELF@ { u8 pad[@N1@]; W19Ent_@SELF@* tab; };
struct W19S_@SELF@ { u8 pad[@N0@]; W19Obj_@SELF@* o; };
extern "C" void func_@A0@(W19Obj_@SELF@*);
struct W19Tag_@SELF@ { };
static inline s8 has(W19Tag_@SELF@ t, W19Obj_@SELF@* o, s32 key) {
    for (s32 i = 0; i < *(s32*)((u8*)o + @N2@); i++) {
        if (o->tab[i].key == key) return 1;
    }
    return 0;
}
extern "C" s32 func_@SELF@(W19S_@SELF@* self, s32 key) {
    W19Obj_@SELF@* o = self->o;
    func_@A0@(o);
    return has(W19Tag_@SELF@(), o, key) != 0;
}
