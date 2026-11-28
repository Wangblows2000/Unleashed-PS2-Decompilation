#include "common.h"
struct P { s32 w; u8 a, b, c, d; };
struct T { char pad[4]; void* h; };
extern "C" s32 func_00137050(void* h);
extern "C" s32 func_00136F20(void* h, s32 x);
extern "C" void func_00138220(void* h, P* p);
extern "C" void func_00124AC0(T* t, s32 a) {
    s32 d = func_00137050(t->h);
    s32 c = func_00137050(t->h);
    s32 w = func_00137050(t->h);
    s32 b = func_00136F20(t->h, -1);
    void* h = t->h;
    P p;
    p.b = b;
    p.a = a;
    p.w = w;
    p.c = c;
    p.d = d;
    func_00138220(h, &p);
}
