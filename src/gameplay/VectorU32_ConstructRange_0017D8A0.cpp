#include "common.h"
struct V { u32 size; u32 cap; u32* data; };
extern "C" char* D_0077F760[];
extern "C" char D_007B06F0[];
extern "C" char D_007A6890[];
extern "C" void func_0067D008(void* f, const char* s, ...);
extern "C" void func_0067B560();
extern "C" void* func_000D6BD0(u32 n);
struct Tag {};
static inline void copy(u32* first, u32* last, u32* d, Tag) { while (first < last) *d++ = *first++; }
extern "C" void VectorU32_ConstructRange(V* v, u32* first, u32* last) {
    u32 n = last - first;
    v->size = n;
    v->cap = n;
    if (n > 0x3FFFFFFF) {
        func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007B06F0);
        func_0067B560();
    }
    if (v->cap == 0) return;
    u32** pd = &v->data;
    u32* p = (u32*)func_000D6BD0(v->cap << 2);
    if (!p) {
        func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007A6890);
        func_0067B560();
    }
    *pd = p;
    copy(first, last, v->data, Tag());
}
/* VectorU32_ConstructRange was func_0017D8A0 (address 0x0017D8A0); evidence: analysis/naming/names.csv */
