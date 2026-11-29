#include "common.h"
extern "C" void* D_0087268C;
extern "C" void func_0016DDB0(void* p);
extern "C" void* func_0016E820(void* p);
extern "C" s32 func_00100740(void* a, void* b);
extern "C" void func_001FA0D0(void* p, f32 x, f32 y, f32 z);
extern "C" void func_0049F3F0(void* self, void* out) {
    func_0016DDB0(self);
    void* d = *(void* volatile*)&D_0087268C;
    if (func_00100740(func_0016E820(self), d) == 0) {
        func_001FA0D0(out, 0.0f, 0.6f, 0.0f);
    }
}
