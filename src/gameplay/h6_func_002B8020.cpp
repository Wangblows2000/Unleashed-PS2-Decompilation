#include "common.h"
struct H7U {
    u8 pad[8];
    u32 n8;
    u8 pad2[4];
    u32 lim;
};
extern "C" s32 func_002B81C0(H7U* s);
extern "C" s32 func_002B8020(H7U* s) {
    u32 r = (u32)func_002B81C0(s) & 0xFFFFu;
    u32 n = s->n8 + 2;
    s->n8 = n;
    u32 lim = s->lim;
    if (lim < n) {
        s->n8 = lim;
    }
    return (s32)r;
}
