/*
 * func_00399DB0 -- SLUS_218.46, 0x00399DB0, 96 bytes.
 * Half-float (u16) to f32 conversion; zero exponent returns 0.0f.
 * Matches only with an older compiler build (mwcps2-3.0.1b145/b151): b210 does not emit movz.
 */
#include "common.h"
extern "C" f32 func_00399DB0(u16 h) {
    u32 v = h;
    u32 t = v << 13;
    u32 e = t & 0x0F800000;
    if (e == 0) {
        return 0.0f;
    }
    u32 m = t & 0x007FE000;
    u32 s = (v & 0x8000) ? 0x80000000 : 0;
    union { u32 i; f32 f; } u;
    u.i = m | (s | (e + 0x30000000));
    return u.f;
}
