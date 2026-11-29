#include "common.h"
extern "C" void* func_001C57E0(void* a);
extern "C" void func_001E3810(void* a);
extern "C" void func_001E5890(void* a, f32 f);
extern "C" int func_00184920(void* a);
extern "C" void func_001C3E20(void* a, int b, int c, int d, f32 f);
extern "C" int func_001C3D70(void* self, int c, f32 f, f32 g) {
    void* o = func_001C57E0(self);
    func_001E3810(o);
    func_001E5890(func_001C57E0(self), g);
    if (c == 0) {
        if (!func_00184920(o)) return 1;
    }
    func_001C3E20(self, 0, 1, (c != 0) ^ 1, f);
    return 1;
}
