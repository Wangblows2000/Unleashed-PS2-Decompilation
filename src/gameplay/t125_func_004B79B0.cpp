#include "common.h"
extern "C" char D_00803100[];
extern "C" char D_00803110[];
extern "C" char D_00803120[];
extern "C" char D_00803130[];
extern "C" char D_00803070[];
struct Obj { char pad[0x1CC]; char m1CC[0x664 - 0x1CC]; s16 h664; };
extern "C" s32 func_00217440(void* p, void* a, const char* s);
extern "C" s32 func_00217530(void* p, void* a, const char* s);
extern "C" f32 func_002181F0(void* p, void* a);
extern "C" f32 func_00218290(void* p, void* a);
extern "C" void func_00218A70(void* p, void* a, const char* s, s32 n);
extern "C" bool func_004B79B0(Obj* self, void* a) {
    bool b0 = false;
    bool b1 = false;
    bool b2 = false;
    bool b3 = false;
    if (func_00217440(self->m1CC, a, D_00803100)) {
        if (func_00217530(self->m1CC, a, D_00803100)) b0 = true;
        f32 t = func_002181F0(self->m1CC, a);
        if (t >= 0.7f * func_00218290(self->m1CC, a)) func_00218A70(self->m1CC, a, D_00803070, self->h664);
    } else if (func_00217440(self->m1CC, a, D_00803110)) {
        if (func_00217530(self->m1CC, a, D_00803110)) b1 = true;
        f32 t = func_002181F0(self->m1CC, a);
        if (t >= 0.3f * func_00218290(self->m1CC, a)) func_00218A70(self->m1CC, a, D_00803070, self->h664);
    } else if (func_00217440(self->m1CC, a, D_00803120)) {
        if (func_00217530(self->m1CC, a, D_00803120)) b2 = true;
        f32 t = func_002181F0(self->m1CC, a);
        if (t >= 0.75f * func_00218290(self->m1CC, a)) func_00218A70(self->m1CC, a, D_00803070, self->h664);
    } else if (func_00217440(self->m1CC, a, D_00803130)) {
        if (func_00217530(self->m1CC, a, D_00803130)) b3 = true;
        f32 t = func_002181F0(self->m1CC, a);
        if (t >= 0.675f * func_00218290(self->m1CC, a)) func_00218A70(self->m1CC, a, D_00803070, self->h664);
    }
    return b0 || b1 || b2 || b3;
}
