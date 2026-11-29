/* t12: ENM_NIGH 0x00905CE0, 64 bytes. On a message whose field +0x10 is 1, request mode 0 (forced) and set the flag at +0xBE8; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00905D20(u8* self, s32 mode, s32 b, s32 force);
extern "C" void func_00905CE0(u8* self, u8* msg) {
    if (*(s32*)(msg + 0x10) == 1) {
        func_00905D20(self, 0, 1, 0);
        *(s32*)(self + 0xBE8) = 1;
    }
}
