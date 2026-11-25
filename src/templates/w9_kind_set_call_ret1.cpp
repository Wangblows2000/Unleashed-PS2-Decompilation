// Family template (TENTATIVE): if this->unk@N0@ is 1, 3, 6, 11 or 14: func_@A0@(this + @N1@, @N2@); return 1.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 a);
extern "C" s32 func_@SELF@(u8* self) {
    switch (*(s32*)(self + @N0@)) {
    case 1:
    case 3:
    case 6:
    case 11:
    case 14:
        func_@A0@(self + @N1@, @N2@);
        break;
    }
    return 1;
}
