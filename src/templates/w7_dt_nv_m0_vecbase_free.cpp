// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 is a vector-like container (two
// nested inline destructors); the inner one frees its buffer (word at +@N0@) with operator delete after an
// explicit null check. Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void __dl__FPv(void* p);
struct W7VecImp {
#if @N0@ > 0
    u8 pad0[@N0@];
#endif
    void* buf;
    ~W7VecImp() {
        if (buf) __dl__FPv(buf);
    }
};
struct W7Vec {
    W7VecImp imp;
    ~W7Vec() {}
};
struct CD_@SELF@ {
    W7Vec m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
