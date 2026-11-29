#include "common.h"
struct S4E { int type; int f4; char m8[8]; int f10; int f14; int f18; int f1C; int f20; int f24; };
extern "C" int D_0087F840[];
extern "C" S4E* D_00873994;
extern "C" char* D_00872CE8;
extern "C" void func_0067ECC8(void* p, int c, int n);
extern "C" S4E* func_004E2CF0(S4E* s) {
    D_00873994 = s;
    s->type = D_0087F840[0];
    s->f4 = 0;
    s->f10 = 0;
    s->f14 = 0;
    s->f18 = 0;
    s->f1C = 0;
    s->f24 = 0;
    func_0067ECC8(s->m8, 0, 8);
    s->f4 = 1;
    switch (s->type) {
    case 0x64: case 0x66: case 0x65: case 0x75:
        s->f24 = 1;
        break;
    case 0x6E: case 0x6F: case 0x71: case 0x72:
        s->f24 = 1;
        break;
    case 0x73: case 0x74: case 0x76: case 0x77: case 0x78: case 0x70:
        s->f4 = 2;
        s->f24 = 1;
        break;
    }
    if (s->f24) {
        s->f20 = 1;
        if (D_00872CE8) D_00872CE8[0x6C] = 1;
    }
    return s;
}
