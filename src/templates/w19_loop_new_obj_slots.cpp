// Family template: for N0 entries, create an object (size 0x20) with out-of-line ctor CC_@A2@(*(self+N1)), store it in the slot table at self+N2 at index idx taken from table D_@A0@, call func_@A3@, then set first word from D_@A1@[idx]. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A0@[];
extern u32 D_@A1@[];
struct CC_@A2@ { u32 first; u8 pad[0x1C]; CC_@A2@(void* p); };
extern "C" void func_@A3@(CC_@A2@* o);
struct W19S_@SELF@ { u8 pad[@N2@]; CC_@A2@* objs[1]; };
extern "C" void func_@SELF@(W19S_@SELF@* s) {
    for (s32 i = 0; i < @N0@; i++) {
        u32 idx = D_@A0@[i];
        s->objs[idx] = new CC_@A2@(*(void**)((u8*)s + @N1@));
        func_@A3@(s->objs[idx]);
        s->objs[idx]->first = D_@A1@[idx];
    }
}
