// Family template: `return func_@A0@(a, b, *(s32*)((u8*)(i * 96) + (s32)b + @N0@))` tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a, u8* b, s32 c);
extern "C" void* func_@SELF@(void* a, u8* b, s32 i) {
    return func_@A0@(a, b, *(s32*)((u8*)(i * 96) + (s32)b + @N0@));
}
