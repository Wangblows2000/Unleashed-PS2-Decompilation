// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body: if the pointer at +@N0@ is set,
// free it through func_@A0@(p - 16) (inline helper with its own null check) and clear it.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p);
static inline void W7FreeCookie_@A0@(void* q) {
    if (q) func_@A0@((char*)q - 16);
}
struct CD_@SELF@ {
    ~CD_@SELF@();
#if @N0@ > 0
    u8 pad0[@N0@];
#endif
    void* p;
};
CD_@SELF@::~CD_@SELF@() {
    if (p) {
        W7FreeCookie_@A0@(p);
        p = 0;
    }
}
