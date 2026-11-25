// Family template: tail call func_@A0@(little-endian 32-bit value read byte-wise from b) (first argument unused).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u32 v);
extern "C" void func_@SELF@(void* self, u8* b) {
    func_@A0@(b[0] | (b[1] << 8 | (b[3] << 24 | b[2] << 16)));
}
