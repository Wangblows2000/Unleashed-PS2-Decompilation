#include "common.h"
extern char D_007C5B68[];
extern "C" void func_0021FF90();
extern "C" void CVectorSq_Destruct(void*, int);
struct O { char p; };
struct R { char b[8]; ~R() { CVectorSq_Destruct(this, -1); } };
struct V3 { f32 x, y, z; };
typedef R (O::*PM)();
extern "C" int func_00119AD0(void*);
extern "C" void func_00118F20(void*);
extern "C" void sq_pushstring(void*, void*, int);
extern "C" int func_0011A5C0(void*, int);
extern "C" void sq_settop(void*, int);
extern "C" void func_00119B80(void*, int);
extern "C" int sq_call(void*, int, int, int);
extern "C" void sq_getinstanceup(void*, int, void*, void*);
extern "C" void func_003173C0(int, void*);
static inline int body(const R& r, void* L) {
    int s0 = func_00119AD0(L);
    func_00118F20(L);
    sq_pushstring(L, D_007C5B68, -1);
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
        sq_getinstanceup(L, -1, &p, (void*)func_0021FF90);
        if (p) func_003173C0(p, (void*)&r);
    }
    return 1;
}
extern "C" int SqPlus_CallMethodReturningCVector_NoArgs_002BC6D0(O* o, PM* pm, void* L) {
    PM f = *pm;
    return body((o->*f)(), L);
}
/* SqPlus_CallMethodReturningCVector_NoArgs_002BC6D0 was func_002BC6D0 (address 0x002BC6D0); evidence: analysis/naming/names.csv */
