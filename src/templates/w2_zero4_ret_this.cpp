// Family template: constructor zeroing four words and returning this. Owners unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkFourWords {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};
extern "C" UnkFourWords* func_@SELF@(UnkFourWords* self) {
    self->unk0 = 0;
    self->unk4 = 0;
    self->unk8 = 0;
    self->unkC = 0;
    return self;
}
