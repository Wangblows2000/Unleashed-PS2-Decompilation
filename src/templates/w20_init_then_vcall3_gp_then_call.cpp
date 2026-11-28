// Family template: func_@A3@(self, D_@A0@->word@N0@, 1.0f, 0.5f, D_@A1@ (gp float)); func_@A4@(self, 0)->vslot3(D_@A2@);
// func_@A5@(func_@A4@(self, 0), self + @N1@). Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
struct W20Res_@SELF@ { u8 pad[@N0@]; u32 w; };
struct W20Obj_@SELF@ { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a); virtual void v4(); virtual void v5(); };
extern "C" W20Res_@SELF@* D_@A0@;
extern "C" f32 D_@A1@;
extern "C" void* D_@A2@;
extern "C" void func_@A3@(void* self, u32 a, f32 x, f32 y, f32 z);
extern "C" W20Obj_@SELF@* func_@A4@(void* self, int i);
extern "C" void func_@A5@(void* o, void* p);
extern "C" void func_@SELF@(u8* self) {
    func_@A3@(self, D_@A0@->w, 1.0f, 0.5f, D_@A1@);
    func_@A4@(self, 0)->v3(D_@A2@);
    func_@A5@(func_@A4@(self, 0), self + @N1@);
}
