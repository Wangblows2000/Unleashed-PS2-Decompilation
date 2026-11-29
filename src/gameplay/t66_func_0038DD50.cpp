#include "common.h"
extern "C" s32 D_0087F7B0[];
extern "C" s32 func_002C5C30(s32 id, s32 a, s32 b, s32 c);
extern "C" s32 func_0038DD50(void* self, s32 idx) {
    s32 a[6] = { 0x001022A9, 0x001122A9, 0x001222A9, 0x001322A9, 0x001422A9, 0x001522A9 };
    s32 b[6] = { 0x001E21A9, 0x001F21A9, 0x002021A9, 0x002121A9, 0x002221A9, 0x002321A9 };
    s32 id = 0;
    if (D_0087F7B0[0] == 0x46) {
        id = b[idx];
    } else if (D_0087F7B0[0] == 0x4C) {
        id = a[idx];
    }
    if (id != 0) return func_002C5C30(id, 0, 0, 0);
    return -1;
}
