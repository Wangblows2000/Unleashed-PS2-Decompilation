#include "common.h"
extern "C" f32 D_00945D60[];
extern "C" double func_00688688(f32 x);
extern "C" double func_00688AB0(double a, double b);
extern "C" f32 func_00689188(double x);
extern "C" f32 func_00930A50(void* self, u32 n) {
    f32 r = 1.0f;
    for (u32 i = 0; i < n; i++) {
        r *= func_00689188(func_00688AB0(1.0, func_00688688(D_00945D60[i])));
    }
    return 1.0f - r;
}
