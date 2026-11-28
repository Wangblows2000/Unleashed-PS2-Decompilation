// Family template: if flag bit 31 at +N0 is clear: set it, call func_@A0@(&arr[i], arg) for each of count entries (8-byte entries at +N2, count at +N3), then func_@A1@(par + N4, self), func_@A2@(arg, self). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19E_@SELF@ { u32 a, b; };
struct W19S_@SELF@ {
    u8 pad0[@N0@];
    u32 flags;
#if @N1@ - @N0@ - 4 > 0
    u8 pad1[@N1@ - @N0@ - 4];
#endif
    u8* par;
#if @N2@ - @N1@ - 4 > 0
    u8 pad2[@N2@ - @N1@ - 4];
#endif
    W19E_@SELF@* arr;
#if @N3@ - @N2@ - 4 > 0
    u8 pad3[@N3@ - @N2@ - 4];
#endif
    u32 n;
};
extern "C" void func_@A0@(W19E_@SELF@* e, void* a);
extern "C" void func_@A1@(void* p, W19S_@SELF@* s);
extern "C" void func_@A2@(void* a, W19S_@SELF@* s);
extern "C" void func_@SELF@(W19S_@SELF@* s, void* arg) {
    if (!(s->flags & 0x80000000)) {
        s->flags |= 0x80000000;
        for (u32 i = 0; i < s->n; i++) func_@A0@(&s->arr[i], arg);
        func_@A1@(s->par + @N4@, s);
        func_@A2@(arg, s);
    }
}
