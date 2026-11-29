#include "common.h"
extern "C" void* func_00688688(f32 x);
extern "C" void* func_0067A730(void* p);
extern "C" f32 func_00689188(void* p);
extern "C" f32 func_004A0580(f32 a, f32 b, f32 c, f32 d) {
    f32 x = b;
    x += a;
    if (c > func_00689188(func_0067A730(func_00688688(x))))
        c = func_00689188(func_0067A730(func_00688688(x)));
    if (x > 0.0f) c = c * -1.0f;
    x = x + c;
    if (x > d) x = d;
    else if (x < -d) x = -d;
    return x;
}
