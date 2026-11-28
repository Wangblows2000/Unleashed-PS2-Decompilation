/*
 * func_00189030 -- SLUS_218.46, 0x00189030, 64 bytes. Names are placeholders.
 * Calls func_00167510 on the pointer at a0+0x114 with two out-slots and flag 2. Returns the
 * global float D_00872E4C when the call returns zero; otherwise multiplies the out float by
 * the result of func_00167660 on the out pointer.
 * TENTATIVE: types; meanings of out-slots and global.
 */
#include "common.h"
extern "C" f32 D_00872E4C;
extern "C" s32 func_00167510(void* a, void** pa, f32* pb, s32 flag);
extern "C" f32 func_00167660(void* a);
extern "C" f32 func_00189030(u8* self) {
    void* pa;
    f32 fb;
    if (func_00167510(*(void**)(self + 0x114), &pa, &fb, 2) != 0) {
        f32 v = func_00167660(pa);
        return fb * v;
    }
    return D_00872E4C;
}
