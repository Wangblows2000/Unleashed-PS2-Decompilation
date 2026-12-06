// near miss: 7/33 (15/33 with mwcps2-2.3.3), original keeps dead beql delay-slot source copies
#include "common.h"
struct S_00159710 {
    void* p0;
    s32 size;
    s32 pos;
};
extern "C" s32 func_00159710(S_00159710* s, s32 off, s32 whence) {
    switch (whence) {
    case 0:
        s->pos = off = s->pos + off;
        break;
    case 1:
        off = s->size - off;
        break;
    case 2:
        break;
    default:
        return -1;
    }
    if (off < 0) return -1;
    if (off > s->size) return -1;
    s->pos = off;
    return off;
}
