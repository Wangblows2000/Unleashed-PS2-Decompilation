#include "common.h"
extern "C" void func_005182E0(void* self, f32* r);
extern "C" void func_001FA540(void* self, f32* a, f32* b) {
    f32 r[16];
    for (s32 i = 0; i < 16; i++) {
        r[i] = a[i] - b[i];
    }
    func_005182E0(self, r);
}
