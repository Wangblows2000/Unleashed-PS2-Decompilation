// Family template: if (self->h@N0@) { if (c==0 && a == func_@A0@(h)) return; func_@A1@(self,a); func_@A2@(h,a,b,d,f); }
// TENTATIVE roles (layout from the code). 148 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
struct W17Obj_@SELF@ {
    u8 unk0[@N0@];
    void* unkH;
};
extern "C" {
s32 func_@A0@(void* h);
void func_@A1@(W17Obj_@SELF@* o, s32 a);
void func_@A2@(void* h, s32 a, s32 b, s32 c, f32 f);
}
extern "C" void func_@SELF@(W17Obj_@SELF@* o, s32 a, s32 b, s32 c, s32 d, f32 f) {
    if (o->unkH != 0) {
        if (c == 0) {
            if (a == func_@A0@(o->unkH)) {
                return;
            }
        }
        func_@A1@(o, a);
        func_@A2@(o->unkH, a, b, d, f);
    }
}
