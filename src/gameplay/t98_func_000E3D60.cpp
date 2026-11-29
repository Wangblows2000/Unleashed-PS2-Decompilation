#include "common.h"
struct Name { s8 c[32]; };
struct Cfg {
    u32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40;
    s32 (*fp)();
    u32 w48;
    Name n;
};
extern "C" Cfg D_0087C370;
extern "C" u8 D_0087C3DC[];
extern "C" s32 func_000E3D60(Cfg* p) {
    D_0087C370 = *p;
    if (D_0087C370.fp && !(u8)D_0087C370.fp()) return 0;
    D_0087C3DC[0] = 1;
    return 1;
}
