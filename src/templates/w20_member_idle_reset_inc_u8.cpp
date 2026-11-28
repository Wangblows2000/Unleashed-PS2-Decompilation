// SYMBOL: func_@SELF@
#include "common.h"
// If !check(self+@N0@) { m(self+N0, 0); m(self+N0, 1.0f); m(self+N0, 0); m(self+N0, 0); self->u8[@N1@]++; }
extern "C" int func_@A0@(void*);
extern "C" void func_@A1@(void*, int);
extern "C" void func_@A2@(void*, f32);
extern "C" void func_@A3@(void*, int);
extern "C" void func_@A4@(void*, int);
extern "C" void func_@SELF@(u8* self) {
    if (!func_@A0@(self + @N0@)) {
        func_@A1@(self + @N0@, 0);
        func_@A2@(self + @N0@, 1.0f);
        func_@A3@(self + @N0@, 0);
        func_@A4@(self + @N0@, 0);
        self[@N1@]++;
    }
}
