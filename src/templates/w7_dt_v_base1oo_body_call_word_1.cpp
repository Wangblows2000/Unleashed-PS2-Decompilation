// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +@N0@) : CD_@A1@ (destructor out of
// line, called with flags 0) with a user body that calls func_@A2@(word at +@N1@, 1).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* p, s32 n);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A1@();
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
#if @N1@ - @N0@ - 4 > 0
    u8 pad0[@N1@ - @N0@ - 4];
#endif
    void* p;
};
C_@A0@::~C_@A0@() {
    func_@A2@(p, 1);
}
