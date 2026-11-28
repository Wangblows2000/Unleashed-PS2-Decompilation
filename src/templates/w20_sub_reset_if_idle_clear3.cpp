// Family template: sub = self + @N0@; if (!func_@A0@(sub)) { func_@A1@(sub, 0); func_@A2@(sub, 0.0f);
// func_@A3@(sub, 0); func_@A4@(sub, 0); self[@N1@] = 0; word[@N2@] = 0; self[@N3@] = 0; }. Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" int func_@A0@(void* p);
extern "C" void func_@A1@(void* p, int v);
extern "C" void func_@A2@(void* p, f32 v);
extern "C" void func_@A3@(void* p, int v);
extern "C" void func_@A4@(void* p, int v);
extern "C" void func_@SELF@(u8* self) {
    if (!func_@A0@(self + @N0@)) {
        func_@A1@(self + @N0@, 0);
        func_@A2@(self + @N0@, 0.0f);
        func_@A3@(self + @N0@, 0);
        func_@A4@(self + @N0@, 0);
        self[@N1@] = 0;
        *(u32*)(self + @N2@) = 0;
        self[@N3@] = 0;
    }
}
