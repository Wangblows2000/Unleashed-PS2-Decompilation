/*
 * func_001586D0 -- SLUS_218.46, 0x001586D0, 68 bytes. Names are placeholders.
 * r = sq_getinstanceup(a, b, &t, 0x80000002); if r < 0 returns -1; else returns t->v4() (virtual, vptr at object start).
 * TENTATIVE: parameter types; class layout; meaning of slot 4.
 */
#include "common.h"
class W { public: virtual s32 v0(); virtual s32 v1(); virtual s32 v2(); virtual s32 v3(); virtual s32 v4(); };
extern "C" s32 sq_getinstanceup(void* a, void* b, void* c, u32 d);
extern "C" s32 func_001586D0(void* a, void* b) {
    W* t;
    s32 r = sq_getinstanceup(a, b, &t, 0x80000002);
    if (r < 0) {
        return -1;
    }
    return t->v4();
}
