#include "common.h"
struct T { char pad[0x1C]; s32 f1C; };
extern "C" u8 D_00802980[];
extern "C" u8 D_00802970[];
extern "C" void func_00219030(T*, void*, f32, f32);
extern "C" void func_004AAA70(void* self, T* t, f32 v) {
    f32 k = -66.0f;
    f32 y = v + k;
    if (t->f1C >= 0) {
        func_00219030(t, D_00802980, 0.0f, y);
    } else {
        func_00219030(t, D_00802970, 0.0f, y);
    }
}
