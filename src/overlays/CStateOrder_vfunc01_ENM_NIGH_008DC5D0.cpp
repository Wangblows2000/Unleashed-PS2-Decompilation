/* t10: ENM_NIGH 0x008DC5D0, 356 bytes. Advance a timer in the output record (scaled by a rate, or snapped to a global limit), push it to a sound/animation handle and move a small phase machine forward: phase 0 may enter state 0x13, phase 2 finishes with a state change using a global parameter; roles TENTATIVE. */
#include "common.h"
extern "C" u8* D_008732BC;
extern "C" void func_0059AC00(s32 h, f32 t);
extern "C" s32 func_008D2A10(u8* o);
extern "C" void func_008D1D70(u8* o, s32 a, s32 b);
extern "C" void func_008D3010(u8* o, s32 a);
extern "C" void func_008D4330(u8* o, s32 a, s32 b, f32 t);
extern "C" void CStateOrder_vfunc01_ENM_NIGH(u8* out, u8* o) {
    if (*(s32*)(out + 4) != 2) {
        s32 h = *(s32*)(o + 0xFB8);
        if (*(f32*)(o + 0xA64) != 1.0f) {
            *(f32*)(out + 8) = *(f32*)(out + 8) + 10.0f * *(f32*)(o + 0xA54);
        } else {
            *(f32*)(out + 8) = *(f32*)(*(u8**)(D_008732BC + 0x40) + 0x98);
        }
        func_0059AC00(h, *(f32*)(out + 8));
        if (!(*(f32*)(out + 8) < *(f32*)(*(u8**)(D_008732BC + 0x40) + 0x98))) {
            *(s32*)(o + 0xA5C) = 0;
            *(s32*)(out + 4) = 2;
        }
    }
    s32 st = *(s32*)(out + 4);
    if (st == 0) {
        if (*(f32*)(o + 0xA64) != 1.0f) {
            if (func_008D2A10(o)) {
                func_008D1D70(o, 0x13, 0);
                *(s32*)(out + 4) = 1;
            }
        }
    } else if (st == 1) {
    } else if (st == 2) {
        if (*(s32*)(o + 0xA60) == 0) {
            func_008D3010(o, 0);
        } else {
            func_008D3010(o, 1);
        }
        func_008D4330(o, 0xE, 1, *(f32*)(*(u8**)(D_008732BC + 0x40) + 0x64));
    }
}
