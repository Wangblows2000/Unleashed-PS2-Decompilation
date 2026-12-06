#include "common.h"
extern "C" void func_00149B80(void*, void*);
extern "C" void func_00149EA0(void*, void*);
extern "C" void func_00149E70(void*, void*);
struct T { char pad[4]; unsigned fl; char pad2[0x14-8]; char* p14; char* p18; int n; };
extern "C" void SQArray_vfunc02(T* t, void* x) {
    if (!(t->fl & 0x80000000)) {
        t->fl |= 0x80000000;
        int n = t->n;
        for (int i = 0; i < n; i++) func_00149B80(t->p18 + i * 8, x);
        func_00149EA0(t->p14 + 0x3C, t);
        func_00149E70(x, t);
    }
}
/* SQArray_vfunc02 was func_00144220 (address 0x00144220); evidence: analysis/naming/names.csv */
