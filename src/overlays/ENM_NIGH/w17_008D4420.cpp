/* w17: ENM_NIGH 0x008D4420, 68 bytes. Pick a mode 0..3 from two owner flags, tail-call with fields; roles TENTATIVE. */
#include "common.h"
extern "C" void func_0041B9C0(s32 a, u8* b, s32 c, s32 d, s8 e);
extern "C" void func_008D4420(u8* self) {
    s32 k;
    if (*(s32*)(self + 0x9E8) == 0) {
        if (*(s32*)(self + 0xA00) == 0) k = 0; else k = 1;
    } else {
        if (*(s32*)(self + 0xA00) == 0) k = 2; else k = 3;
    }
    func_0041B9C0(k, self + 0x520, *(s32*)(self + 0x9D8), 0, *(s8*)(self + 0x1036));
}
