#include "common.h"
extern "C" s32 func_00681AF0(const char*);
extern "C" s32 func_0067EA78(const void*, const void*, u32);
extern "C" void* func_0067EB10(void*, const void*, u32);
extern "C" void* func_0013EAD0(u32);
extern "C" u8 D_0084B1E0[];
extern "C" u8 D_0084B1F0[];
struct N14AA80 {
    void* vt;
    s32 a;
    s32 b;
    s32 c;
    N14AA80* next;
    u32 len;
    u32 hash;
    char str[4];
};
struct T14AA80 {
    N14AA80** buckets;
    u32 size;
    u32 count;
};
extern "C" void func_0014AC50(T14AA80*, u32);
static inline u32 strhash(const char* s, u32 len) {
    u32 h = len;
    u32 step = (len >> 5) | 1;
    for (; len >= step; len -= step) {
        h ^= (h << 5) + (h >> 2) + (u16)*s++;
    }
    return h;
}
extern "C" N14AA80* func_0014AA80(T14AA80* t, const char* s, s32 len) {
    if (len < 0) len = func_00681AF0(s);
    u32 h = strhash(s, len);
    u32 idx = (t->size - 1) & h;
    N14AA80* n;
    for (n = t->buckets[idx]; n; n = n->next) {
        if (n->len == len && func_0067EA78(s, n->str, len) == 0) return n;
    }
    n = (N14AA80*)func_0013EAD0(len + 0x20);
    if (n) {
        n->vt = D_0084B1E0;
        n->a = 0;
        n->b = 0;
        n->vt = D_0084B1F0;
    }
    func_0067EB10(n->str, s, len);
    n->str[len] = 0;
    n->len = len;
    n->hash = strhash(s, n->len);
    n->next = t->buckets[idx];
    t->buckets[idx] = n;
    t->count++;
    if (t->count > t->size) func_0014AC50(t, t->size * 2);
    return n;
}
