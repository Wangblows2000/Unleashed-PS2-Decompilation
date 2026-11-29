#include "common.h"
extern char D_007C5B68[];
extern "C" void func_0021FF90();
extern "C" void func_003171F0(void*, int);
struct O { char p; };
struct R { char b[8]; ~R() { func_003171F0(this, -1); } };
struct V3 { f32 x, y, z; };
typedef R (O::*PM)();
extern "C" int func_00119AD0(void*);
extern "C" void func_00118F20(void*);
extern "C" void func_00116C00(void*, void*, int);
extern "C" int func_0011A5C0(void*, int);
extern "C" void func_00119AE0(void*, int);
extern "C" void func_00119B80(void*, int);
extern "C" int func_0011AD00(void*, int, int, int);
extern "C" void func_001199F0(void*, int, void*, void*);
extern "C" void func_003173C0(int, void*);
static inline int body(const R& r, void* L) {
    int s0 = func_00119AD0(L);
    func_00118F20(L);
    func_00116C00(L, D_007C5B68, -1);
    int ok;
    if (func_0011A5C0(L, -2) < 0) { func_00119AE0(L, s0); ok = 0; }
    else {
        func_00119B80(L, -2);
        func_00118F20(L);
        if (func_0011AD00(L, 1, 1, 1) < 0) { func_00119AE0(L, s0); ok = 0; }
        else { func_00119B80(L, -2); ok = 1; }
    }
    if (ok) {
        int p = 0;
        func_001199F0(L, -1, &p, (void*)func_0021FF90);
        if (p) func_003173C0(p, (void*)&r);
    }
    return 1;
}
extern "C" int func_002BC6D0(O* o, PM* pm, void* L) {
    PM f = *pm;
    return body((o->*f)(), L);
}
