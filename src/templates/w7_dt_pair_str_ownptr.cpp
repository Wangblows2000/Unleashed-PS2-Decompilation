// Family template: MW C++ non-virtual destructor of CD_@SELF@ = { MSL string at 0; owning pointer at +0xC }
// (layout of a pair<const string, owner>). The owner's inline destructor deletes a polymorphic object
// (virtual destructor, slot 0, flags 1); then the string destructor (long form when bit 0 of the first word is
// set: operator delete on the data pointer at +8). Interpretation TENTATIVE.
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
struct W7Poly {
    virtual ~W7Poly();
};
struct W7OwnPtr {
    W7Poly* p;
    ~W7OwnPtr() { delete p; }
};
struct CD_@SELF@ {
    W7Str first;
    W7OwnPtr second;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
