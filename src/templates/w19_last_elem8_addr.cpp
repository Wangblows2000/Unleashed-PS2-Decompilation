// Family template: address of the last 8-byte element: begin + (count - 1) * 8 (words at +0 and +4). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Vec_@SELF@ { u8* begin; s32 count; };
extern "C" u8* func_@SELF@(W19Vec_@SELF@* self) {
    return self->begin + (self->count - 1) * 8;
}
