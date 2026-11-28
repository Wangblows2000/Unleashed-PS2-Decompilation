// Family template: return func_@A0@(func_@A1@()) with f32 chain. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A1@(void);
extern "C" f32 func_@A0@(f32 x);
extern "C" f32 func_@SELF@(void) {
    return func_@A0@(func_@A1@());
}
