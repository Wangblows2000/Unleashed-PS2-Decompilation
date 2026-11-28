// Family template: r = get(self->u32); if (self->flag == 0 && r == 1) { flag = r; r = f(g(), (s16)self->s16); } return r
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@A0@(u32);
extern "C" void* func_@A1@();
extern "C" u32 func_@A2@(void*, int);
extern "C" u32 func_@SELF@(u8* self) {
    u32 r = func_@A0@(*(u32*)(self + 0x1A0));
    if (*(u32*)(self + 0x1A4) == 0 && r == 1) {
        *(u32*)(self + 0x1A4) = r;
        r = func_@A2@(func_@A1@(), *(s16*)(self + 0x19C));
    }
    return r;
}
