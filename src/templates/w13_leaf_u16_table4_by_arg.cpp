// Family template: returns the u16 at the start of element b of a table D_@A0@ of 4-byte records (first argument
// unused). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Rec4 {
    u16 a;
    u16 b;
};
extern "C" W13Rec4 D_@A0@[];
extern "C" u16 func_@SELF@(void* self, s32 i) {
    return D_@A0@[i].a;
}
