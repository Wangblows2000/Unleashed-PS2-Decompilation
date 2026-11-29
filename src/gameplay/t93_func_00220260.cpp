#include "common.h"
struct O { char p; };
struct L;
extern "C" void func_00286430(void* p, int f);
class C_00850390 { public: C_00850390(const C_00850390& o); virtual ~C_00850390() { func_00286430(this, 0); } char pad[4]; };
typedef C_00850390 (O::*PM)(void*);
struct T1 {};
extern "C" void func_0021D3C0();
extern "C" char D_007C5B58[];
extern "C" void* func_001F4550(T1 t, L* l, int i);
extern "C" void func_001199F0(L* l, int i, void* out, void (*f)());
extern "C" int func_00119AD0(L* l);
extern "C" int func_00118F20(L* l);
extern "C" void func_00116C00(L* l, const char* s, int n);
extern "C" int func_0011A5C0(L* l, int n);
extern "C" void func_00119AE0(L* l, int n);
extern "C" void func_00119B80(L* l, int n);
extern "C" int func_0011AD00(L* l, int a, int b, int c);
extern "C" void func_00286620(void* d, C_00850390* s);
static inline void* get(L* l, int i) {
    void* a = 0;
    func_001199F0(l, i, &a, func_0021D3C0);
    return a;
}
static inline int push(L* l) {
    int top = func_00119AD0(l);
    func_00118F20(l);
    func_00116C00(l, D_007C5B58, -1);
    if (func_0011A5C0(l, -2) < 0) { func_00119AE0(l, top); return 0; }
    func_00119B80(l, -2);
    func_00118F20(l);
    if (func_0011AD00(l, 1, 1, 1) < 0) { func_00119AE0(l, top); return 0; }
    func_00119B80(l, -2);
    return 1;
}
extern "C" int func_00220260(O* o, PM* pm, L* l, int idx) {
    PM f = *pm;
    C_00850390 r = (o->*f)(func_001F4550(T1(), l, idx));
    if (push(l)) {
        void* b = get(l, -1);
        if (b) func_00286620(b, &r);
    }
    return 1;
}
