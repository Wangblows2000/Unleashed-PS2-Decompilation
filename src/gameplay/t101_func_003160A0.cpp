#include "common.h"
struct F4 { f32 x, y, z, w; };
struct K { int a, b; };
extern "C" void func_002A2710();
extern "C" int func_00119AD0(void*);
extern "C" void func_00118F20(void*);
extern "C" void func_00116C00(void*, void*, int);
extern "C" int func_0011A5C0(void*, int);
extern "C" void func_00119AE0(void*, int);
extern "C" void func_00119B80(void*, int);
extern "C" int func_0011AD00(void*, int, int, int);
extern "C" void func_001199F0(void*, int, void*, void*);
extern "C" void func_0011A930(void*, int, K*);
extern "C" void func_001F47C0(void*, K);
extern "C" void func_00119B70(void*);
extern "C" void func_001F4770(void*, void*);
extern "C" void func_001F4700(void*, int);
extern "C" int func_001F46C0(void*);
extern "C" int func_003160A0(void* ret, void* L, void* name, F4** src) {
    int s0 = func_00119AD0(L);
    func_00118F20(L);
    func_00116C00(L, name, -1);
    int ok;
    if (func_0011A5C0(L, -2) < 0) { func_00119AE0(L, s0); ok = 0; }
    else {
        func_00119B80(L, -2);
        func_00118F20(L);
        if (func_0011AD00(L, 1, 1, 1) < 0) { func_00119AE0(L, s0); ok = 0; }
        else { func_00119B80(L, -2); ok = 1; }
    }
    int r;
    if (!ok) {
        r = 0;
    } else {
        F4** p = 0;
        func_001199F0(L, -1, &p, (void*)func_002A2710);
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
        func_001F47C0(o, k);
        func_00119B70(L);
        func_001F4770(ret, o);
        func_001F4700(o, -1);
        return 0;
    }
    return func_001F46C0(ret);
}
