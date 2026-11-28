// Family template: if (func_@A0@(self, @N0@)) { func_@A1@(self, 1); self->f(@N1@) += 1.0f; } else if (func_@A2@(self,
// word[@N2@])) func_@A3@(self, 1). Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" int func_@A0@(void* o, int m);
extern "C" void func_@A1@(void* o, int v);
extern "C" int func_@A2@(void* o, int v);
extern "C" void func_@A3@(void* o, int v);
extern "C" void func_@SELF@(u8* self) {
    if (func_@A0@(self, @N0@ << 16)) {
        func_@A1@(self, 1);
        *(f32*)(self + @N1@) = *(f32*)(self + @N1@) + 1.0f;
    } else if (func_@A2@(self, *(int*)(self + @N2@))) {
        func_@A3@(self, 1);
    }
}
