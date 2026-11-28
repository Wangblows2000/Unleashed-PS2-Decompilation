/*
 * func_0010FD90 -- SLUS_218.46, 0x0010FD90, 40 bytes. Names are placeholders.
 * Loads a pointer from global D_00872D68, dereferences it twice (second only if non-null),
 * then tail-calls func_000F6240 with the two floats at self+0x320 and self+0x31C.
 * TENTATIVE: parameter types and names; return type of func_000F6240.
 */
#include "common.h"
extern void* D_00872D68;
struct H5Obj10FD90 {
    u8 pad0[0x31C];
    f32 f31C;
    f32 f320;
};
extern "C" void func_000F6240(void* a, f32 x, f32 y);
extern "C" void func_0010FD90(H5Obj10FD90* self) {
    void* p = *(void**)D_00872D68;
    void* a = p ? *(void**)p : 0;
    func_000F6240(a, self->f320, self->f31C);
}
