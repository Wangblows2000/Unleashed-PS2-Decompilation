#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct G { char p[0xD0]; char a[0x10]; char b[0x10]; };
extern "C" G* D_00872F48;
extern "C" int D_0087F7B0[];
extern "C" int func_0038A810();
extern "C" int func_00364F90();
extern "C" void func_00367AC0(int, int, int, int);
extern "C" int func_003D5660(void*, void*, C_0084A2C0*, void*);
extern "C" void func_0038A000(int, void*);
extern "C" void func_004A9560(char* s) {
    G* g = D_00872F48;
    char* pa = g->a;
    char* pb = g->b;
    C_0084A2C0 v(*(f32*)(s + 0x19C), *(f32*)(s + 0x1A0), *(f32*)(s + 0x1A4));
    if (*(u8*)(s + 0x1AC)) {
        if (func_0038A810()) {
            func_00367AC0(func_00364F90(), D_0087F7B0[0], *(int*)(s + 0x1A8), 0);
        }
        return;
    }
    if (func_003D5660(pb, pa, &v, s + 0xC0)) {
        *(u8*)(s + 0x1AC) = 1;
        func_0038A000(0xC8, s + 0xC0);
    }
}
