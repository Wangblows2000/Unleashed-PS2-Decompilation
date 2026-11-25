// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body: func_@A0@(buffer at +@N0@,
// (count at +0 << 2) + (count << 4)). Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p, u32 size);
struct CD_@SELF@ {
    u32 count;
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    void* buf;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(buf, (count << 2) + (count << 4));
}
