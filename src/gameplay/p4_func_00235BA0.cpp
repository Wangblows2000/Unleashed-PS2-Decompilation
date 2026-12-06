#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_00235F00(void* m, void* a);
extern "C" void func_00235FD0(void* m, s32 f);
extern "C" void func_00235CB0(void* pn, void* p);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct M235BA0 { void* a; void* b; void* c; M235BA0() : a(0), b(0), c(0) {} ~M235BA0() { if (this) func_00235FD0(this, 0); } };
struct T235BA0 {
    f32 f; M235BA0 m;
    T235BA0() : f(1.0f) {}
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
    void operator delete(void* p) { func_000D6BF0(p); }
};
struct AP235BA0 {
    T235BA0* p;
    AP235BA0(T235BA0* x) : p(x) {}
    ~AP235BA0() { delete p; }
    T235BA0* release() { T235BA0* t = p; p = 0; return t; }
};
struct O235BA0 { T235BA0* px; void* pn; };
extern "C" s32 func_00235BA0(O235BA0* o, void* a) {
    AP235BA0 ap(new T235BA0);
    if (ap.p) {
        func_00235F00(&ap.p->m, a);
        T235BA0* t = ap.release();
        o->px = t;
        func_00235CB0(&o->pn, t);
        func_000E9D30(&o->pn, t, t);
        return 0;
    } else {
        o->px = 0;
        o->pn = 0;
        return 0;
    }
}
