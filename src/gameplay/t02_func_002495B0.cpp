#include "common.h"
extern "C" f32 func_00260100(void*);
extern "C" f32 func_002600C0(void*);
extern "C" int func_002495B0(char* s, f32 x) {
    f32 a = func_00260100(s + 0x860);
    if (x < 0.0f) x = a - *(f32*)(s + 0x1438);
    else x = a - x;
    if (!(func_002600C0(s + 0x860) < x)) return 1;
    return 0;
}
