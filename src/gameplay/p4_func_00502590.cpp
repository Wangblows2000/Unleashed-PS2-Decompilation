#include "common.h"
typedef void (*CB1)(s32);
typedef void (*CB2)(s32, s32);
extern "C" CB2 D_00873BE4;
extern "C" CB1 D_00873BE8;
extern "C" CB1 D_00873BEC;
extern "C" CB1 D_00873BF0;
extern "C" s32 func_00502480();
extern "C" void func_00502590() {
    s32 r;
    if (func_00502480() < 6) {
        if (D_00873BE8) {
            D_00873BE8(0);
        }
        while ((r = func_00502480()) < 5) {
            if (D_00873BE4) {
                D_00873BE4(r, 0);
            }
        }
        if (D_00873BF0) {
            D_00873BF0(0);
        }
        if (D_00873BEC) {
            D_00873BEC(0);
        }
    }
}
