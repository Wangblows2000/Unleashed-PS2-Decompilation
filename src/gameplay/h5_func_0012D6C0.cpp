/*
 * func_0012D6C0 -- SLUS_218.46, 0x0012D6C0, 72 bytes. Names are placeholders.
 * If a1 != func_00137200(self->0x4, a1): func_00137210(self->0x4, a1).
 * TENTATIVE: parameter types and names; meaning of the two calls.
 */
#include "common.h"
struct H5Obj12D6C0 {
    u8 pad0[4];
    void* f4;
};
extern "C" s32 func_00137200(void* p, s32 a);
extern "C" void func_00137210(void* p, s32 a);
extern "C" void func_0012D6C0(H5Obj12D6C0* self, s32 a1) {
    if (a1 != func_00137200(self->f4, a1)) {
        func_00137210(self->f4, a1);
    }
}
