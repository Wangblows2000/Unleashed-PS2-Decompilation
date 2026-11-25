// Family template: allocator<pair<const string, boost::function<...> > >::destroy(pointer p) { p->~value_type(); }
// (allocator object unused). Inline ~function (boost 1.34 clear(): if vtable and vtable->manager,
// manager(functor, functor, destroy_functor_tag = 1); vtable = 0) at +0xC, then the MSL string destructor at 0
// (long form when bit 0 of the first word is set: operator delete on the data pointer at +8).
// Layout from the code; interpretation TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_ALLOC_DESTROY_PAIR_STR_FUNC
#define DEF_W10_ALLOC_DESTROY_PAIR_STR_FUNC
extern "C" void __dl__FPv(void* p);
struct W10Str {
    u32 w0;
    u32 w4;
    char* data;
    ~W10Str() {
        if (w0 & 1) __dl__FPv(data);
    }
};
struct W10FuncBuffer {
    u32 w[2];
};
struct W10FuncVtable {
    void (*manager)(W10FuncBuffer* in, W10FuncBuffer* out, int op);
};
struct W10Func {
    W10FuncVtable* vtable;
    W10FuncBuffer functor;
    ~W10Func() {
        if (vtable) {
            if (vtable->manager) vtable->manager(&functor, &functor, 1);
            vtable = 0;
        }
    }
};
struct W10PairStrFunc {
    W10Str first;
    W10Func second;
};
struct W10Allocator {};
#endif
extern "C" void func_@SELF@(W10Allocator* self, W10PairStrFunc* p) {
    p->~W10PairStrFunc();
}
