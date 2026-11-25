// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body: if the pointer at +0 is set,
// destroy the object explicitly (out-of-line destructor CD_@A0@) and free it with operator delete; then call
// func_@A1@(). Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A1@();
extern "C" void __dl__FPv(void* p);
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ { s32 unk0; ~CD_@A0@(); };
#endif
struct CD_@SELF@ {
    CD_@A0@* p;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    CD_@A0@* q = p;
    if (q) {
        q->~CD_@A0@();
        __dl__FPv(q);
    }
    func_@A1@();
}
