// near miss: 16/18, outer blez target out not none; none lacks daddu v0
#include "common.h"
struct Node { char pad[0xC]; Node* next; unsigned f:1; unsigned sz:31; };
struct L { char pad[8]; s32 count; char pad2[8]; Node* head; };
extern "C" u32 func_000D5310(L* s) {
    u32 r = 0;
    if (s->count > 0) {
        if (s->count <= 0) return 0;
        for (Node* n = s->head; n; n = n->next) {
            if (r < n->sz) r = n->sz;
        }
    }
    return r;
}
