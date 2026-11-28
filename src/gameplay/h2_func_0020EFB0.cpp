#include "common.h"
extern "C" void func_0020EFB0(void* a0, void* a1, f32 f) {
    f32 v = *(f32*)a0 + f;
    *(f32*)a0 = v;
    if (v > *(f32*)((u8*)a1 + 8)) {
        *(f32*)a0 = *(f32*)((u8*)a1 + 4);
    }
}
