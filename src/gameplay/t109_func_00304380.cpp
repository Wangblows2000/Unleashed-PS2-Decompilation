#include "common.h"
extern "C" char D_007D27F8[], D_007D27F0[];
struct P8 { int a, b; };
struct Str { char b[16]; };
struct Sm { char b[12]; };
extern "C" void* func_000D6BD0(int n);
extern "C" void func_00317340(void* p, f32 a, f32 b, f32 c);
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
extern "C" void func_003045D0(); extern "C" void func_00304570();
extern "C" int func_00304380(void* o) {
    char* h;
    if ((h = (char*)func_000D6BD0(0x1C)) != 0) {
        func_00317340(h, 0.0f, 0.0f, 0.0f);
        func_00317340(h + 8, 0.0f, 1.0f, 0.0f);
        func_00317340(h + 0x10, 0.0f, 0.0f, 1.0f);
        *(f32*)(h + 0x18) = -1.0f;
    }
    int r; Sm s90; P8 u; P8 t; Str s70, s60;
    if (func_00119AD0(o) > 0) { func_0011AB60(&t); func_0011A930(o, 1, &t); }
    int tb = ((volatile int*)&t)[1]; int ta = ((volatile int*)&t)[0]; ((volatile int*)&u)[1] = tb; ((volatile int*)&u)[0] = ta;
    func_001F47C0(&s90, u);
    func_001F5B10(&s70);
    func_001F4D40(&s70, (void*)func_003045D0, h);
    func_001F4C90(&s90, D_007D27F8, &s70);
    func_001F5340(&s60, &s90, D_007D27F0);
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
    func_0011B2B0(o, 1, (void*)func_00304570);
    func_001F4700(&s90, -1);
    return 1;
}
