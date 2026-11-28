// Family template: k = i + *(int*)((u8*)self + @N0@); v = k < 0 ? D_@A0@ : self->tbl[k] (tbl at +@N1@); if (v < 0) v = D_@A0@
// (gp int default); func_@A2@(func_@A1@(), *(int*)((u8*)self + @N2@), v). Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" int D_@A0@;
extern "C" void* func_@A1@();
extern "C" void func_@A2@(void* p, int a, int b);
struct W20S_@SELF@ { u8 pad[@N1@]; int tbl[1]; };
extern "C" void func_@SELF@(W20S_@SELF@* self, int i) {
    int k = i + *(int*)((u8*)self + @N0@);
    int v;
    if (k < 0) v = D_@A0@;
    else {
        v = self->tbl[k];
        if (v < 0) v = D_@A0@;
    }
    func_@A2@(func_@A1@(), *(int*)((u8*)self + @N2@), v);
}
