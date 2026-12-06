#include "common.h"
struct FILEX { u8 p[0xC]; void* err; };
extern FILEX* D_0077F760[];
extern "C" char D_007CEA20[];
extern "C" char D_007A6890[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560(void);
struct It { u32* p; u32 i; };
struct V { u32 cap; u32 size; u32* data; };
extern "C" u32 func_002D4FD0(V*);
extern "C" void func_002D4E90(V*, It, u32);
extern "C" void func_002D4C60(V*, u32, u32, bool);
extern "C" void func_002D4DB0(V*, u32*, u32, u32, u32);
extern "C" u32* func_000D6BD0(u32);
extern "C" void func_000D6BF0(void*);
extern "C" void VectorBool_InsertFill(V* v, It pos, u32 n, const bool& x) {
    if (n == 0) return;
    u32 ms = func_002D4FD0(v);
    if (n > ms || v->size > ms - n) {
        func_0067D008(D_0077F760[0]->err, D_007CEA20);
        func_0067B560();
    }
    u32 ns = v->size + n;
    if (!(ns > v->cap)) {
        u32 i = pos.i;
        if (v->size - i != 0) func_002D4E90(v, pos, n);
        func_002D4C60(v, i, n, x);
        v->size += n;
        return;
    }
    u32* old;
    u32 cap;
    u32 i;
    cap = *(volatile u32*)&v->cap;
    old = v->data;
    i = pos.i;
    if (cap == 0) cap = 0x20;
    while (ns > cap) {
        if ((ms >> 1) > cap) cap <<= 1;
        else cap = ms;
    }
    u32* d = func_000D6BD0((((cap - 1) >> 5) + 1) << 2);
    if (!d) {
        func_0067D008(D_0077F760[0]->err, D_007A6890);
        func_0067B560();
    }
    v->data = d;
    if (i != 0) func_002D4DB0(v, old, 0, i, 0);
    func_002D4C60(v, i, n, x);
    if (v->size > i) func_002D4DB0(v, old, i, v->size, i + n);
    if (old) func_000D6BF0(old);
    v->size = ns;
    v->cap = cap;
}
/* VectorBool_InsertFill was func_002D4790 (address 0x002D4790); evidence: analysis/naming/names.csv */
