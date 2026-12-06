/*
 * func_0015F430 -- SLUS_218.46, 0x0015F430, 80 bytes. Names are placeholders.
 * Returns if a1 or a2 is zero; else calls NNOptMotionObject_vfunc02(self, a1, a2) and func_000DA520(self+0x1D0, self, a2).
 * TENTATIVE: parameter types; meaning of the callees.
 */
#include "common.h"
extern "C" void NNOptMotionObject_vfunc02(void* a, void* b, void* c);
extern "C" void func_000DA520(void* a, void* b, void* c);
extern "C" void func_0015F430(void* self, void* a1, void* a2) {
    if (a1 == 0) {
        return;
    }
    if (a2 == 0) {
        return;
    }
    NNOptMotionObject_vfunc02(self, a1, a2);
    func_000DA520((u8*)self + 0x1D0, self, a2);
}
