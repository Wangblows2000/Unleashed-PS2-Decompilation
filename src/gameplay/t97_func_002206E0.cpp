#include "common.h"
struct O { char p; };
struct Z { s8 v; };
extern "C" void CVectorSq_Destruct(void*, int);
struct R { char b[8]; ~R() { CVectorSq_Destruct(this, -1); } };
typedef R (O::*PM)(s32, s32);
extern "C" {
s32 sq_getstring_Wrapper(Z k, void* c, s32 d);
s32 func_00119AD0(void* L);
void func_00118F20(void* L);
void sq_pushstring(void* L, const char* s, s32 n);
s32 func_0011A5C0(void* L, s32 n);
void sq_settop(void* L, s32 n);
void func_00119B80(void* L, s32 n);
s32 sq_call(void* L, s32 a, s32 b, s32 c);
void sq_getinstanceup(void* L, s32 n, void** p, void* f);
void func_0021FF90(void);
void func_003173C0(void* p, R* r);
extern char D_007C5B68[];
}
inline s32 prep(void* L, s32 top) {
    func_00118F20(L);
    sq_pushstring(L, D_007C5B68, -1);
    if (func_0011A5C0(L, -2) < 0) {
        sq_settop(L, top);
        return 0;
    }
    func_00119B80(L, -2);
    func_00118F20(L);
    if (sq_call(L, 1, 1, 1) < 0) {
        sq_settop(L, top);
        return 0;
    }
    func_00119B80(L, -2);
    return 1;
}
inline void rest(void* L, const R& r) {
    s32 top = func_00119AD0(L);
    if (prep(L, top)) {
        void* p = 0;
        sq_getinstanceup(L, -1, &p, (void*)func_0021FF90);
        if (p) func_003173C0(p, (R*)&r);
    }
}
extern "C" s32 SqPlus_CallMethodReturningCVector_TwoIntArgs(O* o, PM* pm, void* L, s32 idx) {
    PM f = *pm;
    s32 x = sq_getstring_Wrapper(Z(), L, idx);
    s32 y = sq_getstring_Wrapper(Z(), L, idx + 1);
    rest(L, (o->*f)(x, y));
    return 1;
}
/* SqPlus_CallMethodReturningCVector_TwoIntArgs was func_002206E0 (address 0x002206E0); evidence: analysis/naming/names.csv */
