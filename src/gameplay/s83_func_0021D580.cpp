#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" void func_00118F20(void*);
extern "C" void func_00116C00(void*, int, int);
extern "C" int func_0011A5C0(void*, int);
extern "C" void func_00119AE0(void*, int);
extern "C" void func_00119B80(void*, int);
extern "C" int func_0011AD00(void*, int, int, int);
extern "C" void func_001199F0(void*, int, void**, void*);
extern "C" void func_00286620(void*, void*);
extern "C" void func_0011A930(void*, int, void*);
extern "C" void func_001F47C0(void*, long long);
extern "C" void func_00119B70(void*);
extern "C" void func_001F4770(void*, void*);
extern "C" void func_001F4700(void*, int);
extern "C" int func_001F46C0(void*);
extern "C" u8 func_0021D3C0[];
static inline long A(void* L, int top) {
    if (func_0011A5C0(L, -2) < 0) { func_00119AE0(L, top); return 0; }
    func_00119B80(L, -2);
    func_00118F20(L);
    if (func_0011AD00(L, 1, 1, 1) < 0) { func_00119AE0(L, top); return 0; }
    func_00119B80(L, -2);
    return 1;
}
static inline long B(void* L, void* d) {
    void* p = 0;
    func_001199F0(L, -1, &p, func_0021D3C0);
    if (!p) return 0;
    func_00286620(p, d);
    return 1;
}
static inline long C(void* L, int top, void* d) {
    if (!A(L, top)) return 0;
    return B(L, d);
}
extern "C" int func_0021D580(void* a, void* L, int key, void* d) {
    int top = func_00119AD0(L);
    func_00118F20(L);
    func_00116C00(L, key, -1);
    if (C(L, top, d)) {
        long long x;
        char t[16];
        func_0011A930(L, -1, &x);
        func_001F47C0(t, x);
        func_00119B70(L);
        func_001F4770(a, t);
        func_001F4700(t, -1);
        return 0;
    }
    return func_001F46C0(a);
}
