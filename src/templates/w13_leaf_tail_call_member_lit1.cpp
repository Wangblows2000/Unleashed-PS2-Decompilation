// Family template: tail call func_@A0@(word at +@N0@, 1.0f) (1.0f is the small-data literal D_008709A8). Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_008709A8;
extern "C" void func_@A0@(u32 a, f32 f);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(*(u32*)(self + @N0@), D_008709A8);
}
