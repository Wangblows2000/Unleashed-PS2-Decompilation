#include "common.h"
struct S_003BC7F0 {
    s32 size;
    s32 head;
    s32 tail;
    u8 full;
};
extern "C" s32 func_003BC7F0(S_003BC7F0* p, s32 i) {
    s32 tail = p->tail;
    s32 head = p->head;
    s32 r;
    s32 bad;
    if (head < tail) {
        if (head <= i && i < tail) {
            r = i - 1;
            bad = r < head;
            if (!bad) return r;
        }
    } else if (head > tail || (p->full && head == tail)) {
        if (head <= i && i < p->size) {
            r = i - 1;
            bad = r < head;
            if (!bad) return r;
        } else if (i >= 0 && i < tail) {
            r = i - 1;
            if (r < 0) {
                r = p->size - 1;
                bad = r < head;
                if (!bad) return r;
            } else {
                return r;
            }
        }
    }
    return -1;
}
