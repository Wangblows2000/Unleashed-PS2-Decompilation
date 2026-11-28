/* w17: ENM_NIGH 0x00960320, 144 bytes. Take a float from one of two table rows selected by a flag, reset a record at +0x10 of the argument, store the float as an integer and a helper result; returns 1; roles TENTATIVE. */
#include "common.h"
extern "C" void func_002F3740(u8* p, s32 a);
extern "C" u8* func_002EE590();
extern "C" u8* func_002EE3E0();
extern "C" s32 func_002F37E0(u8* p);
extern "C" s32 func_00960320(u8* self, u8* arg) {
    f32 v;
    if (*(s32*)(self + 0x9EC) != 0) {
        v = *(f32*)(func_002EE590() + 0x38);
    } else {
        v = *(f32*)(func_002EE3E0() + 0x38);
    }
    func_002F3740(*(u8**)(arg + 0x10), 0);
    *(s32*)(*(u8**)(arg + 0x10) + 4) = 0;
    *(s32*)(*(u8**)(arg + 0x10) + 8) = (s32)v;
    *(s32*)(*(u8**)(arg + 0x10) + 0xC) = func_002F37E0(self + 0xC10);
    return 1;
}
