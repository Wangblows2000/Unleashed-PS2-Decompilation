// Family template: tail call func_@A0@(word at +@N0@, v[0], v[1]) with v the third argument. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u32 a, f32 x, f32 y);
extern "C" void func_@SELF@(u8* self, void* b, f32* v) {
    func_@A0@(*(u32*)(self + @N0@), v[0], v[1]);
}
