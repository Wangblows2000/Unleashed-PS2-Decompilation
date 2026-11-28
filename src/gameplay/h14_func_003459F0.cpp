/*
 * func_003459F0 -- SLUS_218.46, 0x003459F0, 76 bytes. Calls func_00346470(self), then
 * func_003469E0(self, f) and func_00347F70(self, f) with the float argument f.
 */
#include "common.h"
extern "C" void func_00346470(void* self);
extern "C" void func_003469E0(void* self, f32 f);
extern "C" void func_00347F70(void* self, f32 f);
extern "C" void func_003459F0(void* self, f32 f) {
    func_00346470(self);
    func_003469E0(self, f);
    func_00347F70(self, f);
}
