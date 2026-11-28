#include "common.h"
class B { public: char pad[0x1BC]; virtual ~B(); };
extern "C" void func_002C4BA0(void*, int);
extern "C" void func_00504E20(void*);
extern "C" void func_00504CA0(void*);
struct S { char p0[4]; void* a; B* b; void* c; };
extern "C" void func_002C26A0(S* s) {
    if (s->b) {
        delete s->b;
        s->b = 0;
    }
    if (s->a) {
        func_002C4BA0(s->a, 1);
        s->a = 0;
    }
    func_00504E20(s->c);
    func_00504CA0(s->c);
}
