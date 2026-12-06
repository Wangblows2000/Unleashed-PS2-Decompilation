/* w17: ENM_NIGH 0x008DC540, 136 bytes. Initialise two words of an output record, clear a word of the owner, and when the float at +0xA64 is not 1.0 set a state, run a discarded vector helper and a state call; otherwise set another state; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8 D_007C2DD0[];
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_008D1D70(u8* o, s32 a, s32 b);
extern "C" void CStateOrder_vfunc00_ENM_NIGH(u8* out, u8* o) {
    *(u32*)(out + 4) = 0;
    *(f32*)(out + 8) = 1.0f;
    *(u32*)(o + 0xA60) = 0;
    if (*(f32*)(o + 0xA64) != 1.0f) {
        *(s32*)(o + 0xA5C) = 3;
        func_008D0250(o + 0xCC0, D_007C2DD0);
        func_008D1D70(o, 0x11, 0);
    } else {
        *(s32*)(o + 0xA5C) = 2;
    }
}
