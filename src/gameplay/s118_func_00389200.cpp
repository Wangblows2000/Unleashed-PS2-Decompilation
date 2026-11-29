#include "common.h"
struct S7C { f32 f[4]; int w[27]; };
struct O { char pad0[4]; S7C c0; int v80; S7C c1; int v100; S7C c2; int v180; f32 f184; f32 f188; int k; int m; };
extern "C" f32 D_00870124;
extern "C" f32 D_00870184;
extern "C" void func_00389370(O*, char*, int, f32);
extern "C" f32 func_00517E40(void*, void*);
extern "C" void func_00389200(O* t, char* s, f32 x, int key) {
    if (t->k == (int)0x80000000) {
        func_00389370(t, s, -1, x);
        return;
    }
    if (x < D_00870124) {
        func_00389370(t, s, key, x);
        return;
    }
    t->c0 = t->c2;
    t->v80 = t->v180;
    t->c1 = *(S7C*)s;
    t->v100 = *(int*)(s + 0x7C);
    t->f184 = 0.0f;
    t->f188 = x;
    t->k = key;
    t->m = 0;
    int i = 0;
    goto test;
body:
    {
        char* e = (char*)t + i * 36;
        if (func_00517E40(e + 0x2C, e + 0xAC) < D_00870184) t->m = 1 << i;
    }
    i++;
test:
    if (i < *(int*)(s + 0x7C)) goto body;
}
