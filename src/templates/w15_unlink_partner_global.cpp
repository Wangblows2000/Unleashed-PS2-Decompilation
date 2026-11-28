// Family template: unlinks a mutually linked partner (pointer at +0xD20): if set, the global D_@A0@ moves from
// this to the partner, a partner pointing back is cleared (its link and its word at +0xB80), then the link is
// cleared; otherwise D_@A0@ is cleared if it is this. Seed ENM_DAY 0x00912DF0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15Lk_@SELF@;
extern "C" W15Lk_@SELF@* D_@A0@;
struct W15Lk_@SELF@ { u8 pad0[0xB80]; s32 w; u8 pad1[0xD20 - 0xB80 - 4]; W15Lk_@SELF@* link; };
extern "C" void func_@SELF@(W15Lk_@SELF@* s) {
    if (s->link) {
        if (D_@A0@ == s) D_@A0@ = s->link;
        if (s->link->link == s) {
            s->link->link = 0;
            s->link->w = 0;
        }
        s->link = 0;
    } else if (D_@A0@ == s) {
        D_@A0@ = 0;
    }
}
