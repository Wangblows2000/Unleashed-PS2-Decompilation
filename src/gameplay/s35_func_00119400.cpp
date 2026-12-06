#include "common.h"
struct E { int flags; char* p; };
struct T { char pad[0x34]; int n; char pad2[0x80 - 0x38]; int k; };
extern "C" E* func_00157790(T* t, int i);
extern "C" E* func_00157770(T* t, int i);
extern "C" char* func_00149EE0(int k, int n);
extern "C" s32 func_0014DF20(int f);
extern "C" void func_00681230(char* b, char* f, s32 v);
extern "C" s32 sq_throwerror(T* t, char* s);
extern "C" char D_007AAA70[];
extern "C" s32 sq_getsize(T* t, int idx) {
    E* e;
    if (idx >= 0) e = func_00157790(t, idx + t->n - 1);
    else e = func_00157770(t, idx);
    int fl = e->flags;
    switch (fl) {
    case 0x8000010: return *(s32*)(e->p + 0x14);
    case 0xA000020: return *(s32*)(e->p + 0x28);
    case 0x8000040: return *(s32*)(e->p + 0x1C);
    case 0xA000080: return *(s32*)(e->p + 0x1C);
    }
    char* b = func_00149EE0(t->k, 0x64);
    func_00681230(b, D_007AAA70, func_0014DF20(fl));
    return sq_throwerror(t, func_00149EE0(t->k, -1));
}
/* sq_getsize was func_00119400 (address 0x00119400); evidence: analysis/naming/names.csv */
