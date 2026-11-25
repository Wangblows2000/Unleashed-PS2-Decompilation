// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that frees the buffer at +0
// through func_@A0@(buffer, count * 4) (count at +4) and clears the buffer pointer.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p, u32 size);
struct CD_@SELF@ {
    void* buf;
    u32 count;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(buf, count * 4);
    buf = 0;
}
