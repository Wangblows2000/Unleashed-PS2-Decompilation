/* t12: ENM_NIGH 0x009003E0, 84 bytes. Count the timer at +0x624 down by the scaled frame step and set flag bit 0 at +0x4 when it runs out; roles TENTATIVE. */
#include "common.h"
extern "C" f32 func_001EC4E0(f32 s);
extern "C" void func_009003E0(u8* self) {
    f32 t = *(f32*)(self + 0x624) - func_001EC4E0(1.0f);
    *(f32*)(self + 0x624) = t;
    if (t <= 0.0f) *(u16*)(self + 0x4) |= 1;
}
