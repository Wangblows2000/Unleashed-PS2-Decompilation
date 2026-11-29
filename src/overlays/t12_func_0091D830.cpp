/* t12: ENM_NIGH 0x0091D830, 300 bytes. Pick the animation blend rate at +0xD40 for a motion id (default 0.7); roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_008705D0;
extern "C" f32 D_00870654;
extern "C" void func_0091D830(u8* self, s32 id) {
    *(f32*)(self + 0xD40) = D_008705D0;
    switch (id) {
    case 0xA: *(f32*)(self + 0xD40) = 0.5f; break;
    case 0xB: *(f32*)(self + 0xD40) = 0.5f; break;
    case 0xC: *(f32*)(self + 0xD40) = 0.5f; break;
    case 0xD: *(f32*)(self + 0xD40) = 0.5f; break;
    case 0xE: *(f32*)(self + 0xD40) = 0.5f; break;
    case 0xF: *(f32*)(self + 0xD40) = 0.5f; break;
    case 0x14: *(f32*)(self + 0xD40) = 1.0f; break;
    case 0x23: *(f32*)(self + 0xD40) = 0.5f; break;
    case 0x24: *(f32*)(self + 0xD40) = 0.5f; break;
    case 0x25: *(f32*)(self + 0xD40) = 0.5f; break;
    case 0x2D: *(f32*)(self + 0xD40) = 0.5f; break;
    case 0x30: *(f32*)(self + 0xD40) = D_00870654; break;
    case 0x31: *(f32*)(self + 0xD40) = D_00870654; break;
    case 0x32: *(f32*)(self + 0xD40) = 0.5f; break;
    }
}
