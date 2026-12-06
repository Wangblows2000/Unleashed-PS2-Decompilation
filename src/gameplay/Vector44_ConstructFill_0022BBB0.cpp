#include "common.h"
struct G { char pad[0xC]; s32 c; };
extern G* D_0077F760[];
extern char D_007C6150[];
extern char D_007C61B0[];
extern "C" void func_0067D008(s32 a, const char* s);
extern "C" void func_0067B560();
extern "C" void* func_000D6BD0(u32 n);
struct T { s32 w[11]; };
inline void* operator new(unsigned int, void* p) { return p; }
struct V { u32 cap; s32 size; T* data; };
extern "C" void Vector44_ConstructFill(V* v, u32 n, const T* val) {
    if (n != 0) {
        if (n > 0x5D1745D) {
            func_0067D008(D_0077F760[0]->c, D_007C6150);
            func_0067B560();
        }
        T*& d = v->data;
        T* p = (T*)func_000D6BD0(n * sizeof(T));
        if (!p) {
            func_0067D008(D_0077F760[0]->c, D_007C61B0);
            func_0067B560();
        }
        d = p;
        v->cap = n;
        for (T* it = v->data, *e = it + n; it < e; ++it) {
            new (it) T(*val);
            v->size++;
        }
    }
}
/* Vector44_ConstructFill was func_0022BBB0 (address 0x0022BBB0); evidence: analysis/naming/names.csv */
