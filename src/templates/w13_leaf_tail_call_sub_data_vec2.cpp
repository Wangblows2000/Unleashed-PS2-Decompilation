// Family template: tail call func_@A0@(this + @N0@, D_@A1@, v[0], v[1]) with v the second argument. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" char D_@A1@[];
extern "C" void func_@A0@(void* p, const char* s, f32 x, f32 y);
extern "C" void func_@SELF@(u8* self, f32* v) {
    func_@A0@(self + @N0@, D_@A1@, v[0], v[1]);
}
