#include "common.h"
struct P { s32 w; u8 a, b, c, d; };
struct T { char pad[4]; void* h; };
extern "C" s32 func_00137030(void* h);
extern "C" s32 func_001374D0(void* h, s32 x);
extern "C" s32 func_00137050(void* h);
extern "C" s32 func_00136F20(void* h, s32 x);
extern "C" void func_00138220(void* h, P* p);
extern "C" void func_001342C0(T* t) {
    if (func_001374D0(t->h, func_00137030(t->h))) {
        s32 w = func_00137050(t->h);
        s32 b = func_00136F20(t->h, -1);
        void* h = t->h;
        P p;
        p.a = 10;
        p.b = b;
        p.w = w;
        p.c = 0;
        p.d = 0;
        func_00138220(h, &p);
    }
}
