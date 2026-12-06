#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" void func_00118F20(void*);
extern "C" void sq_pushstring(void*, int, int);
extern "C" int func_0011A5C0(void*, int);
extern "C" void sq_settop(void*, int);
extern "C" void func_00119B80(void*, int);
extern "C" int sq_call(void*, int, int, int);
extern "C" void sq_getinstanceup(void*, int, void**, void*);
extern "C" void CsdmRCPtr_Assign(void*, void*);
extern "C" void func_0011A930(void*, int, void*);
extern "C" void SquirrelObject_ConstructFromHandle(void*, long long);
extern "C" void func_00119B70(void*);
extern "C" void SquirrelObject_CopyConstruct(void*, void*);
extern "C" void SquirrelObject_Destruct(void*, int);
extern "C" int SquirrelObject_Construct(void*);
extern "C" u8 func_0021D3C0[];
static inline long A(void* L, int top) {
    if (func_0011A5C0(L, -2) < 0) { sq_settop(L, top); return 0; }
    func_00119B80(L, -2);
    func_00118F20(L);
    if (sq_call(L, 1, 1, 1) < 0) { sq_settop(L, top); return 0; }
    func_00119B80(L, -2);
    return 1;
}
static inline long B(void* L, void* d) {
    void* p = 0;
    sq_getinstanceup(L, -1, &p, func_0021D3C0);
    if (!p) return 0;
    CsdmRCPtr_Assign(p, d);
    return 1;
}
static inline long C(void* L, int top, void* d) {
    if (!A(L, top)) return 0;
    return B(L, d);
}
extern "C" int func_0021D580(void* a, void* L, int key, void* d) {
    int top = func_00119AD0(L);
    func_00118F20(L);
    sq_pushstring(L, key, -1);
    if (C(L, top, d)) {
        long long x;
        char t[16];
        func_0011A930(L, -1, &x);
        SquirrelObject_ConstructFromHandle(t, x);
        func_00119B70(L);
        SquirrelObject_CopyConstruct(a, t);
        SquirrelObject_Destruct(t, -1);
        return 0;
    }
    return SquirrelObject_Construct(a);
}
