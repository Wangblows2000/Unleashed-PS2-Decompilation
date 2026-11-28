// release two members with redundant checks, clear 4 words
// Names unknown.
#include "common.h"
extern "C" void func_000D6C10(void* p);
struct O { u32 w0; u32 w4; u8* w8; u8* wC; };
static inline void rel(u8*& p) { if (p) { if (p) func_000D6C10(p - 0x10); p = 0; } }
extern "C" void func_003DCB20(O* o) {
    if (o->w8) { if (o->w8) func_000D6C10(o->w8 - 0x10); o->w8 = 0; }
    if (o->wC) { if (o->wC) func_000D6C10(o->wC - 0x10); o->wC = 0; }
    o->w0 = 0;
    o->w4 = 0;
    o->w8 = 0;
    o->wC = 0;
}
