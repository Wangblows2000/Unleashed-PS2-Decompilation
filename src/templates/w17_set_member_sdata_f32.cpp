// Family template: self->f32 @N0@ = D_@A0@ (a float global in small data, loaded via $gp). 12 bytes. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 D_@A0@;
extern "C" void func_@SELF@(u8* o) {
    *(f32*)(o + @N0@) = D_@A0@;
}
