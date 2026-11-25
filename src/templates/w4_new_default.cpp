// Family template: factory `return new CC_@A0@;` -- operator new(@N0@) then, if non-null, the out-of-line
// default constructor at @A0@. Object size is an integer placeholder; class name is a placeholder
// (CC_<constructor address>).
// SYMBOL: func_@SELF@
#include "common.h"
struct CC_@A0@ {
    CC_@A0@();
    u8 unk0[@N0@];
};
extern "C" CC_@A0@* func_@SELF@(void) {
    return new CC_@A0@;
}
