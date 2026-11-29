/* t12: ENM_NIGH 0x00905DE0, 60 bytes. Set the blend rate at +0xBAC to 0.5, or 0.25 for modes 7 and 8; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00905DE0(u8* self, s32 mode) {
    *(f32*)(self + 0xBAC) = 0.5f;
    switch (mode) {
    case 8: *(f32*)(self + 0xBAC) = 0.25f; break;
    case 7: *(f32*)(self + 0xBAC) = 0.25f; break;
    }
}
