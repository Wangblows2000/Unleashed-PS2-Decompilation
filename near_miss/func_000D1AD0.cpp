// near miss: 56/66, final copy block: li v0,1 hoisted before stores (v1 temp)
#include "common.h"
struct M { char pad[0x14]; s32 u14; };
extern M* D_00872C58;
extern "C" void* func_000DE120(M* s, void* key, s32* out);
extern "C" bool func_00504520(void* a, void* b, void* c, s32 d, bool e, bool f, s32 g);
struct Q { u32 flags; void* key; s32 u8; s32 idx; s32 u10; };
struct E { s32 a; void* p; };
struct T { char pad[8]; E* tab; };
struct O { char pad[0x40]; s32 u40; s32 u44; s32 u48; s32 u4c; };
static inline s32 Copy(O* o, Q* q) {
    o->u40 = q->idx;
    o->u44 = q->u10;
    o->u4c = 0;
    return 1;
}
extern "C" s32 func_000D1AD0(void* self, O* o, Q* q, T* t) {
    s32 d;
    s32 mode = 2;
    if (q->flags & 0x100) goto copy;
    {
        void* p;
        if (q->key) {
            if (!D_00872C58) return -1;
            s32 tmp;
            p = func_000DE120(D_00872C58, q->key, &tmp);
            if (D_00872C58->u14) mode = 0;
        } else {
            d = 0;
            p = t->tab[q->idx].p;
            q->idx = 0;
        }
        bool e, f;
        if (q->flags & 0x200) { e = false; f = false; } else { e = false; f = true; }
        if (func_00504520(p, o, q, d, e, f, mode) == 0) return -1;
        return 1;
    }
copy:
    return Copy(o, q);
}
