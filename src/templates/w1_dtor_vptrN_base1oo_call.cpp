// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A2@ (destructor out of line, called
// with flags 0); the body calls func_@A1@(this) (name unknown). @N0@ bytes of data precede the vptr at @N0@.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A1@(void* self);
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A2@();
};
#endif
struct C_@A0@ : CD_@A2@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A1@(this);
}
