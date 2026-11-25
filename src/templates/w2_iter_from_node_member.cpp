// Family template: construct a one-word object (iterator/handle) from the pointer member at offset @N0@ of the
// argument: `self->unk0 = other->field;` with no return value (e.g. container begin() returning an iterator
// through the hidden pointer, or a node link copy). Owners unknown; members addressed by offset.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u32* self, u8* other) {
    *self = *(u32*)(other + @N0@);
}
