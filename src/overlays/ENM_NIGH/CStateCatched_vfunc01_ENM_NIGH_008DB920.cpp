/*
 * CStateCatched_vfunc01_ENM_NIGH -- PS2ROOT/BIN/ENM_NIGH.BIN, runtime 0x008DB920 (enemy overlay, gameplay). 11-case switch
 * (jump table @nn verified by content at 0x00973A10) selecting a blend value, then a call to
 * func_008D1ED0(obj, id, 0, blend, 0.2f). Names/types TENTATIVE; switch structure and call registers proven.
 */
#include "common.h"
struct UnkEnm8DB920 {
    u8 unk0[0xA1C];
    u8 unkA1C;
    u8 unkA1D[0xDD4 - 0xA1D];
    u32 unkDD4;
};
/* 0.2f is a compiler-local .lit4 literal reached via $gp (R_MIPS_LITERAL); verified by content at 0x00870468. */
extern "C" void func_008D1ED0(UnkEnm8DB920* obj, s32 id, s32 arg, f32 a, f32 b);
extern "C" void CStateCatched_vfunc01_ENM_NIGH(void* self, UnkEnm8DB920* obj) {
    s32 loop = 0;
    s32 id = -1;
    f32 blend;
    switch (obj->unkDD4) {
    case 0:
        id = 0xA;
        break;
    case 1:
        id = 3;
        break;
    case 2:
        id = 0x1B;
        break;
    case 3:
        id = 0x2D;
        break;
    case 4:
        id = 0x28;
        loop = 1;
        break;
    case 5:
        id = 0x23;
        break;
    case 6:
        id = 0x22;
        break;
    case 7:
        id = 9;
        break;
    case 8:
        id = 6;
        break;
    case 9:
        id = 7;
        break;
    case 10:
        id = 8;
        break;
    }
    blend = 0.2f;
    if (loop) {
        blend = 1.0f;
    }
    func_008D1ED0(obj, id, 0, blend, 0.2f);
    obj->unkA1C = 0;
}
