// Family template: `return &func_@A1@(func_@A0@(a))->member_@N0@;` -- two chained lookups, returning the
// address of a member of the final object. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_FUNC_@A0@
#define DEF_FUNC_@A0@
extern "C" u8* func_@A0@(void* a);
#endif
#ifndef DEF_FUNC_@A1@
#define DEF_FUNC_@A1@
extern "C" u8* func_@A1@(void* a);
#endif
extern "C" u8* func_@SELF@(void* a) {
    return func_@A1@(func_@A0@(a)) + @N0@;
}
