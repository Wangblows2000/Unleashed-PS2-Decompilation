// Family template: func_@A0@(this + @N0@, 0, @N1@) as a tail call (memset-like clear of an embedded array,
// TENTATIVE). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 v, u32 n);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@, 0, @N1@);
}
