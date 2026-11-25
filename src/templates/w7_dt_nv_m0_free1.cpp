// Family template: MW C++ non-virtual destructor of CD_@SELF@ whose member at +0 (one inline destructor level)
// frees its buffer (word at +@N0@) with operator delete after an explicit null check.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void __dl__FPv(void* p);
struct W7Buf {
#if @N0@ > 0
    u8 pad0[@N0@];
#endif
    void* buf;
    ~W7Buf() {
        if (buf) __dl__FPv(buf);
    }
};
struct CD_@SELF@ {
    W7Buf m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
