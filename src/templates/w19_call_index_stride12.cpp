// Family template: return *(u8**)func_@A0@() + b * 12. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8** func_@A0@(void);
extern "C" u8* func_@SELF@(void* self, s32 b) {
    return *func_@A0@() + b * 12;
}
