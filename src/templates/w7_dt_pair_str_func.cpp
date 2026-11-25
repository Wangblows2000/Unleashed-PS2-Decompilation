// Family template: MW C++ non-virtual destructor of CD_@SELF@ = { MSL string at 0; boost::function at +0xC }
// (layout of a pair<const string, function<...> >). Inline ~function (clear(): if vtable and vtable->manager,
// manager(functor, functor, destroy_functor_tag = 1); vtable = 0), then the string destructor (long form when
// bit 0 of the first word is set: operator delete on the data pointer at +8). Interpretation TENTATIVE.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void __dl__FPv(void* p);
struct W7Str {
    u32 w0;
    u32 w4;
    char* data;
    ~W7Str() {
        if (w0 & 1) __dl__FPv(data);
    }
};
struct W7FuncBuffer {
    u32 w[2];
};
struct W7FuncVtable {
    void (*manager)(W7FuncBuffer* in, W7FuncBuffer* out, int op);
};
struct W7Func {
    W7FuncVtable* vtable;
    W7FuncBuffer functor;
    ~W7Func() {
        if (vtable) {
            if (vtable->manager) vtable->manager(&functor, &functor, 1);
            vtable = 0;
        }
    }
};
struct CD_@SELF@ {
    W7Str first;
    W7Func second;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
