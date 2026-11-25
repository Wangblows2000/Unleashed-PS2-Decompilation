// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 (container-like, inline
// destructor) erases its contents when the word returned by func_@A0@(this) is non-zero:
//   if (*func_@A0@(m)) func_@A1@(m, *func_@A0@(m));
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void** func_@A0@(void* self);
extern "C" void func_@A1@(void* self, void* node);
#ifndef DEF_W7_TREE_@A0@_@A1@
#define DEF_W7_TREE_@A0@_@A1@
struct W7Tree_@A0@_@A1@ {
    s32 unk0;
    ~W7Tree_@A0@_@A1@() {
        if (*func_@A0@(this) != 0) {
            func_@A1@(this, *func_@A0@(this));
        }
    }
};
#endif
struct CD_@SELF@ {
    W7Tree_@A0@_@A1@ m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
