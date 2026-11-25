// Family template: MW C++ non-virtual destructor of CD_@SELF@ (no destructible members) with a user body that
// clears the global word D_@A0@. Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern void* D_@A0@;
struct CD_@SELF@ {
    s32 unk0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    D_@A0@ = 0;
}
