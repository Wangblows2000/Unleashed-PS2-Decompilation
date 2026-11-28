// Family template: out-of-line destructor of a map value_type pair CD_@SELF@ (MSL string at 0, struct of two 20-byte boost::function at +0xC); the members are
// destroyed in reverse order through their inline destructors; deleting path calls operator delete.
// Companion of the w16 tree-erase templates (called from their level-1 expansion). Layout TENTATIVE.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
void operator delete(void* p);
#ifndef DEF_W16_STR
#define DEF_W16_STR
struct W16Str {
    u32 w0;
    u32 w4;
    char* data;
    ~W16Str() {
        if (w0 & 1) operator delete(data);
    }
};
#endif
#ifndef DEF_W16_FN20
#define DEF_W16_FN20
struct W16FnVtable {
    void (*manager)(void* in, void* out, s32 op);
};
struct W16Function20 {
    W16FnVtable* vtable;
    u32 functor[4];
    ~W16Function20() {
        if (vtable) {
            if (vtable->manager) vtable->manager(&functor, &functor, 1);
            vtable = 0;
        }
    }
};
struct W16Fn2 {
    W16Function20 a;
    W16Function20 b;
};
#endif

struct CD_@SELF@ {
    W16Str first;
    W16Fn2 second;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
