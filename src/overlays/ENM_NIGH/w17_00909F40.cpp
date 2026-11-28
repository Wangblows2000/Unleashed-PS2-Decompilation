/* w17: ENM_NIGH 0x00909F40, 148 bytes. Set a default 0.5 scale, call a helper with 7, then override the scale for four mode values (switch); roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_00870654;
extern "C" void func_0039C140(u8* p, s32 a);
extern "C" void func_00909F40(u8* self, s32 mode) {
    *(f32*)(self + 0xD70) = 0.5f;
    func_0039C140(*(u8**)(self + 0x594), 7);
    switch (mode) {
    case 0xE: *(f32*)(self + 0xD70) = 1.0f; break;
    case 0x10: *(f32*)(self + 0xD70) = 1.0f; break;
    case 0x11: *(f32*)(self + 0xD70) = D_00870654; break;
    case 0x12: *(f32*)(self + 0xD70) = D_00870654; break;
    }
}
