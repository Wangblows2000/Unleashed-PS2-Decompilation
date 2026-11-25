// Family template: stores the address D_@A0@ (a vtable-like table) at offset @N0@ of `this`, then
// tail-calls func_@A1@(this, arg + @N1@). Meaning of the table and the callee unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void func_@A1@(u8* self, u8* p);
extern "C" void func_@SELF@(u8* self, u8* arg) {
    *(u8**)(self + @N0@) = D_@A0@;
    func_@A1@(self, arg + @N1@);
}
