#include "common.h"
struct Nd { char pad[0xC]; s32 next; };
struct St { u32 end; u32 start; char pad[4]; s32 head; char pad2[4]; Nd* nodes; char pad3[0x10]; s32 flag; };
extern "C" u32 func_0015B810(St* s, Nd* n, u32 r, s32 z);
extern "C" s32 func_0015C110(St* s, u32 start, u32 end, u32* oi, u32* orr) {
    s32 n = s->head;
    if (start >= end) return 0;
    s->start = start;
    s->end = end;
    u32 r;
    do {
        r = start;
        while (n != -1) {
            s->flag = 0;
            r = func_0015B810(s, &s->nodes[n], r, 0);
            if (!r) break;
            n = s->nodes[n].next;
        }
        start++;
        if (r) break;
    } while (start != end);
    if (!r) return 0;
    if (oi) *oi = start - 1;
    if (orr) *orr = r;
    return 1;
}
