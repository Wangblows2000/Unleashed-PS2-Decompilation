/*
 * func_0023BC40 -- SLUS_218.46, 0x0023BC40, 80 bytes. Names are placeholders.
 * If self->0x4 != 0: func_00240990(self->0x4). If self->0x4 != 0: func_002405F0(self->0x4, 1) and
 * self->0x4 = 0. Then self->0x0 (byte) = 0.
 * TENTATIVE: parameter type and names; meaning of the calls.
 */
#include "common.h"
struct H5Obj23BC40 {
    u8 b0;
    u8 pad1[3];
    void* f4;
};
extern "C" void func_00240990(void* a0);
extern "C" void func_002405F0(void* a0, s32 a1);
extern "C" void func_0023BC40(H5Obj23BC40* self) {
    if (self->f4 != 0) {
        func_00240990(self->f4);
    }
    if (self->f4 != 0) {
        func_002405F0(self->f4, 1);
        self->f4 = 0;
    }
    self->b0 = 0;
}
