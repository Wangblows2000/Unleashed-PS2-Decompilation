// Family template: object at self+@N0@ initialised with string D_@A0@; a stack temporary (8 bytes, vptr D_@A6@
// stored at +0, then dtor-like call with 0) is built by func_@A2@(tmp, obj, D_@A0@, D_@A1@, 1); a signed byte
// from func_@A4@(func_@A3@()) selects one of three strings (cases 0, 1, 2) passed to func_@A5@(obj, D_@A0@,
// D_@A7@, D_X). Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[], D_@A1@[], D_@A7@[], D_@A8@[], D_@A9@[], D_@A10@[], D_@A6@[];
extern "C" void func_@A11@(void* o, void* s);
extern "C" void func_@A2@(void* tmp, void* o, void* a, void* b, int f);
extern "C" void func_@A12@(void* tmp, int f);
extern "C" void* func_@A3@();
extern "C" s8 func_@A4@(void* p);
extern "C" void func_@A5@(void* o, void* a, void* b, void* c);
extern "C" void func_@SELF@(u8* self) {
    func_@A11@(self + @N0@, D_@A0@);
    u32 tmp[2];
    func_@A2@(tmp, self + @N0@, D_@A0@, D_@A1@, 1);
    tmp[0] = (u32)D_@A6@;
    func_@A12@(tmp, 0);
    switch (func_@A4@(func_@A3@())) {
    case 0: func_@A5@(self + @N0@, D_@A0@, D_@A7@, D_@A8@); break;
    case 1: func_@A5@(self + @N0@, D_@A0@, D_@A7@, D_@A9@); break;
    case 2: func_@A5@(self + @N0@, D_@A0@, D_@A7@, D_@A10@); break;
    }
}
