// Family template: allocator<pair<const string, owning pointer> >::destroy(pointer p) { p->~value_type(); }
// (allocator object unused). Inline destructor of the owning pointer at +0xC (delete through the virtual
// destructor, vtable slot 0), then the MSL string destructor at 0 (long form when bit 0 of the first word is set:
// operator delete on the data pointer at +8). Looks like pair<string, scoped_ptr/auto_ptr<T> > (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_ALLOC_DESTROY_PAIR_STR_OWNPTR
#define DEF_W10_ALLOC_DESTROY_PAIR_STR_OWNPTR
extern "C" void __dl__FPv(void* p);
struct W10StrB {
    u32 w0;
    u32 w4;
    char* data;
    ~W10StrB() {
        if (w0 & 1) __dl__FPv(data);
    }
};
struct W10PolyB {
    virtual ~W10PolyB();
};
struct W10OwnPtr {
    W10PolyB* p;
    ~W10OwnPtr() { delete p; }
};
struct W10PairStrOwnPtr {
    W10StrB first;
    W10OwnPtr second;
};
struct W10AllocatorB {};
#endif
extern "C" void func_@SELF@(W10AllocatorB* self, W10PairStrOwnPtr* p) {
    p->~W10PairStrOwnPtr();
}
