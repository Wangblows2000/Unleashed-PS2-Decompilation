// Family template: MW C++ non-virtual destructor of CD_@SELF@ (no destructible members) with a user body: if the
// global D_@A0@ is set, func_@A1@(D_@A0@, this). Deleting path calls operator delete (__dl__FPv).
// Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern void* D_@A0@;
extern "C" void func_@A1@(void* mgr, void* obj);
struct CD_@SELF@ {
    s32 unk0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (D_@A0@) func_@A1@(D_@A0@, this);
}
