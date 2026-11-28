#include "common.h"
struct O32 { char pad[0x78]; s32 a; s32 b; };
extern "C" void* func_00164070(void*);
extern "C" s32 func_001856C0(void*, s32);
extern "C" void func_00185AB0(void*, f32);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_00360DC0(void*);
extern "C" void func_00360630(O32* self) {
    void* p = func_00164070(self);
    if (func_001856C0(p, 0x20) == 0) {
        func_00185AB0(p, -1.0f);
        func_0016E2C0(p, 0x92);
        func_00360DC0(self);
        self->a = 0;
        self->b = 0;
    }
}
