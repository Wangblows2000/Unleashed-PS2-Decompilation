// Family template: returns the address of +@N1@ inside the object pointed to by the member at +@N0@.
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Inner_@SELF@ {
    u8 unk0[@N1@];
    u32 unkN1;
};
struct W13Outer_@SELF@ {
    u8 unk0[@N0@];
    W13Inner_@SELF@* inner;
};
extern "C" u32* func_@SELF@(W13Outer_@SELF@* self) {
    return &self->inner->unkN1;
}
