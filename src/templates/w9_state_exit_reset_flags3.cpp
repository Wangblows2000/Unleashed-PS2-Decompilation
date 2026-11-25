// Family template (TENTATIVE, variant of w9_state_exit_reset_flags with func_@A3@(owner, 1) and a mode check):
// owner = func_@A0@(state); if func_@A1@(owner) then func_@A2@(owner, 0);
// func_@A3@(owner, 0); owner words +@N0@, +@N1@, +@N2@ = 0;
// if owner->unk1060 == 1 then owner->unkD34 = 4, owner->unk10C0 = 0. Names UNKNOWN.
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
    func_@A3@(o, 1);
    *(u32*)(o + @N0@) = 0;
    *(u32*)(o + @N1@) = 0;
    *(u32*)(o + @N2@) = 0;
    if (*(s32*)(o + 0x1060) == 1) {
        *(u32*)(o + 0xD34) = 4;
        *(u32*)(o + 0x10C0) = 0;
    }
}
