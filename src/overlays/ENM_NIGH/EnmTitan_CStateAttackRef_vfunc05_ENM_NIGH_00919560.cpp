/* w17: ENM_NIGH 0x00919560, 224 bytes. Four-state sequencer on the word at +0x5C: advance on a helper test, in state 2 either start a state call or jump to state 3, in state 3 apply a data table; roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_00870468;
extern u8 D_00979878[];
extern "C" u8* func_00164070();
extern "C" s32 func_009130E0(u8* o);
extern "C" void func_00913110(u8* o, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_009122B0(u8* o, void* d);
extern "C" void EnmTitan_CStateAttackRef_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    s32 st = *(s32*)(self + 0x5C);
    if (st == 0) {
        *(s32*)(self + 0x5C) = 1;
    } else if (st == 1) {
        if (func_009130E0(o) != 0) *(s32*)(self + 0x5C) = 2;
    } else if (st == 2) {
        if (func_009130E0(o) != 0) {
            if (*(s32*)(o + 0x118C) == 0) {
                func_00913110(o, 9, 0, 1, D_00870468);
            } else {
                *(s32*)(self + 0x5C) = 3;
            }
        }
    } else if (st == 3) {
        if (func_009130E0(o) != 0) func_009122B0(o, D_00979878);
    }
}
