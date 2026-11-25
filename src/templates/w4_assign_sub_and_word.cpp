// Family template: member-wise assignment: func_@A0@(this+@N0@, &other+@N0@) (sub-object assignment), then
// copy the 32-bit member at +@N1@. Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* dst, const void* src);
extern "C" void func_@SELF@(u8* self, const u8* other) {
    func_@A0@(self + @N0@, other + @N0@);
    *(s32*)(self + @N1@) = *(const s32*)(other + @N1@);
}
