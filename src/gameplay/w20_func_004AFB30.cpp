// Returns the absolute difference between a table entry indexed by the halfword at +0x678 and the halfword at +0x664.
// Names unknown.
#include "common.h"
extern "C" s16 D_00802D20[];
struct O { u8 p[0x664]; s16 h664; u8 p2[0x678 - 0x666]; s16 h678; };
extern "C" s16 func_004AFB30(O* o) {
    s16 d = D_00802D20[o->h678] - o->h664;
    if (d < 0) d = -d;
    return d;
}
