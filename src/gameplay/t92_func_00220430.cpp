#include "common.h"
extern "C" char D_007C5B68[];
extern "C" void CVectorSq_Destruct(void*, int);
extern "C" void func_003173C0(void* ud, void* r);
struct Tag {};
extern "C" void* sq_getstring_Wrapper(Tag t, void* L, void* x);
extern "C" s32 func_00119AD0(void* L);
extern "C" void func_00118F20(void* L);
extern "C" void sq_pushstring(void* L, const char* s, s32 i);
extern "C" s32 func_0011A5C0(void* L, s32 i);
extern "C" void sq_settop(void* L, s32 top);
extern "C" void func_00119B80(void* L, s32 i);
extern "C" s32 sq_call(void* L, s32 a, s32 b, s32 c);
extern "C" void sq_getinstanceup(void* L, s32 i, void** out, void (*f)());
extern "C" void func_0021FF90();
struct O { char p; };
struct R { char b[8]; ~R() { CVectorSq_Destruct(this, -1); } };
typedef R (O::*PM)(void*);
static inline void Rest(void* L, const R& r) {
    s32 top = func_00119AD0(L);
    func_00118F20(L);
    sq_pushstring(L, D_007C5B68, -1);
    s32 ok;
    if (func_0011A5C0(L, -2) < 0) {
        sq_settop(L, top);
        ok = 0;
    } else {
        func_00119B80(L, -2);
        func_00118F20(L);
        if (sq_call(L, 1, 1, 1) < 0) {
            sq_settop(L, top);
            ok = 0;
        } else {
            func_00119B80(L, -2);
            ok = 1;
        }
    }
    if (ok) {
        void* ud = 0;
        sq_getinstanceup(L, -1, &ud, func_0021FF90);
        if (ud) func_003173C0(ud, (void*)&r);
    }
}
extern "C" s32 SqPlus_CallMethodReturningCVector_StringArg(O* o, PM* pm, void* L, void* x) {
    PM f = *pm;
    Rest(L, (o->*f)(sq_getstring_Wrapper(Tag(), L, x)));
    return 1;
}
/* SqPlus_CallMethodReturningCVector_StringArg was func_00220430 (address 0x00220430); evidence: analysis/naming/names.csv */
