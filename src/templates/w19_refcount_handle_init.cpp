// Family template: self[0] = 0x8000000 | @N0@; self[1] = b; if (self[0] & 0x8000000) ++((s32*)self[1])[1]; return self. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32* func_@SELF@(s32* self, s32* b) {
    self[0] = 0x8000000 | @N0@;
    self[1] = (s32)b;
    if (self[0] & 0x8000000) {
        s32* r = (s32*)self[1];
        r[1] = r[1] + 1;
    }
    return self;
}
