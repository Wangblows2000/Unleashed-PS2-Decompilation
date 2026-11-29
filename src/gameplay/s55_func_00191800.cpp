#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" s32 func_002C5000(s32, s32, s32, s32);
struct M { u8 b0; u8 p[3]; s32 w4; };
extern M* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_00880130[];
struct Ent { s32 a; s32 b; s32 id; u8 f; };
struct X { u8 p[0x6D0]; Ent* ents; };
extern "C" void func_00191800(X* x, s32 idx) {
    Ent* e = (Ent*)((u8*)x->ents + (idx << 4));
    s32 id = e->id;
    if (id != -1) {
        if (!D_00873264) {
            if (!D_00872C2C) {
                func_002C2510(D_00874A00);
                __register_global_object(D_00874A00, (void*)func_002C2570, D_00880130);
                D_00872C2C = 1;
            }
            D_00873264 = (M*)D_00874A00;
        }
        M* m = D_00873264;
        if (m != 0 && m->b0 != 0 && m->w4 != 0) func_002C5000(m->w4, id, -1, -1);
        e->a = -1;
        e->b = 10;
        e->id = -1;
        e->f = 0;
    }
}
