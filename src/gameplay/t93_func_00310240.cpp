#include "common.h"
struct O { char p; };
struct L;
extern "C" void func_000D6BF0(void* p);
struct R { void* p; R(const R& o); ~R() { func_000D6BF0(p); } };
typedef R (O::*PM)(void*);
extern "C" void func_003073C0();
extern "C" char D_007D2828[];
extern "C" void func_001199F0(L* l, int i, void* out, void (*f)());
extern "C" int func_00119AD0(L* l);
extern "C" int func_00118F20(L* l);
extern "C" void func_00116C00(L* l, const char* s, int n);
extern "C" int func_0011A5C0(L* l, int n);
extern "C" void func_00119AE0(L* l, int n);
extern "C" void func_00119B80(L* l, int n);
extern "C" int func_0011AD00(L* l, int a, int b, int c);
extern "C" void func_001FA490(void* d, void* s);
struct Tag {};
static inline void* get(L* l, int i) {
    void* a = 0;
    func_001199F0(l, i, &a, func_003073C0);
    return a;
}
static inline void* get(L* l, int i, Tag) {
    void* a = 0;
    func_001199F0(l, i, &a, func_003073C0);
    return a;
}
static inline int push(L* l) {
    int top = func_00119AD0(l);
    func_00118F20(l);
    func_00116C00(l, D_007D2828, -1);
    if (func_0011A5C0(l, -2) < 0) { func_00119AE0(l, top); return 0; }
    func_00119B80(l, -2);
    func_00118F20(l);
    if (func_0011AD00(l, 1, 1, 1) < 0) { func_00119AE0(l, top); return 0; }
    func_00119B80(l, -2);
    return 1;
}
extern "C" int func_00310240(O* o, PM* pm, L* l, int idx) {
    PM f = *pm;
    R r = (o->*f)(get(l, idx, Tag()));
    if (push(l)) {
        void** b = (void**)get(l, -1);
        if (b) func_001FA490(*b, r.p);
    }
    return 1;
}
