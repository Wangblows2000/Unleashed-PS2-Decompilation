// Family template: MSL-like formatting state fix-up (TENTATIVE; stream/num_put helper): state word +0x48, u16
// format flags +0x32, fill char +0x30. If state bit 0: with flag 0x20 clear state bit 0, otherwise clear state
// bit 1, set fill '0' and replace flag bits 0xB0 by 0x10. Then if state bit 1 and flag 0x800, clear state bit 1. Flag tests are narrowed to
// u16 (fmtflags as unsigned short).
// SYMBOL: func_@SELF@
#include "common.h"
struct W16FmtState {
    u8 unk0[0x30];
    char fill;
    u8 pad31;
    u16 flags;
    u8 pad34[0x14];
    u32 state;
};
extern "C" void func_@SELF@(W16FmtState* s) {
    u32 f = s->state;
    if (f & 1) {
        if ((u16)(s->flags & 0x20)) {
            s->state = f & ~1;
        } else {
            s->state = f & ~2;
            s->fill = '0';
            s->flags = (u16)(s->flags & 0xFF4F) | 0x10;
        }
    }
    f = s->state;
    if ((f & 2) && (u16)(s->flags & 0x800)) s->state = f & ~2;
}
