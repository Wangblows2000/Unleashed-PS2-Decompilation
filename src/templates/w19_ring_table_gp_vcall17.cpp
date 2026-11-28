// Family template: G0 = f(&O); if (g(&O) == N1) { ++cnt; if (cnt<0) cnt=0; if (W19CNT > N2-1) cnt=0; G0 = (s8)T[cnt]; } h(&O, g(&O)); G1 = G0; self->vfn17(). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern s32 D_@A1@;
extern s32 D_@A2@;
extern s8 D_@A3@[];
extern "C" s32 func_@A4@(void*);
extern "C" s32 func_@A5@(void*);
extern "C" void func_@A6@(void*, s32);
struct C_@SELF@ { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); u8 pad[@N0@ - 4]; s32 cnt; };
extern "C" void func_@SELF@(C_@SELF@* self) {
#define W19CNT (self->cnt)
    D_@A1@ = func_@A4@(D_@A0@);
    if (func_@A5@(D_@A0@) == @N1@) {
        W19CNT++;
        if (W19CNT < 0) W19CNT = 0;
        if (W19CNT > @N2@ - 1) W19CNT = 0;
        D_@A1@ = D_@A3@[W19CNT];
    }
    func_@A6@(D_@A0@, func_@A5@(D_@A0@));
    D_@A2@ = D_@A1@;
    self->v17();
}
