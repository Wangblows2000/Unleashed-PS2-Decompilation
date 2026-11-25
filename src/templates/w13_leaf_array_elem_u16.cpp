// Family template: returns the u16 at +@N0@ of element i of an array of @N1@-byte records starting at this. Real
// names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Rec_@SELF@ {
    u8 unk0[@N0@];
    u16 val;
    u8 unk1[@N1@ - @N0@ - 2];
};
extern "C" u16 func_@SELF@(W13Rec_@SELF@* self, s32 i) {
    return self[i].val;
}
