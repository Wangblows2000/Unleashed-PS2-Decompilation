// Family template (TENTATIVE): owner = func_@A0@(state); owner->unk@N0@ = 0; owner->unk@N1@ = 1; owner->unk@N2@ = 0;
// func_@A1@(owner + @N3@, 0, owner); owner->unk@N4@ = 1; owner->unk@N5@ = 1; func_@A2@(owner, 0). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* state);
extern "C" void func_@A1@(void* p, s32 a, void* owner);
extern "C" void func_@A2@(void* owner, s32 a);
extern "C" void func_@SELF@(void* state) {
    u8* o = func_@A0@(state);
    *(u32*)(o + @N0@) = 0;
    *(u32*)(o + @N1@) = 1;
    *(u32*)(o + @N2@) = 0;
    func_@A1@(o + @N3@, 0, o);
    *(u32*)(o + @N4@) = 1;
    *(u32*)(o + @N5@) = 1;
    func_@A2@(o, 0);
}
