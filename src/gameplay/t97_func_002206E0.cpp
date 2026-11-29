#include "common.h"
struct O { char p; };
struct Z { s8 v; };
extern "C" void func_003171F0(void*, int);
struct R { char b[8]; ~R() { func_003171F0(this, -1); } };
typedef R (O::*PM)(s32, s32);
extern "C" {
s32 func_001F4550(Z k, void* c, s32 d);
s32 func_00119AD0(void* L);
void func_00118F20(void* L);
void func_00116C00(void* L, const char* s, s32 n);
s32 func_0011A5C0(void* L, s32 n);
void func_00119AE0(void* L, s32 n);
void func_00119B80(void* L, s32 n);
s32 func_0011AD00(void* L, s32 a, s32 b, s32 c);
void func_001199F0(void* L, s32 n, void** p, void* f);
void func_0021FF90(void);
void func_003173C0(void* p, R* r);
extern char D_007C5B68[];
}
inline s32 prep(void* L, s32 top) {
    func_00118F20(L);
    func_00116C00(L, D_007C5B68, -1);
    if (func_0011A5C0(L, -2) < 0) {
        func_00119AE0(L, top);
        return 0;
    }
    func_00119B80(L, -2);
    func_00118F20(L);
    if (func_0011AD00(L, 1, 1, 1) < 0) {
        func_00119AE0(L, top);
        return 0;
    }
    func_00119B80(L, -2);
    return 1;
}
inline void rest(void* L, const R& r) {
    s32 top = func_00119AD0(L);
    if (prep(L, top)) {
        void* p = 0;
        func_001199F0(L, -1, &p, (void*)func_0021FF90);
        if (p) func_003173C0(p, (R*)&r);
    }
}
extern "C" s32 func_002206E0(O* o, PM* pm, void* L, s32 idx) {
    PM f = *pm;
    s32 x = func_001F4550(Z(), L, idx);
    s32 y = func_001F4550(Z(), L, idx + 1);
    rest(L, (o->*f)(x, y));
    return 1;
}
