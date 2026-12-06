/* t12: ENM_NIGH 0x00919730, 176 bytes. Damp the owner's X/Z velocity; when ready, pick the next action from the owner's state (+0x110C) and activity; roles TENTATIVE. */
#include "common.h"
extern "C" u8 D_00979878[];
extern "C" u8 D_00979898[];
extern "C" u8 D_009798A8[];
extern "C" u8* func_00164070(void* s);
extern "C" s32 func_009130E0(u8* o);
extern "C" s32 func_00278A50(u8* o);
extern "C" void func_009122B0(u8* o, void* a);
extern "C" void EnmTitan_CStateDamage_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(f32*)(o + 0x1090) *= 0.9f;
    *(f32*)(o + 0x1098) *= 0.9f;
    if (func_009130E0(o) != 0) {
        if (func_00278A50(o) != 0) {
            if (*(s32*)(o + 0x110C) >= 7) {
                *(s32*)(o + 0x1108) = 3;
                func_009122B0(o, D_00979898);
            } else {
                func_009122B0(o, D_00979878);
            }
        } else {
            func_009122B0(o, D_009798A8);
        }
    }
}
