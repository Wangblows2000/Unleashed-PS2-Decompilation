#include "common.h"
struct T { u8 on; char p[3]; void* h; };
extern "C" void func_002C2510(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C5000(void*, int, int, int);
extern "C" u8 D_00874A00[];
extern "C" u8 D_00890F70[];
extern "C" void func_002C2570();
extern "C" T* D_00873264;
extern "C" s8 D_00872C2C;
struct O { char pad[0xAE8]; int v; };
extern "C" void func_003A75D0(O* o) {
    int v = o->v;
    if (v >= 0) {
        if (!D_00873264) {
            if (!D_00872C2C) {
                func_002C2510(D_00874A00);
                func_00539F80(D_00874A00, (void*)func_002C2570, D_00890F70);
                D_00872C2C = 1;
            }
            D_00873264 = (T*)D_00874A00;
        }
        T* t = D_00873264;
        if (t && t->on && t->h) func_002C5000(t->h, v, -1, -1);
    }
}
