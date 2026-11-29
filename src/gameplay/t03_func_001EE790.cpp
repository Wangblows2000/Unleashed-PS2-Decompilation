#include "common.h"
struct O { char pad[0x11A8]; s32 cur; s32 max; s32 on; };
static inline s32 mn(s32 a, s32 b) { if (b < a) return b; return a; }
static inline s32 mx(s32 a, s32 b) { if (a < b) return b; return a; }
extern "C" void func_001EE790(O* o, s32 d) {
    if (o->on) {
        s32& c = o->cur;
        c = mx(mn(c + d, o->max), 0);
    }
}
