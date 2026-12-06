#include "common.h"
class N38 { public: virtual void v0(s32 f); char pad[0xC]; N38* next; u32 sz; u32 hash; };
struct T38 { N38** tab; u32 cap; s32 cnt; };
extern "C" void __dla__FPv_thunk(void* p, u32 n);
extern "C" void func_0014AD20(T38* t, N38* node) {
    u32 idx = node->hash & (t->cap - 1);
    N38** bucket = t->tab + idx;
    N38* n = *bucket;
    N38* prev = 0;
    while (n) {
        if (n == node) {
            if (prev) prev->next = n->next;
            else *bucket = n->next;
            t->cnt--;
            u32 sz = n->sz;
            n->v0(-1);
            __dla__FPv_thunk(n, sz + 0x20);
            return;
        }
        prev = n;
        n = n->next;
    }
}
