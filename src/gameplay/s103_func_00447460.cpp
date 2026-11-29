#include "common.h"
extern "C" f32 func_00238390(int);
extern "C" void func_00447460(char* self, f32 d) {
    if (*(int*)self != 0) {
        f32 k = func_00238390(*(int*)self);
        *(f32*)(self + 0x74) = *(f32*)(self + 0x74) + d;
        int st = *(int*)(self + 0x7C);
        if (st == 1 && !(d < 0.0f) && !(*(f32*)(self + 0x74) < k)) {
            *(f32*)(self + 0x74) = *(f32*)(self + 0x74) - k;
        } else if (st == 0) {
            if (d < 0.0f) {
                f32 t = *(f32*)(self + 0x74);
                if (t <= 0.0f) *(f32*)(self + 0x74) = t + k;
            }
        }
    }
}
