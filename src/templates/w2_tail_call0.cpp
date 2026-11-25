// Family template: a forwarding function whose whole body is one call with the arguments unchanged, compiled by
// MW as a tail jump (`j func; nop`), e.g. inline-wrapper members forwarding to an out-of-line implementation.
// @A0@ the callee. Owners unknown; address-based free functions.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@();
extern "C" void func_@SELF@() {
    func_@A0@();
}
