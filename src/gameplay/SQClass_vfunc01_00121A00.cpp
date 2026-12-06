/*
 * SQClass_vfunc01 -- SLUS_218.46, 0x00121A00, 84 bytes. Names are placeholders.
 * If self->0x50 (function pointer) is nonnull: call it with (self->0x4C, 0). Then call the virtual
 * slot 0 of self with -1, then __dla__FPv_thunk(self, 0x5C).
 * TENTATIVE: parameter type and names; meaning of the callback and slot.
 */
#include "common.h"
struct H5Obj121A00 {
    virtual void slot0(s32 a);
    u8 pad4[0x48];
    void* f4C;
    void (*f50)(void* p, s32 a);
};
extern "C" void __dla__FPv_thunk(void* self, s32 a);
extern "C" void SQClass_vfunc01(H5Obj121A00* self) {
    if (self->f50 != 0) {
        self->f50(self->f4C, 0);
    }
    self->slot0(-1);
    __dla__FPv_thunk(self, 0x5C);
}
/* SQClass_vfunc01 was func_00121A00 (address 0x00121A00); evidence: analysis/naming/names.csv */
