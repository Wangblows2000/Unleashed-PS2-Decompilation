// near miss: 62/64, case 1 beq+nop vs beql (compiler block)
#include "common.h"
struct Ev00920120 {
    s32 u0;
    s32 u4;
    f32 f8;
    s32 uC;
};
struct Ent00920120 {
    Ev00920120* evs;
    s32 n;
};
struct S00920120 {
    char pad[0xC88];
    s32 iC88;
    s32 iC8C;
    char padC90[0x173C - 0xC90];
    Ent00920120* p173C;
    char pad1740[0x1798 - 0x1740];
    s32 n1798;
    s32 i179C;
    Ent00920120* cur() { return (n1798 > i179C) ? &p173C[i179C] : 0; }
};
extern "C" s32 func_00920120(S00920120* s, s32 frame) {
    if (s->cur()) {
    s32 r = 1;
    s32 n = s->cur()->n;
    Ev00920120* e = s->cur()->evs;
    f32 f = (f32)frame;
    for (s32 i = 0; i < n; i++, e++) {
        if (f < e->f8) continue;
        if (e->u0 != 0) {
            e->u0 = 0;
            switch (e->u4) {
            case 4:
                s->iC88 = 1;
            case 1:
                r = 0;
                break;
            case 5:
                r = 0;
                break;
            case 6:
                s->iC8C = 1;
                r = 0;
                break;
            }
        }
    }
    return r;
    }
    return 0;
}
