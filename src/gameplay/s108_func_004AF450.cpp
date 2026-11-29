#include "common.h"
extern "C" void func_00525660(int);
extern "C" void func_00525760(int, int);
extern "C" void func_00525A30(int, void*, int, f32);
extern "C" void func_00525EC0();
struct T { char p[0x654]; f32 v; f32 d; f32 z; f32 e; };
#define W(o) (*(u32*)(s + (o)))
extern "C" void func_004AF450(char* s) {
    T* t = (T*)s;
    f32 n = t->v + t->e / t->d;
    t->v = n;
    if (n >= 1.0f) t->v = 1.0f;
    u32 c = (u32)(255.0f * t->v);
    W(0x5D8) = W(0x5E4) = W(0x5F0) = W(0x5FC) = 0;
    W(0x5FC) = c;
    W(0x5F0) = W(0x5F0) | c;
    W(0x5E4) = W(0x5E4) | W(0x5F0);
    W(0x5D8) = W(0x5D8) | W(0x5E4);
    func_00525660(1);
    func_00525760(1, 1);
    func_00525A30(1, s + 0x5D0, 4, -1.0f);
    func_00525EC0();
}
