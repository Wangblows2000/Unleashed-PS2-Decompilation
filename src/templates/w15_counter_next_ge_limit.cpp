// Family template: returns whether the counter word at +@N0@ plus one has reached the limit word at +@N1@
// (`!(cnt + 1 < limit)`: slt + xori). Hand-written from ENM_DAY 0x009270E0; field roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return !(*(s32*)(self + @N0@) + 1 < *(s32*)(self + @N1@));
}
