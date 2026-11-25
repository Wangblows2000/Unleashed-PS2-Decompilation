// Family template: store the address of a member at offset @N0@ of the argument into a one-word object
// (`self->unk0 = &other->field;`), e.g. container end() returning an iterator on its header via the hidden
// pointer. Owners unknown; members addressed by offset.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u32* self, u8* other) {
    *self = (u32)(other + @N0@);
}
