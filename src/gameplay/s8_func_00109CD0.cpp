#include "common.h"
extern "C" void func_0010AAD0(void*, int*, int*);
extern "C" void func_0010AE50(void*, int*, int*);
extern "C" void func_0010A9D0(void*);
extern "C" void func_0010AE10(void*);
extern "C" void func_00109E80(void*, unsigned);
struct Sub { int x[4]; };
struct P { char pad[0x10]; Sub sub; };
static inline void f1(P* p, int* c, int* d) { func_0010AE50(&p->sub, c, d); }
static inline void f2(P* p) { func_0010AE10((void*)((int)p + 0x10)); }
class C_0084AF10 {
public:
    char pad[0x20];
    C_0084AF10();
    virtual void v0();
};
C_0084AF10::C_0084AF10() {
    int a, b, c, d;
    func_0010AAD0(this, &a, &b);
    f1((P*)this, &c, &d);
    func_0010A9D0(this);
    f2((P*)this);
    for (unsigned i = 0; i < 9; i++) func_00109E80(this, i);
}
