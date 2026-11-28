/*
 * func_00240B80 -- SLUS_218.46, 0x00240B80, 72 bytes. Names are placeholders.
 * func_002410E0(self, a1); if *self != 0: func_006D88A8(*self, a1); returns 1 when *self != 0, else 0.
 * TENTATIVE: parameter types and names; meaning of the calls.
 */
#include "common.h"
extern "C" void func_002410E0(void* self, void* a1);
extern "C" void func_006D88A8(void* p, void* a1);
extern "C" s32 func_00240B80(void** self, void* a1) {
    func_002410E0(self, a1);
    if (*self != 0) {
        func_006D88A8(*self, a1);
        return 1;
    }
    return 0;
}
