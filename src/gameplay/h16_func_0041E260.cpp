#include "common.h"
extern "C" s32 func_001099E0(void* self, s32 a);
extern "C" void func_001099B0(void* self, s32 a, s32 b);
extern "C" s32 func_0041E260(void* self) {
    if (func_001099E0(self, 1) != 0) {
        return 1;
    }
    func_001099B0(self, 1, 1);
    return 1;
}
