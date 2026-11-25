// Family template: returns whether bit mask @N1@ is set in the word at +@N0@ (andi + sltu). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13FlagHolder_@SELF@ {
    u8 unk0[@N0@];
    u32 flags;
};
extern "C" bool func_@SELF@(W13FlagHolder_@SELF@* self) {
    return (self->flags & @N1@) != 0;
}
