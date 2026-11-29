#include "common.h"
struct Rd { s32 e0; s32 e1; s32 pos; char* buf; };
extern "C" u16 func_002B81C0(Rd* r) {
    u16 v = *(u16*)(r->buf + r->pos);
    if (r->e1 != r->e0)
        v = (u16)(((v & 0xFF00) >> 8) | ((v & 0xFF) << 8));
    return v;
}
