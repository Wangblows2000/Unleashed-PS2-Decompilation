#include "common.h"
extern "C" char D_007F5E70[], D_007F5E68[];
struct P8 { int a, b; };
struct Str { char b[16]; };
struct Sm { char b[12]; };
extern "C" void* func_000D6BD0(int n);
extern "C" void func_002A34D0(void* p);
extern "C" void func_000FD090(void* p);
extern "C" void* func_0067ECC8(void* p, int v, int n);
extern "C" char D_008578E8[];
extern "C" char D_007F5DC0[];
extern "C" int func_0011AB80(void*, char*);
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
extern "C" void func_003FC490(); extern "C" void func_003FCD80();
extern "C" int func_003FCB80(void* o) {
    if (func_00119AD0(o) == 1) {
    char* h;
    if ((h = (char*)func_000D6BD0(0x840)) != 0) {
        func_002A34D0(h);
        *(void**)(h + 8) = D_008578E8;
        func_000FD090(h + 0x814);
        *(int*)(h + 0x80C) = 0;
        *(s16*)(h + 0x810) = 0;
        func_0067ECC8(h + 0xC, 0, 0x800);
    }
    int r; Sm s90; P8 u; P8 t; Str s70, s60;
    if (func_00119AD0(o) > 0) { func_0011AB60(&t); func_0011A930(o, 1, &t); }
    int tb = ((volatile int*)&t)[1]; int ta = ((volatile int*)&t)[0]; ((volatile int*)&u)[1] = tb; ((volatile int*)&u)[0] = ta;
    func_001F47C0(&s90, u);
    func_001F5B10(&s70);
    func_001F4D40(&s70, (void*)func_003FC490, h);
    func_001F4C90(&s90, D_007F5E70, &s70);
    func_001F5340(&s60, &s90, D_007F5E68);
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
    func_0011B2B0(o, 1, (void*)func_003FCD80);
    func_001F4700(&s90, -1);
    return 1;
    }
    return func_0011AB80(o, D_007F5DC0);
}
