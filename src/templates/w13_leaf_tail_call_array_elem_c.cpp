// Family template: tail call func_@A0@(&(word array at word +@N0@)[i], c). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u32* p, void* c);
extern "C" void func_@SELF@(u8* self, s32 i, void* c) {
    func_@A0@(&(*(u32**)(self + @N0@))[i], c);
}
