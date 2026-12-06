/* t12: ENM_NIGH 0x00919660, 208 bytes. State enter: when active, turn toward the target side (mode 0x13 or 0x14), play cue 0x338AE and set two flags; otherwise fall back to the idle action; roles TENTATIVE. */
#include "common.h"
extern "C" u8 D_009798A8[];
extern "C" u8* func_00164070(void* s);
extern "C" s32 func_00278A50(u8* o);
extern "C" f32 func_001F96E0(void* a, void* b);
extern "C" void func_00913110(u8* o, s32 mode, s32 b, s32 c, f32 f);
extern "C" void func_00914400(u8* o, s32 id, s32 a);
extern "C" void func_009122B0(u8* o, void* a);
extern "C" void EnmTitan_CStateDamage_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(self + 0x5C) = 0;
    if (func_00278A50(o) != 0) {
        if (func_001F96E0(o + 0x10E0, o + 0x1070) > 0.0f) {
            func_00913110(o, 0x13, 0, 0, 1.0f);
        } else {
            func_00913110(o, 0x14, 0, 0, 1.0f);
        }
        func_00914400(o, 0x338AE, 0);
    } else {
        func_009122B0(o, D_009798A8);
        return;
    }
    *(s32*)(o + 0x1160) = 1;
    *(s32*)(o + 0x114C) = 1;
}
