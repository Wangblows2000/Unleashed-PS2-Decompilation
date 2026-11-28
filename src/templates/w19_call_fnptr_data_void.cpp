// Family template: `if ((*(W19Fn_@SELF@*)D_@A0@)) (*(W19Fn_@SELF@*)D_@A0@)();` with D_@A0@ a function-pointer variable outside small data.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
typedef void (*W19Fn_@SELF@)(void);
extern "C" void func_@SELF@(void) {
    if ((*(W19Fn_@SELF@*)D_@A0@)) (*(W19Fn_@SELF@*)D_@A0@)();
}
