// Family template: *self += N0 (pointer iterator step); returns self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8** func_@SELF@(u8** self) {
    *self += @N0@;
    return self;
}
