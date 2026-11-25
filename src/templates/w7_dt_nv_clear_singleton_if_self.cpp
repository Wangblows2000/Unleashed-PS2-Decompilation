// Family template: MW C++ non-virtual destructor of CD_@SELF@ (no destructible members) with a user body that
// clears the global instance pointer D_@A0@ when it points to this object.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct CD_@SELF@;
extern CD_@SELF@* D_@A0@;
struct CD_@SELF@ {
    s32 unk0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (D_@A0@ == this) D_@A0@ = 0;
}
