// Family template: o = this->word at +@N0@ (pointer); returns false if o's word at +@N1@ is set, otherwise
// whether o's u8 at +@N2@ equals @N3@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    u8* o = *(u8**)(self + @N0@);
    if (*(s32*)(o + @N1@)) return false;
    return *(o + @N2@) == @N3@;
}
