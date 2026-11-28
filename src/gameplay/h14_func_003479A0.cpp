/*
 * func_003479A0 -- SLUS_218.46, 0x003479A0, 96 bytes. Calls func_00346E00(self, a, f); if func_003475B0(self, a)
 * is nonzero calls func_003471E0(self, a). TENTATIVE: types of a and f.
 */
#include "common.h"
extern "C" void func_00346E00(void* self, void* a, f32 f);
extern "C" s32 func_003475B0(void* self, void* a);
extern "C" void func_003471E0(void* self, void* a);
extern "C" void func_003479A0(void* self, void* a, f32 f) {
    func_00346E00(self, a, f);
    if (func_003475B0(self, a) != 0) {
        func_003471E0(self, a);
    }
}
