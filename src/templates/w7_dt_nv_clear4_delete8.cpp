// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body: clears the word at +@N0@ and
// deletes (explicit null check) the object (trivial destructor) pointed to by the word at +@N1@.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct W7Pod {
    s32 unk0;
};
struct CD_@SELF@ {
    ~CD_@SELF@();
#if @N0@ > 0
    u8 pad0[@N0@];
#endif
    s32 a;
#if @N1@ - @N0@ - 4 > 0
    u8 pad1[@N1@ - @N0@ - 4];
#endif
    W7Pod* b;
};
CD_@SELF@::~CD_@SELF@() {
    a = 0;
    if (b) delete b;
}
