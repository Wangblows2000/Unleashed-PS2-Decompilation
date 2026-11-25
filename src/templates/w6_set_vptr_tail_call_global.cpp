// Family template: stores the address D_@A0@ at offset @N0@ of `this`, then tail-calls
// func_@A1@(this, D_@A2@ + @N1@) (the global is read before the store) where D_@A2@ is a small-data global pointer. Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern u8* D_@A2@;
extern "C" void func_@A1@(u8* self, u8* p);
extern "C" void func_@SELF@(u8* self) {
    u8* p = D_@A2@ + @N1@;
    *(u8**)(self + @N0@) = D_@A0@;
    func_@A1@(self, p);
}
