#include "common.h"
struct A { void* p0; void* p4; };
struct B { s32 w0; f32 f4; f32 f8; };
extern "C" void* func_00522210(void* p);
extern "C" void func_00527C80(void* a, void* b, void* c);
extern "C" s32 func_00518EE0(f32* out, s32 fl, f32 a, f32 b, f32 c);
extern "C" void func_005226B0(A* a, A* b, B* c, f32 t);
extern "C" void func_00522C90(A* d, A* s, B* b, f32 t) {
    *d = *s;
    d->p4 = (char*)d + 8;
    func_00527C80(d->p4, s->p4, func_00522210(d->p0));
    s32 fl = b->w0;
    if (fl & 2) {
        f32 r;
        if (func_00518EE0(&r, fl, b->f4, b->f8, t)) func_005226B0(d, s, b, r);
    }
}
