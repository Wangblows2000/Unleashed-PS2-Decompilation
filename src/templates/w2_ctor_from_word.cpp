// Family template: one-word constructor storing its argument and returning this (`sw $a1, 0($a0); jr $ra;
// daddu $v0, $a0`), e.g. iterator(node*) / explicit wrapper(T*) constructors. Owners unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkWord0 {
    u32 unk0;
};
extern "C" UnkWord0* func_@SELF@(UnkWord0* self, u32 v) {
    self->unk0 = v;
    return self;
}
