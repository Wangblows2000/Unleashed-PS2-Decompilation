#include "common.h"
extern "C" {
void* func_00501AF0(u32, void*, void*);
void func_0067EB10(void*, void*, u32);
void func_00501CA0(void*, void*, void*);
extern char D_00873BD8[8];
extern char D_00873BDC[8];
void* func_00501930(void* p, u32 n) {
    u32 old;
    if (p) old = *(u32*)((char*)p - 0x30);
    else old = 0;
    void* r = func_00501AF0((n + 0x7F) & ~0x1F, D_00873BD8, D_00873BDC);
    if (r) {
        if (old < n) {
            if (p) func_0067EB10(r, p, old);
        } else {
            if (p) func_0067EB10(r, p, n);
        }
        if (p) {
            if (p) func_00501CA0(p, D_00873BD8, D_00873BDC);
        }
    }
    return r;
}
}
