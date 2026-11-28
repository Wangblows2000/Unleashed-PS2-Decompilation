#include "common.h"
struct S14Self { char pad[0x170]; void* f170; };
extern "C" void func_001E3810(void*);
extern "C" void func_001E5890(void*, f32);
extern "C" s32 func_00184920(void*);
extern "C" void func_001C3E20(void*, s32, s32, s32, f32);
extern "C" void func_001C5970(S14Self* self) {
    void* p = self->f170;
    func_001E3810(p);
    func_001E5890(self->f170, 1.0f);
    if (func_00184920(p)) func_001C3E20(self, 0, 1, 1, 0.0f);
}
