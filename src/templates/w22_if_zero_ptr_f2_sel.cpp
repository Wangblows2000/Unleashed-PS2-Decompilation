// Family template: if (this->unkN0 == 0) { p = this->unkN1; if (p) { if (flag) func_@A0@(p, D_@A1@); else func_@A2@(p); } }
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 D_@A1@;
extern "C" void func_@A0@(void* p, u32 a);
extern "C" void func_@A2@(void* p);
extern "C" void func_@SELF@(u8* self, s32 flag) {
    if (*(u32*)(self + @N0@) == 0) {
        void* p = *(void**)(self + @N1@);
        if (p) {
            if (flag) func_@A0@(p, D_@A1@);
            else func_@A2@(p);
        }
    }
}
