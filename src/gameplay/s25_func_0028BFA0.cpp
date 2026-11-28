#include "common.h"
extern "C" f32 func_0067B178(f32* out);
extern "C" void func_0028BFA0(s32* rem, s32* quot, f32* outf) {
    f32 t;
    *outf = func_0067B178(&t);
    s32 n = (s32)t;
    *quot = n / 10000;
    *rem = n % 10000;
}
