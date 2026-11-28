#include "common.h"
extern "C" void func_003D80C0(void* p);
extern "C" void func_003D8670(void* p, f32 f);
extern "C" s32 func_003D8530(void* p);
extern "C" void func_003D8760(void* p);
extern "C" void func_004805E0(u8* self, f32 f) {
    func_003D80C0(self + 0x1D8);
    func_003D8670(self + 0x200, f);
    if (func_003D8530(self + 0x1D8) == 0) {
        func_003D8760(self + 0x200);
    }
}
