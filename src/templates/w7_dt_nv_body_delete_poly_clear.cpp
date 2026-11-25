// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body: if the pointer at +@N0@ is set,
// delete it (virtual destructor slot 0, flags 1) and clear it. Deleting path calls operator delete (__dl__FPv).
// Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct W7Poly {
    virtual ~W7Poly();
};
struct CD_@SELF@ {
    ~CD_@SELF@();
#if @N0@ > 0
    u8 pad0[@N0@];
#endif
    W7Poly* p;
};
CD_@SELF@::~CD_@SELF@() {
    if (p) {
        delete p;
        p = 0;
    }
}
