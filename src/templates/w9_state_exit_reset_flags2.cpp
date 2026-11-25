// Family template (TENTATIVE, variant of w9_state_exit_reset_flags): owner = func_@A0@(state); if func_@A1@(owner) then func_@A2@(owner, 0);
// func_@A3@(owner, 2); owner words +@N0@, +@N1@, +@N2@ = 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
u8* func_@A0@(void* state);
s32 func_@A1@(void* owner);
void func_@A2@(void* owner, s32 a);
void func_@A3@(void* owner, s32 a);
}
extern "C" void func_@SELF@(void* state) {
    u8* o = func_@A0@(state);
    if (func_@A1@(o)) {
        func_@A2@(o, 0);
    }
    func_@A3@(o, 2);
    *(u32*)(o + @N0@) = 0;
    *(u32*)(o + @N1@) = 0;
    *(u32*)(o + @N2@) = 0;
}
