/* t12: ENM_NIGH 0x00909DD0, 164 bytes. Configure the two blend ranges of the controller at +0xA64 for a mode (0..0, 1..2.5, else 2..4); roles TENTATIVE. */
#include "common.h"
struct S909DD0 { f32 pad0[4]; f32 cur; f32 pad14[3]; f32 a[4]; f32 b[4]; };
extern "C" void func_00909DD0(u8* self, s32 mode) {
    S909DD0* p = *(S909DD0**)(self + 0xA64);
    if (p) {
        f32 lo, hi;
        switch (mode) {
        default: lo = 2.0f; hi = 4.0f; break;
        case 1: lo = 1.0f; hi = 2.5f; break;
        case 2: lo = 0.0f; hi = lo; break;
        }
        p->a[0] = 0; p->a[1] = lo; p->a[2] = 0; p->a[3] = 0; p->a[3] = p->cur;
        p = *(S909DD0**)(self + 0xA64);
        p->b[0] = 0; p->b[1] = hi - lo; p->b[2] = 0; p->b[3] = 0; p->b[3] = p->cur;
        (*(S909DD0**)(self + 0xA64))->cur = lo;
    }
}
