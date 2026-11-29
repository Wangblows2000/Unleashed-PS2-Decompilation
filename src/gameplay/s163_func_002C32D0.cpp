#include "common.h"
extern "C" f32 func_002C3330(f32);
extern "C" int func_002C32D0(int n) {
    if (n < 1) n = 1;
    if (n > 1000) n = 1000;
    return (int)(320.0f * func_002C3330((f32)n) - 960.0f);
}
