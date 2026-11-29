#include "common.h"
extern "C" f32 D_008700EC;
extern "C" f32 func_001646F0(void*);
extern "C" void func_001646D0(void*);
extern "C" double func_00688688(f32);
extern "C" double func_0067AB60(double);
extern "C" double func_00688A58(double, double);
extern "C" double func_00688D68(double, double);
extern "C" f32 func_00689188(double);
extern "C" f32 func_000F6AF0(void* self) {
    f32 t = func_001646F0(self);
    if (t <= 0.0f) return 0.0f;
    if (1.0f <= t) return 1.0f;
    func_001646D0(self);
    return func_00689188(func_00688D68(func_00688A58(1.0, func_0067AB60(func_00688688(D_008700EC * (270.0f + 180.0f * t)))), 2.0));
}
