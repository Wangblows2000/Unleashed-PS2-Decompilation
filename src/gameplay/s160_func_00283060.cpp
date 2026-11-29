#include "common.h"
struct V2 { f32 x, y; };
extern "C" V2 func_002815B0(s32 a);
extern "C" f32 func_00283060(char* s) {
    V2 t = func_002815B0(*(s32*)(s + 0x34));
    V2 u = t;
    return u.y;
}
