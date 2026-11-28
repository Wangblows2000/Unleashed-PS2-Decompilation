#include "common.h"
extern "C" f32 func_000D7830(void*, int);
extern char* D_00872F48;
extern "C" int func_002C6850(int a, f32 f) {
    if (f <= 0.0f) return 0;
    f32 r = func_000D7830(D_00872F48 + 0xF0, a) / f;
    int v = 1;
    if (r < 1.0f) v = 0;
    return v;
}
