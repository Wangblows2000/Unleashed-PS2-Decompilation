// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that calls virtual slot 1 of the
// object at +@N0@; member at +@N1@ (inline destructor): if its count at +@N2@ (absolute) is non-zero,
// func_@A0@(buffer at +@N1@, count). Deleting path calls operator delete (__dl__FPv). Placeholder names.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p, u32 n);
struct W7PolyV1 {
    virtual void v0();
    virtual void v1();
};
struct W7Buf {
    void* buf;
#if @N2@ - @N1@ - 4 > 0
    u8 pad[@N2@ - @N1@ - 4];
#endif
    u32 n;
    ~W7Buf() {
        if (n) func_@A0@(buf, n);
    }
};
struct CD_@SELF@ {
    ~CD_@SELF@();
#if @N0@ > 0
    u8 pad0[@N0@];
#endif
    W7PolyV1* obj;
    u8 pad1[@N1@ - @N0@ - 4];
    W7Buf m;
};
CD_@SELF@::~CD_@SELF@() {
    obj->v1();
}
