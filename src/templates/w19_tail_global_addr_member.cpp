// Family template: `func_@A1@(&D_@A0@, *(u32*)(self + @N0@))` as a tail call (global outside small data).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" void func_@A1@(void* g, u32 v);
extern "C" void func_@SELF@(u8* self) {
    func_@A1@(D_@A0@, *(u32*)(self + @N0@));
}
