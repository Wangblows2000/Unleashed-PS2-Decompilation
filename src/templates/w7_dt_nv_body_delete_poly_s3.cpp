// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that deletes the polymorphic object
// at +@N0@ (virtual destructor in slot 3, called with flags 1 after a null check).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct W7PolyS3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~W7PolyS3();
};
struct CD_@SELF@ {
    ~CD_@SELF@();
#if @N0@ > 0
    u8 pad0[@N0@];
#endif
    W7PolyS3* p;
};
CD_@SELF@::~CD_@SELF@() {
    delete p;
}
