// Family template: fills @N0@ consecutive 8-byte elements at this with the 8-byte $gp constant D_@A0@ (ld/sd,
// counted do-while loop) and returns this. Likely an inlined array-member default constructor; element type and
// names unknown (s64 chosen for the 8-byte ld/sd copy).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s64 D_@A0@;
extern "C" s64* func_@SELF@(s64* self) {
    s64* p;
    s32 n;
    n = @N0@;
    p = self;
    do {
        *p = D_@A0@;
        p++;
    } while (--n > 0);
    return self;
}
