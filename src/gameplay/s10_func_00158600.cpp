#include "common.h"
extern "C" void func_001191F0(void*, int, unsigned*);
extern "C" void func_00116D90(void*, f32);
extern "C" int func_00158600(void* a0) {
    union { unsigned u; f32 f; } v;
    func_001191F0(a0, 2, &v.u);
    unsigned x = v.u;
    v.u = ((x & 0xFF000000) >> 24) | ((x & 0xFF0000) >> 8) | ((x & 0xFF00) << 8) | ((x & 0xFF) << 24);
    func_00116D90(a0, v.f);
    return 1;
}
