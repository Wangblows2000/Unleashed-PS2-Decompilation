// Family template: returns byte at self+0xA048 (needs lui). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 func_@SELF@(u8* self) {
    return self[0xA048];
}
