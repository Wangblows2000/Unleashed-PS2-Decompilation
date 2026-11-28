// Family template: return *(s32*)(func_@A0@(b, 0) + 0x18) >= 16. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* a, s32 b);
extern "C" s32 func_@SELF@(void* self, void* b) {
    return (*(s32*)(func_@A0@(b, 0) + 0x18) < 16) ^ 1;
}
