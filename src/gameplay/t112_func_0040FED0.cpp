#include "common.h"
extern "C" char D_007F7320[], D_007F7318[], D_007F72D0[];
struct H40FED0 { u16 h0; u32 w4; u16 h8; u32 wC; u16 h10; u32 w14; u8 b18; char pad[7]; u8 b20[0x3C]; u8 b5C; };
extern "C" int func_0011AB80(void* o, char* s);
struct P8 { int a, b; };
struct Str { char b[16]; };
struct Sm { char b[12]; };
extern "C" void* func_000D6BD0(int n);
extern "C" int func_00119AD0(void* o);
extern "C" void func_0011AB60(P8* p);
extern "C" void func_0011A930(void* o, int a, P8* p);
extern "C" void func_001F47C0(Sm* s, P8 p);
extern "C" void func_001F5B10(Str* s);
extern "C" void func_001F4D40(Str* s, void* a, void* b);
extern "C" void func_001F4C90(Sm* s, char* a, Str* b);
extern "C" void func_001F5340(Str* s, Sm* a, char* b);
extern "C" int func_001F4B60(Str* s);
extern "C" void func_001F5080(Str* r, Str* s, int i);
extern "C" void func_0011AAD0(void* o, P8 p);
extern "C" void func_00119760(void* o, int a, int* r);
extern "C" void func_00119B70(void* o);
extern "C" void func_001F4700(void* s, int f);
extern "C" void func_00119960(void* o, int a, void* b);
extern "C" void func_0011B2B0(void* o, int a, void* b);
extern "C" void func_0040EC00(); extern "C" void func_004100E0();
extern "C" int func_0040FED0(void* o) {
    if (func_00119AD0(o) == 1) {
    H40FED0* h;
    if ((h = (H40FED0*)func_000D6BD0(0x60)) != 0) {
        h->h0 = 0;
        h->w4 = 0;
        h->h8 = 0;
        h->wC = 0x3C;
        h->h10 = 0;
        h->w14 = 0;
        h->b18 = 0;
        for (s32 k = 0; k < 0x3C; k++) h->b20[k] = 0;
        h->b5C = 1;
    }
    int r; Sm s90; P8 u; P8 t; Str s70, s60;
    if (func_00119AD0(o) > 0) { func_0011AB60(&t); func_0011A930(o, 1, &t); }
    int tb = ((volatile int*)&t)[1]; int ta = ((volatile int*)&t)[0]; ((volatile int*)&u)[1] = tb; ((volatile int*)&u)[0] = ta;
    func_001F47C0(&s90, u);
    func_001F5B10(&s70);
    func_001F4D40(&s70, (void*)func_0040EC00, h);
    func_001F4C90(&s90, D_007F7320, &s70);
    func_001F5340(&s60, &s90, D_007F7318);
    int n = func_001F4B60(&s60);
    if (n > 1) for (int i = 0; i < n - 1; i++) {
        Str q;
        func_001F5080(&q, &s60, i);
        func_0011AAD0(o, *(P8*)(q.b + 4));
        func_00119760(o, -1, &r);
        func_001F4D40(&s70, (void*)r, h);
        func_00119B70(o);
        func_001F4700(&q, -1);
    }
    func_001F4700(&s60, -1);
    func_001F4700(&s70, -1);
    func_00119960(o, 1, h);
    func_0011B2B0(o, 1, (void*)func_004100E0);
    func_001F4700(&s90, -1);
    return 1;
    }
    return func_0011AB80(o, D_007F72D0);
}
