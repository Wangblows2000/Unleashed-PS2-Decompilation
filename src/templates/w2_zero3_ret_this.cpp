// Family template: constructor zeroing three words and returning this (e.g. a vector/list default
// constructor {begin, end, capacity} = 0). Owners unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkThreeWords {
    u32 unk0;
    u32 unk4;
    u32 unk8;
};
extern "C" UnkThreeWords* func_@SELF@(UnkThreeWords* self) {
    self->unk0 = 0;
    self->unk4 = 0;
    self->unk8 = 0;
    return self;
}
