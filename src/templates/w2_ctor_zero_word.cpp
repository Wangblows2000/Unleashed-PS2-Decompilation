// Family template: a constructor-like function zeroing the first word and returning this
// (`sw $zero, 0($a0); jr $ra; daddu $v0, $a0`), e.g. iterator()/shared_count()/scoped_ptr() default
// construction. Owners unknown; address-based free function.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkWord0 {
    u32 unk0;
};
extern "C" UnkWord0* func_@SELF@(UnkWord0* self) {
    self->unk0 = 0;
    return self;
}
