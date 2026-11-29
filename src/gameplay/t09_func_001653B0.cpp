#include "common.h"
struct N { char pad[0xC]; s32 val; N* child; char pad2[4]; s32 key; };
extern "C" N* func_001653A0(N** p);
extern "C" s32 func_00165380(s32* p);
extern "C" s32 func_00165390(N** p);
extern "C" void func_001654B0(N* n, s32 v);
extern "C" void func_001653B0(N* n, s32 key, s32 val) {
    if (n->key == key) n->val = val;
    n = n->child;
    if (!n) return;
    if (n->key == key) n->val = val;
    n = n->child;
    if (!n) return;
    if (n->key == key) n->val = val;
    n = n->child;
    if (!n) return;
    if (n->key == key) n->val = val;
    if (!n->child) return;
    N* m = func_001653A0(&n->child);
    s32 k = func_00165380(&m->key);
    if (k == key) func_001654B0(m, val);
    if (func_00165390(&m->child)) func_001653B0(func_001653A0(&m->child), key, val);
}
