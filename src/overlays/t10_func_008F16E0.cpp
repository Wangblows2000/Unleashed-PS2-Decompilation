/* t10: ENM_NIGH 0x008F16E0, 124 bytes. Configure the attached capsule (at +0xC38) for a stance: set its two end points (y offsets) keeping their w from the radius field, then set the radius; mode 1 uses the compact sizes; roles TENTATIVE. */
#include "common.h"
extern "C" void func_008F16E0(u8* o, s32 mode) {
    if (*(u8**)(o + 0xC38)) {
        f32 a, r, z, b;
        if (mode != 1) {
            a = 0.4f;
            b = 0.8f;
            r = 0.35f;
            z = 0.0f;
        } else {
            a = 0.2f;
            b = 0.4f;
            z = 0.0f;
            r = a;
        }
        u8* p = *(u8**)(o + 0xC38);
        *(f32*)(p + 0x20) = z;
        *(f32*)(p + 0x24) = a;
        *(f32*)(p + 0x28) = z;
        *(f32*)(p + 0x2C) = z;
        *(f32*)(p + 0x2C) = *(f32*)(p + 0x10);
        p = *(u8**)(o + 0xC38);
        *(f32*)(p + 0x30) = z;
        *(f32*)(p + 0x34) = b;
        *(f32*)(p + 0x38) = z;
        *(f32*)(p + 0x3C) = z;
        *(f32*)(p + 0x3C) = *(f32*)(p + 0x10);
        *(f32*)(*(u8**)(o + 0xC38) + 0x10) = r;
    }
}
