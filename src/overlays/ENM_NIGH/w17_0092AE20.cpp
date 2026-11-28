/* w17: ENM_NIGH 0x0092AE20, 144 bytes. Copy four floats from one of two table rows (selected by a flag) into members; roles TENTATIVE. */
#include "common.h"
extern "C" u8* func_002EF640();
extern "C" void func_0092AE20(u8* self, s32 flag) {
    if (flag != 0) {
        *(f32*)(self + 0xD44) = *(f32*)(func_002EF640() + 0x5C);
        *(f32*)(self + 0xD48) = *(f32*)(func_002EF640() + 0x60);
        *(f32*)(self + 0xD4C) = *(f32*)(func_002EF640() + 0x64);
        *(f32*)(self + 0x10C4) = *(f32*)(func_002EF640() + 0x68);
    } else {
        *(f32*)(self + 0xD44) = *(f32*)(func_002EF640() + 0x4C);
        *(f32*)(self + 0xD48) = *(f32*)(func_002EF640() + 0x50);
        *(f32*)(self + 0xD4C) = *(f32*)(func_002EF640() + 0x54);
        *(f32*)(self + 0x10C4) = *(f32*)(func_002EF640() + 0x58);
    }
}
