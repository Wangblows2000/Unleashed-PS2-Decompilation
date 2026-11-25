// Family template: constructor zeroing two words and returning this (e.g. boost::shared_ptr<T>() : px(0), pn()).
// Owners unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkTwoWords {
    u32 unk0;
    u32 unk4;
};
extern "C" UnkTwoWords* func_@SELF@(UnkTwoWords* self) {
    self->unk0 = 0;
    self->unk4 = 0;
    return self;
}
