#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct G { char p[0xD0]; char a[0x10]; char b[0x10]; };
extern "C" G* D_00872F48;
extern "C" int func_003D5660(void*, void*, C_0084A2C0*, void*);
extern "C" void func_0037B040();
extern "C" void func_0037B070();
extern "C" void func_0037B140(f32);
extern "C" void func_004A98B0(char* s) {
    G* g = D_00872F48;
    char* pa = g->a;
    char* pb = g->b;
    C_0084A2C0 v(*(f32*)(s + 0x19C), *(f32*)(s + 0x1A0), *(f32*)(s + 0x1A4));
    if (func_003D5660(pb, pa, &v, s + 0xC0)) {
        if (*(int*)(s + 0x1A8) == 0) func_0037B040();
        else func_0037B070();
        *(u8*)(s + 0x1B0) = 1;
    } else {
        if (*(u8*)(s + 0x1B0)) {
            f32 t = *(f32*)(s + 0x1AC);
            if (t >= 0.0f) func_0037B140(t);
        }
        *(u8*)(s + 0x1B0) = 0;
    }
}
