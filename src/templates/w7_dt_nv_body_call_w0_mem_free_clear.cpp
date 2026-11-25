// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that calls func_@A0@(word at +0);
// member at +@N0@ (inline destructor): if its pointer at +@N1@ (absolute) is set, func_@A1@(p) and clear it.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* p);
struct W7Holder {
#if @N1@ - @N0@ > 0
    u8 pad[@N1@ - @N0@];
#endif
    void* p;
    ~W7Holder() {
        if (p) {
            func_@A1@(p);
            p = 0;
        }
    }
};
struct CD_@SELF@ {
    void* w0;
    u8 pad0[@N0@ - 4];
    W7Holder m;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(w0);
}
