// Family template: `if ((*(W19Fn_@SELF@*)D_@A0@)) return (*(W19Fn_@SELF@*)D_@A0@)(a, 0); return 0;` (function pointer variable outside small data).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
typedef s32 (*W19Fn_@SELF@)(s32 a, s32 b);
extern "C" s32 func_@SELF@(s32 a) {
    if ((*(W19Fn_@SELF@*)D_@A0@)) return (*(W19Fn_@SELF@*)D_@A0@)(a, 0);
    return 0;
}
