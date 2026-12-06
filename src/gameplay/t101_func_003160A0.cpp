#include "common.h"
struct F4 { f32 x, y, z, w; };
struct K { int a, b; };
extern "C" void func_002A2710();
extern "C" int func_00119AD0(void*);
extern "C" void func_00118F20(void*);
extern "C" void sq_pushstring(void*, void*, int);
extern "C" int func_0011A5C0(void*, int);
extern "C" void sq_settop(void*, int);
extern "C" void func_00119B80(void*, int);
extern "C" int sq_call(void*, int, int, int);
extern "C" void sq_getinstanceup(void*, int, void*, void*);
extern "C" void func_0011A930(void*, int, K*);
extern "C" void SquirrelObject_ConstructFromHandle(void*, K);
extern "C" void func_00119B70(void*);
extern "C" void SquirrelObject_CopyConstruct(void*, void*);
extern "C" void SquirrelObject_Destruct(void*, int);
extern "C" int SquirrelObject_Construct(void*);
extern "C" int func_003160A0(void* ret, void* L, void* name, F4** src) {
    int s0 = func_00119AD0(L);
    func_00118F20(L);
    sq_pushstring(L, name, -1);
    int ok;
    if (func_0011A5C0(L, -2) < 0) { sq_settop(L, s0); ok = 0; }
    else {
        func_00119B80(L, -2);
        func_00118F20(L);
        if (sq_call(L, 1, 1, 1) < 0) { sq_settop(L, s0); ok = 0; }
        else { func_00119B80(L, -2); ok = 1; }
    }
    int r;
    if (!ok) {
        r = 0;
    } else {
        F4** p = 0;
        sq_getinstanceup(L, -1, &p, (void*)func_002A2710);
        if (!p) {
            r = 0;
        } else {
            F4* s = *src;
            r = 1;
            F4* d = *p;
            d->x = s->x; d->y = s->y; d->z = s->z; d->w = s->w;
        }
    }
    if (r) {
        K k;
        char o[0x10];
        func_0011A930(L, -1, &k);
        SquirrelObject_ConstructFromHandle(o, k);
        func_00119B70(L);
        SquirrelObject_CopyConstruct(ret, o);
        SquirrelObject_Destruct(o, -1);
        return 0;
    }
    return SquirrelObject_Construct(ret);
}
