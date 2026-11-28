// Family template: p = this->unkN0; if (!p) return 1; if (this->unkN1) return (u8)!func_@A0@(p); return func_@A0@(p).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* p);
extern "C" s32 func_@SELF@(u8* self) {
    void* p = *(void**)(self + @N0@);
    if (!p) return 1;
    if (*(u32*)(self + @N1@)) return (u8)!func_@A0@(p);
    return func_@A0@(p);
}
