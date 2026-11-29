#include "common.h"
struct P8 { s32 a, b; };
struct P100 { s32 a, b; char pad[0xF8]; };
extern "C" P8 D_00754BB0[];
extern "C" P100 D_00755BD0[];
extern "C" P8 D_00755DD0[];
extern "C" P8 D_00756DF0[];
extern "C" P8 D_00757E00[];
extern "C" P8 D_00758E20[];
extern "C" s32 D_00870A04;
extern "C" s32 D_00870A08;
extern "C" s32 D_00870A0C;
extern "C" s32 D_00870A10;
extern "C" s32 D_00870A14;
extern "C" s32 D_00870A18;
extern "C" void* func_0047D8A0(void* p);
extern "C" s8 func_0047DAA0(void* p);
extern "C" s32 func_000FE1E0(void* p, s32 id) {
    s8 c = func_0047DAA0(func_0047D8A0(p));
    int i;
    if (c == 1) {
        for (i = 0; i < D_00870A04; i++) {
            if (id == D_00754BB0[i].a) { id = D_00754BB0[i].b; break; }
        }
    } else if (c == 2) {
        for (i = 0; i < D_00870A08; i++) {
            if (id == D_00755BD0[i].a) { id = D_00755BD0[i].b; break; }
        }
    } else if (c == 3) {
        for (i = 0; i < D_00870A0C; i++) {
            if (id == D_00755DD0[i].a) { id = D_00755DD0[i].b; break; }
        }
    } else if (c == 5) {
        for (i = 0; i < D_00870A10; i++) {
            if (id == D_00756DF0[i].a) { id = D_00756DF0[i].b; break; }
        }
    } else if (c == 4) {
        for (i = 0; i < D_00870A14; i++) {
            if (id == D_00757E00[i].a) { id = D_00757E00[i].b; break; }
        }
    } else if (c == 6) {
        for (i = 0; i < D_00870A18; i++) {
            if (id == D_00758E20[i].a) { id = D_00758E20[i].b; break; }
        }
    }
    return id;
}
