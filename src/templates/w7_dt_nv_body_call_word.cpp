// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that passes the word at +@N0@ to
// func_@A0@. Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p);
struct CD_@SELF@ {
    ~CD_@SELF@();
#if @N0@ > 0
    u8 pad0[@N0@];
#endif
    void* p;
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(p);
}
