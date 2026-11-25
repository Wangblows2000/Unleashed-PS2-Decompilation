// Family template (TENTATIVE): copy three f32 of the parameter block func_@A0@() into this+@N0@/+@N1@/+@N2@: block
// fields +@N3@/+@N4@/+@N5@ when flag is clear, else +@N6@/+@N7@/+@N8@ (the getter is called for each field).
// Generalises w9_copy_params_vec_by_flag.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@();
extern "C" void func_@SELF@(u8* self, s32 flag) {
    if (!flag) {
        *(f32*)(self + @N0@) = *(f32*)(func_@A0@() + @N3@);
        *(f32*)(self + @N1@) = *(f32*)(func_@A0@() + @N4@);
        *(f32*)(self + @N2@) = *(f32*)(func_@A0@() + @N5@);
    } else {
        *(f32*)(self + @N0@) = *(f32*)(func_@A0@() + @N6@);
        *(f32*)(self + @N1@) = *(f32*)(func_@A0@() + @N7@);
        *(f32*)(self + @N2@) = *(f32*)(func_@A0@() + @N8@);
    }
}
