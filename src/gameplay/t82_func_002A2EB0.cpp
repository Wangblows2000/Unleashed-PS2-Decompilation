#include "common.h"
extern "C" char* D_0077F760[];
extern "C" char D_007CCCD0[];
extern "C" char D_007A6890[];
extern "C" void func_0067D008(void*, void*);
extern "C" void func_0067B560();
extern "C" void* func_000D6BD0(u32);
extern "C" void func_000D6BF0(void*);
struct V_002A2EB0 { u32 cap; u32 size; u32* data; };
extern "C" void StdVector_AssignFill_U32(V_002A2EB0* v, u32 n, u32* val) {
    if (v->cap < n) {
        if (n > 0x3FFFFFFFu) {
            func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007CCCD0);
            func_0067B560();
        }
        v->size = 0;
        if (v->data) {
            func_000D6BF0(v->data);
            v->data = 0;
            v->cap = 0;
        }
        u32** pp = &v->data;
        u32* p = (u32*)func_000D6BD0(n << 2);
        if (!p) {
            func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007A6890);
            func_0067B560();
        }
        *pp = p;
        v->cap = n;
    }
    u32* d = v->data;
    u32 i = n;
    while (i != 0) {
        *d = *val;
        i--;
        d++;
    }
    v->size = n;
}
/* StdVector_AssignFill_U32 was func_002A2EB0 (address 0x002A2EB0); evidence: analysis/naming/names.csv */
