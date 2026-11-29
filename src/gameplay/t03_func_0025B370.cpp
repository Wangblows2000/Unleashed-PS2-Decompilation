#include "common.h"
struct Ent { s32 a; s32 off; };
struct H { s32 x; u32 n; s32 arr; };
extern "C" H* func_0025B370(void* self, char* base) {
    H* h = (H*)(base + *(s32*)(base + 8));
    h->arr += (s32)base;
    for (u32 i = 0; i < h->n; i++) ((Ent*)h->arr)[i].off += (s32)base;
    return h;
}
