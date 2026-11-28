// Family template: round n up to a power of two bucket in 8..0x400 (thresholds 8, 0x10 ... 0x200), as early returns.
// No placeholders (members are byte-identical).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u32 n) {
    if (n > 0x200) return 0x400;
    if (n > 0x100) return 0x200;
    if (n > 0x80) return 0x100;
    if (n > 0x40) return 0x80;
    if (n > 0x20) return 0x40;
    if (n > 0x10) return 0x20;
    if (n > 8) return 0x10;
    return 8;
}
