#include "common.h"
struct O { char p; };
struct L;
extern "C" void func_003171F0(void*, int);
struct R { char b[8]; R(const R& o); ~R() { func_003171F0(this, -1); } };
typedef R (O::*PM)(void*);
extern "C" void func_0021FF90();
extern "C" char D_007C5B68[];
extern "C" void func_001199F0(L* l, int i, void* out, void (*f)());
extern "C" int func_00119AD0(L* l);
extern "C" int func_00118F20(L* l);
extern "C" void func_00116C00(L* l, const char* s, int n);
extern "C" int func_0011A5C0(L* l, int n);
extern "C" void func_00119AE0(L* l, int n);
extern "C" void func_00119B80(L* l, int n);
extern "C" int func_0011AD00(L* l, int a, int b, int c);
extern "C" void func_003173C0(void* d, R* s);
struct Tag {};
static inline void* get(L* l, int i) {
    void* a = 0;
    func_001199F0(l, i, &a, func_0021FF90);
    return a;
}
static inline void* get(L* l, int i, Tag) {
    void* a = 0;
    func_001199F0(l, i, &a, func_0021FF90);
    return a;
}
static inline int push(L* l) {
    int top = func_00119AD0(l);
    func_00118F20(l);
    func_00116C00(l, D_007C5B68, -1);
    if (func_0011A5C0(l, -2) < 0) { func_00119AE0(l, top); return 0; }
    func_00119B80(l, -2);
    func_00118F20(l);
    if (func_0011AD00(l, 1, 1, 1) < 0) { func_00119AE0(l, top); return 0; }
    func_00119B80(l, -2);
    return 1;
}
extern "C" int func_003103A0(O* o, PM* pm, L* l, int idx) {
    PM f = *pm;
    R r = (o->*f)(get(l, idx, Tag()));
    if (push(l)) {
        void* b = get(l, -1);
        if (b) func_003173C0(b, &r);
    }
    return 1;
}
