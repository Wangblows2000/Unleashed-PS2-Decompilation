#include "common.h"

struct Key { char* s; int i; };
struct Node { char pad0[0x34]; int n; char pad38[4]; Key* keys; };
extern "C" Key* func_0067B5B0(Key* k, Key* base, u32 n, int sz, void* cmp);
extern "C" int func_00288FC0(const void* a, const void* b);

extern "C" int func_00289AB0(Node* t, char* s) {
    Key k;
    k.s = s;
    k.i = -1;
    Key* r = func_0067B5B0(&k, t->keys, t->n, 8, (void*)func_00288FC0);
    if (r) return r->i;
    return -1;
}
