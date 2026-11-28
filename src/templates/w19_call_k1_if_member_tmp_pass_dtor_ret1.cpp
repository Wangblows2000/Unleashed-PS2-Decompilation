// Family template: func_@A0@(self, 1); if (member@N0@) { u8 t[16]; func_@A1@(t, G); func_@A2@(self, t); func_@A3@(t, -1); return 1; } return 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern s32 D_@A4@;
extern "C" void func_@A0@(u8* self, s32 k);
extern "C" void func_@A1@(u8* t, s32 g);
extern "C" void func_@A2@(u8* self, u8* t);
extern "C" void func_@A3@(u8* t, s32 k);
extern "C" s32 func_@SELF@(u8* self) {
    func_@A0@(self, 1);
    if (*(s32*)(self + @N0@)) {
        u8 t[16];
        func_@A1@(t, D_@A4@);
        func_@A2@(self, t);
        func_@A3@(t, -1);
        return 1;
    }
    return 0;
}
