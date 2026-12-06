// near miss: 9/24, original uses movz sign select; MW emits a branch instead
#include "common.h"
extern "C" f32 func_00399E10(u16 h) {
    u32 v = h;
    u32 s = v << 13;
    u32 e = s & 0x0F800000;
    if (e == 0) {
        return 0.0f;
    }
    union { u32 i; f32 f; } u;
    u.i = (s & 0x007FE000) | (((v & 0x8000) ? 0x80000000 : 0) | (e + 0x37800000));
    return u.f;
}
