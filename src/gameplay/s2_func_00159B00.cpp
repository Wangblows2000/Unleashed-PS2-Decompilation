#include "common.h"
extern "C" void func_001191F0(void* s, s32 k, f32* out);
extern "C" void func_00116D90(void* s, f32 v);
extern "C" f32 sqrtf(f32);
extern "C" s32 func_00159B00(void* s) {
    f32 v;
    func_001191F0(s, 2, &v);
    func_00116D90(s, sqrtf(v));
    return 1;
}
