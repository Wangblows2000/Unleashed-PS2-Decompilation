// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body: if the count at +@N0@ is non-zero,
// func_@A0@(buffer at +0, count * 8). Deleting path calls operator delete (__dl__FPv). Placeholder class names.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p, u32 size);
struct CD_@SELF@ {
    void* buf;
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    u32 count;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (count) func_@A0@(buf, count * 8);
}
