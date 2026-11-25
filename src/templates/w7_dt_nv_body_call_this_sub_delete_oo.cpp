// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body: func_@A0@(this, this + @N0@); then
// if the pointer at +@N1@ is set, delete it (non-virtual out-of-line destructor CD_@A1@, flags 1) and clear it.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* self, void* sub);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    s32 unk0;
    ~CD_@A1@();
};
#endif
struct CD_@SELF@ {
    ~CD_@SELF@();
    u8 pad0[@N0@];
    s32 sub;
    u8 pad1[@N1@ - @N0@ - 4];
    CD_@A1@* p;
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(this, &sub);
    if (p) {
        delete p;
        p = 0;
    }
}
