// Family template: as w17_guard_handle_change, but with three int arguments: if (self->h@N0@) { if (c==0 && a ==
// func_@A0@(h)) return; func_@A1@(self,a); self u8 +@N1@ = 0; func_@A2@(h,a,b,0,f); }. TENTATIVE roles. 140 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
s32 func_@A0@(void* h);
void func_@A2@(void* h, s32 a, s32 b, s32 c, f32 f);
}
struct W17Obj_@SELF@ {
    u8 unk0[@N0@];
    void* unkH;
};
extern "C" void func_@A1@(W17Obj_@SELF@* o, s32 a);
extern "C" void func_@SELF@(W17Obj_@SELF@* o, s32 a, s32 b, s32 c, f32 f) {
    if (o->unkH != 0) {
        if (c == 0) {
            if (a == func_@A0@(o->unkH)) {
                return;
            }
        }
        func_@A1@(o, a);
        ((u8*)o)[@N1@] = 0;
        func_@A2@(o->unkH, a, b, 0, f);
    }
}
