// Family template (TENTATIVE): owner = func_@A0@(state); if func_@A1@(owner): func_@A2@(owner, owner->unk@N0@ if set,
// else &D_@A3@) (two call sites). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
extern u8 D_@A3@[];
u8* func_@A0@(void* state);
s32 func_@A1@(void* owner);
void func_@A2@(void* owner, void* desc);
}
extern "C" void func_@SELF@(void* state) {
    u8* o = func_@A0@(state);
    if (func_@A1@(o)) {
        if (*(void**)(o + @N0@)) {
            func_@A2@(o, *(void**)(o + @N0@));
        } else {
            func_@A2@(o, D_@A3@);
        }
    }
}
