#include "common.h"
extern "C" void func_000D6BF0(void*);
extern char D_007D2828[];
extern "C" void func_003073C0();
struct O { char p; };
struct R { void* v; ~R() { func_000D6BF0(v); } };
typedef R (O::*PM)();
extern "C" int func_00119AD0(void*);
extern "C" void func_00118F20(void*);
extern "C" void sq_pushstring(void*, void*, int);
extern "C" int func_0011A5C0(void*, int);
extern "C" void sq_settop(void*, int);
extern "C" void func_00119B80(void*, int);
extern "C" int sq_call(void*, int, int, int);
extern "C" void sq_getinstanceup(void*, int, void*, void*);
extern "C" void func_001FA490(void*, void*);
static inline int body(const R& r, void* L) {
    int s0 = func_00119AD0(L);
    func_00118F20(L);
    sq_pushstring(L, D_007D2828, -1);
    int ok;
    if (func_0011A5C0(L, -2) < 0) { sq_settop(L, s0); ok = 0; }
    else {
        func_00119B80(L, -2);
        func_00118F20(L);
        if (sq_call(L, 1, 1, 1) < 0) { sq_settop(L, s0); ok = 0; }
        else { func_00119B80(L, -2); ok = 1; }
    }
    if (ok) {
        int p = 0;
        sq_getinstanceup(L, -1, &p, (void*)func_003073C0);
        if (p) func_001FA490(*(void**)p, r.v);
    }
    return 1;
}
extern "C" int SqPlus_CallMethodReturningCMatrix_NoArgs_00310080(O* o, PM* pm, void* L) {
    PM f = *pm;
    return body((o->*f)(), L);
}
/* SqPlus_CallMethodReturningCMatrix_NoArgs_00310080 was func_00310080 (address 0x00310080); evidence: analysis/naming/names.csv */
