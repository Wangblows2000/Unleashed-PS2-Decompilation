// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, no base) with a member array at +0 of 8
// elements of 0x10 bytes (out-of-line destructor CD_@A1@, destroyed with __destroy_arr) followed by the vptr at
// +0x128. User body: func_@A2@(this). Deleting path calls operator delete (__dl__FPv). Placeholder class names.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 d[0x10];
    ~CD_@A1@();
};
#endif
struct C_@A0@ {
    CD_@A1@ a[8];
    u8 pad0[0x128 - 0x80];
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A2@(this);
}
