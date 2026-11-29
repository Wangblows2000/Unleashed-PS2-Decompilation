#include "common.h"
extern "C" f32 D_008703CC;
extern "C" s32 func_003EE190(void* self, void* a);
extern "C" void func_003EE4F0(f32 f, void* self, void* a, void* b);
extern "C" s32 func_003EE0E0(f32* self, void* a1, void* a2, void* a3, f32 dt) {
    s32 r = 0;
    if (self[0] > 0.0f) {
        if (func_003EE190(self, a2)) {
            f32 k = D_008703CC;
            func_003EE4F0((k - self[0]) / k, self, a1, a3);
            r = 1;
        }
        self[0] = self[0] - dt;
    }
    return r;
}
