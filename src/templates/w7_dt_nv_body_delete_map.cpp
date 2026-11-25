// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that destroys (explicit inline
// destructor after a null check) and frees with operator delete the map-like object at +0, whose inline
// destructor erases through func_@A0@(m, root) if root at m+4 is set.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void __dl__FPv(void* p);
extern "C" void func_@A0@(void* self, void* root);
struct W7Map_@A0@ {
    s32 unk0;
    void* root;
    ~W7Map_@A0@() {
        if (root) func_@A0@(this, root);
    }
};
struct CD_@SELF@ {
    W7Map_@A0@* p;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    W7Map_@A0@* q = p;
    if (q) {
        q->~W7Map_@A0@();
        __dl__FPv(q);
    }
}
