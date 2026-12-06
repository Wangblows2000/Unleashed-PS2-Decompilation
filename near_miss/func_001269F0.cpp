// near miss: 23/58, 0x13E beql vs beq; a-regs vs v-regs; !b not materialised
#include "common.h"
struct S { s32 t; char pad4[0x60]; u8* p64; s32 n68; };
static inline bool sep(bool b, s32 t) { return b && (t == 0x2E || t == 0x5B); }
static inline bool chk(bool b, s32 t) { bool n = !b; if (n || sep(b, t)) return true; return false; }
extern "C" bool func_001269F0(S* s) {
    s32 t = s->t;
    switch (t) {
    case 0x3D:
    case 0x28:
    case 0x119:
    case 0x12F:
    case 0x130:
    case 0x121:
    case 0x122:
    case 0x13D:
    case 0x13E:
        return false;
    case 0x13F:
        return false;
    }
    bool b = *(s->p64 + ((s->n68 - 1) << 3)) != 0;
    return chk(b, t);
}
