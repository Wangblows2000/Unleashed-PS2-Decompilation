#include "common.h"
extern "C" const s32 D_00815CA0[];
struct E4A3130 { s32 a; s32 b; char pad[0x2C]; s32 c; s32 d; s32 e; };
extern "C" void func_004A3130(char* s, s32 i, s32 j) {
    s32 a = i * 0xC0;
    s32 b = j << 6;
    E4A3130* e = (E4A3130*)(b + (a + (s32)s) + 0x264);
    e->a = 0;
    e->b = -1;
    e->c = 0;
    e->d = 0;
    e->e = D_00815CA0[0];
}
