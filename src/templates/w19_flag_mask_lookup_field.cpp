// Family template: if both flag bytes at 0xD4/0xD5 set, return (mask & field of func_@A0@(self)) != 0, else 0. Names unknown.
#include "common.h"
struct W19R_@SELF@ {
#if @N0@ > 0
    u8 pad[@N0@];
#endif
    u32 f;
};
struct W19S_@SELF@ { u8 pad[0xD4]; u8 b0; u8 b1; };
extern "C" W19R_@SELF@* func_@A0@(W19S_@SELF@* s);
// SYMBOL: func_@SELF@
extern "C" s32 func_@SELF@(W19S_@SELF@* s, u32 m) {
    if (!s->b0 || !s->b1) return 0;
    return (m & func_@A0@(s)->f) != 0;
}
