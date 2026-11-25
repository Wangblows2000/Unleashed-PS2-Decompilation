// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0) : CD_@A1@ (destructor out of line,
// flags 0) with a user body: func_@A2@(word at +@N0@, 1); func_@A3@(this, @N1@); func_@A4@().
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* p, s32 n);
extern "C" void func_@A3@(void* self, s32 n);
extern "C" void func_@A4@();
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    void* p;
};
C_@A0@::~C_@A0@() {
    func_@A2@(p, 1);
    func_@A3@(this, @N1@);
    func_@A4@();
}
