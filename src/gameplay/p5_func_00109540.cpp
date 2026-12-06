#include "common.h"
struct Node { char pad[4]; Node* next; s32 val; };
struct It { Node* p; It(Node* n) : p(n) {} void next() { p = p->next; } s32 get() const { return p->val; } };
struct S { char pad[0x130]; u32 count; char pad2[4]; Node* head; };
extern "C" s32 func_00109540(S* s, u32 idx) {
    It it(s->head);
    if (s->count == 0) return 0;
    if (!(idx < s->count)) return 0;
    for (u32 i = 0; i < idx; i++) it.next();
    return it.get();
}
