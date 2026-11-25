// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that releases a counted array
// (pointer at +0, counter pointer at +4): if (cnt && --*cnt == 0) { func_@A0@(px); delete cnt; }.
// func_@A0@ has the body of operator delete (probably operator delete[]; not named, address-based).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p);
struct CD_@SELF@ {
    void* px;
    s32* cnt;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (cnt) {
        if (--*cnt == 0) {
            func_@A0@(px);
            delete cnt;
        }
    }
}
