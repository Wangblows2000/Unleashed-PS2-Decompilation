#include "common.h"
extern "C" void func_003ED330(u8* a0, f32 f12) {
    if (*(f32*)a0 > 0.0f) {
        f32 t = *(f32*)a0 - f12;
        *(f32*)a0 = t;
        if (t <= 0.0f) {
            *(f32*)a0 = 0.0f;
        }
    }
}
