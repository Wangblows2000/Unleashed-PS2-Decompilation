// Family template: boost::function clear(): `if (vtable) { if (vtable->manager) vtable->manager(functor,
// functor, destroy_functor_tag = 1); vtable = 0; }` with the vtable pointer at +0 and the functor buffer at +4.
// Layout from the code (boost 1.3x function_base, TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_BFCLEAR
#define DEF_W12_BFCLEAR
struct W12FnVtbl { void (*manager)(void* in, void* out, s32 op); };
struct W12Function {
    W12FnVtbl* vtable;
    u8 functor[8];
};
#endif
extern "C" void func_@SELF@(W12Function* f) {
    if (f->vtable) {
        if (f->vtable->manager) f->vtable->manager(f->functor, f->functor, 1);
        f->vtable = 0;
    }
}
