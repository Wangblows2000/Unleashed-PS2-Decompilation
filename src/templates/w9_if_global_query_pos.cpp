// Family template (TENTATIVE): if the global word D_@A0@ is set: func_@A1@(arg, this + @N0@, 0, 0, 0.0f).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
extern u32 D_@A0@;
s32 func_@A1@(void* a, void* pos, s32 b, s32 c, f32 t);
}
extern "C" void func_@SELF@(u8* self, void* arg) {
    if (D_@A0@) {
        func_@A1@(arg, self + @N0@, 0, 0, 0.0f);
    }
}
