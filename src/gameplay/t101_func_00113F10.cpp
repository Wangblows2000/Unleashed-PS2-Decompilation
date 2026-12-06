#include "common.h"
struct Ent { s32 f0; char* name; };
struct Lst { char p[4]; s32 n; Ent* e; };
struct X { char p[0xC]; Lst* l; };
struct T { char p[0x54]; void* f54; s32 f58; char p5C[0xC]; X* f68; };
extern "C" char D_007A9DD8[];
extern "C" s32 func_00681DD8(const char*, const char*, s32);
extern "C" s32 func_00114970(char*, char*, s32, Lst*);
extern "C" void func_00539630(void*, void*);
extern "C" void* func_000D6BE0(u32);
extern "C" void* func_00539830(void*, void*, void*, s32, s32);
extern "C" void CSfxNodeInfoTerrain_Construct();
extern "C" void CSfxNodeInfoTerrain_Destruct();
extern "C" s32 func_00113F10(T* t) {
    X* x = t->f68;
    if (!x) return 0;
    Lst* l = x->l;
    if (!l) return 0;
    Ent* e = l->e;
    s32 total = 0;
    s32 i;
    for (i = 0; i < l->n; i++, e++) {
        char* n = e->name;
        if (func_00681DD8(n, D_007A9DD8, 4) == 0) total += func_00114970(n + 4, 0, 0, 0);
    }
    if (total <= 0) return 0;
    if (t->f54) {
        func_00539630(t->f54, (void*)CSfxNodeInfoTerrain_Destruct);
        t->f54 = 0;
    }
    t->f54 = func_00539830(func_000D6BE0(total * 0x90 + 0x10), (void*)CSfxNodeInfoTerrain_Construct, (void*)CSfxNodeInfoTerrain_Destruct, 0x90, total);
    if (!t->f54) return 0;
    t->f58 = total;
    char* d = (char*)t->f54;
    s32 j;
    Ent* e2 = l->e;
    for (j = 0; j < l->n; j++, e2++) {
        char* n = e2->name;
        if (func_00681DD8(n, D_007A9DD8, 4) == 0) d += func_00114970(n + 4, d, e2->f0, l) * 0x90;
    }
    return t->f58;
}
