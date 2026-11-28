/* w17: ENM_NIGH 0x008D2EE0, 180 bytes. Two-way state update: when the argument is set, query a helper with a float and two flags chosen by the mode at +0x9E8 and record the result (with a small-result flag at +0xA13); otherwise call a second helper with a mode flag and reset the state to 4; returns 1; roles TENTATIVE. */
#include "common.h"
extern "C" s32 func_002F8A20(u8* s, f32 f, s32 a, s32 b);
extern "C" void func_002F8AA0(u8* self, s32 a);
extern "C" s32 func_008D2EE0(u8* self, s32 on) {
    if (on) {
        s32 r;
        if (*(s32*)(self + 0x9E8) == 1) {
            r = func_002F8A20(self, *(f32*)(self + 0xA64), 0, 1);
        } else {
            r = func_002F8A20(self, 1.0f, 1, 0);
        }
        if (r < 4) {
            *(u8*)(self + 0xA13) = 1;
            *(s32*)(self + 0xA2C) = 0;
        } else {
            *(u8*)(self + 0xA13) = 0;
        }
        *(s32*)(self + 0xA24) = r;
        *(s32*)(self + 0x1054) = 0;
    } else {
        if (*(s32*)(self + 0x9E8) == 1) {
            func_002F8AA0(self, 1);
        } else {
            func_002F8AA0(self, 0);
        }
        *(u8*)(self + 0xA13) = 0;
        *(s32*)(self + 0xA24) = 4;
    }
    return 1;
}
