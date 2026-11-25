// Family template (TENTATIVE): copy three f32 of the parameter block func_@A0@() into this+@N0@/+@N1@/+@N2@:
// fields +0x4C/+0x50/+0x54 when flag is set, else +0x40/+0x44/+0x48 (the getter is called for each field).
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Params {
    u8 unk0[0x40];
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
};
extern "C" W9Params* func_@A0@();
extern "C" void func_@SELF@(u8* self, s32 flag) {
    if (flag) {
        *(f32*)(self + @N0@) = func_@A0@()->unk4C;
        *(f32*)(self + @N1@) = func_@A0@()->unk50;
        *(f32*)(self + @N2@) = func_@A0@()->unk54;
    } else {
        *(f32*)(self + @N0@) = func_@A0@()->unk40;
        *(f32*)(self + @N1@) = func_@A0@()->unk44;
        *(f32*)(self + @N2@) = func_@A0@()->unk48;
    }
}
