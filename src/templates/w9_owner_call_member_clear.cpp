// Family template (TENTATIVE): owner = func_@A0@(state); func_@A1@(owner->unk@N0@); owner->unk@N1@ = 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* state);
extern "C" void func_@A1@(void* p);
extern "C" void func_@SELF@(void* state) {
    u8* o = func_@A0@(state);
    func_@A1@(*(void**)(o + @N0@));
    *(u32*)(o + @N1@) = 0;
}
