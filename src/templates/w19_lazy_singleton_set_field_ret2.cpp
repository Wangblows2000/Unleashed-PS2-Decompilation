// Family template: lazily construct a static object (guard byte and pointer in $gp, atexit registration), then store N0 at +0x2C of it and return 2. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[11]; s32 f2C; };
extern W19M D_@A0@;
extern W19B D_@A1@;
extern W19M* D_@A2@;
extern s8 D_@A3@;
extern "C" void func_@A4@(W19M* m);
extern "C" void func_@A5@();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" s32 func_@SELF@() {
    if (!D_@A2@) {
        if (!D_@A3@) {
            func_@A4@(&D_@A0@);
            func_00539F80(&D_@A0@, func_@A5@, &D_@A1@);
            D_@A3@ = 1;
        }
        D_@A2@ = &D_@A0@;
    }
    D_@A2@->f2C = @N0@;
    return 2;
}
