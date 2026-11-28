// Family template: if (self->u8@0) { if (b && f(b, self+N0)) return 0; if (self->p4) return (self->p4->word@N1 & N2) != 0; } return 0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19P_@SELF@ { u8 pad[@N1@]; u32 w; };
struct W19O_@SELF@ { u8 f; u8 pad[3]; W19P_@SELF@* p; };
extern "C" s32 func_@A0@(void*, void*);
extern "C" s32 func_@SELF@(W19O_@SELF@* self, void* b) {
    if (self->f) {
        if (b && func_@A0@(b, (u8*)self + @N0@)) return 0;
        if (self->p) return (self->p->w & @N2@) != 0;
    }
    return 0;
}
