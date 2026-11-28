// Family template: constructor of the virtual-base stream class of w16_dt_vbase_stream_base (basic_ostream-
// style, TENTATIVE), written out as a plain function because the vtable and constructor naming conventions
// cannot both verify: when constructing the complete object (flag != 0) set the virtual-base pointer to
// this + 8 and construct the virtual base (vptr D_@A0@ of CD, then D_@A1@); store vptrs D_@A2@ (+4) and D_@A3@
// (virtual base) and the MW displacement word (vbase + 0x48); then init(sb) through func_@A4@(vbase, sb),
// tie (+0x40) = 0, fill (+0x44) = ' '. Returns this.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" u8 D_@A1@[];
extern "C" u8 D_@A2@[];
extern "C" u8 D_@A3@[];
extern "C" void func_@A4@(u8* vb, void* sb);
extern "C" u8* func_@SELF@(u8* self, int complete, void* sb) {
    if ((s16)complete) {
        *(u8**)self = self + 8;
        *(void**)(self + 8) = D_@A0@;
        *(void**)(self + 8) = D_@A1@;
    }
    *(void**)(self + 4) = D_@A2@;
    **(void***)self = D_@A3@;
    u8* vb = *(u8**)self;
    *(s32*)(vb + 0x48) = (self + 8) - vb;
    u8* v = *(u8**)self;
    func_@A4@(v, sb);
    *(u32*)(v + 0x40) = 0;
    v[0x44] = 0x20;
    return self;
}
