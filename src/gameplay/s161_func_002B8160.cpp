#include "common.h"
struct Rd { s32 e0; s32 e1; s32 pos; char* buf; };
extern "C" u32 func_002B8160(Rd* r) {
    u32 v = *(u32*)(r->buf + r->pos);
    if (r->e1 != r->e0)
        v = ((v & 0xFF000000) >> 24 | (v & 0xFF0000) >> 8) | (v & 0xFF00) << 8 | (v & 0xFF) << 24;
    return v;
}
