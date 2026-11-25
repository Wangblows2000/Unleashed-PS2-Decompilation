// Family template: tail call func_@A0@((@N0@ << 16) | @N1@, @N2@, 1, 0) (constant arguments; an id-like value
// first). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u32 id, s32 a, s32 b, s32 c);
extern "C" void func_@SELF@() {
    func_@A0@(((u32)@N0@ << 16) | @N1@, @N2@, 1, 0);
}
