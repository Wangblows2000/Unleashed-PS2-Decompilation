// Family template: delegate call: if the target object at +0x28 is set and its u16 flags at +4 have neither
// bit 0x01 nor 0x10, calls (target->*pmf)(this) with the pointer to member function stored at +0x1C (through
// MW __ptmf_scall). Seed 0x000D28B0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15PmfTgt_@SELF@ { u32 unk0; u16 flags; };
struct W15PmfDel_@SELF@;
typedef void (W15PmfTgt_@SELF@::*W15PmfFn_@SELF@)(W15PmfDel_@SELF@* d);
struct W15PmfDel_@SELF@ { u8 pad0[0x1C]; W15PmfFn_@SELF@ fn; W15PmfTgt_@SELF@* target; };
extern "C" void func_@SELF@(W15PmfDel_@SELF@* d) {
    W15PmfTgt_@SELF@* t = d->target;
    if (t) {
        if (!(t->flags & 0x11)) (t->*d->fn)(d);
    }
}
