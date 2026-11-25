// Family template (TENTATIVE): if func_@A0@(this): unk@N0@ += dt; if unk@N0@ >= unk@N1@ then byte +@N2@ = 1,
// byte +@N3@ = 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self);
extern "C" void func_@SELF@(u8* self, f32 dt) {
    if (func_@A0@(self)) {
        *(f32*)(self + @N0@) += dt;
        if (*(f32*)(self + @N0@) >= *(f32*)(self + @N1@)) {
            self[@N2@] = 1;
            self[@N3@] = 0;
        }
    }
}
