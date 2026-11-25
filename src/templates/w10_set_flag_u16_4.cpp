// Family template: sets bit 0 of the u16 at +4. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u16*)(self + 4) |= 1;
}
