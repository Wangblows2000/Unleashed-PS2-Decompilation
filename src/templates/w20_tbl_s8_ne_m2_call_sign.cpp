// Family template: if ((s8)self->tbl@N0@[a->i18 * 2 + 1] != -2) func_@A2@(a, a->i1C >= 0 ? D_@A0@ : D_@A1@).
// Table pointer at self+@N0@, index fields at a+0x18 / a+0x1C. Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[], D_@A1@[];
extern "C" void func_@A2@(void* a, void* s);
struct W20A_@SELF@ { u8 pad[0x18]; int i18; int i1C; };
struct W20S_@SELF@ { u8 pad[@N0@]; s8* tbl; };
extern "C" void func_@SELF@(W20S_@SELF@* self, W20A_@SELF@* a) {
    if (self->tbl[a->i18 * 2 + 1] != -2) {
        if (a->i1C >= 0) func_@A2@(a, D_@A0@);
        else func_@A2@(a, D_@A1@);
    }
}
