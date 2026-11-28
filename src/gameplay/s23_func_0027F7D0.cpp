#include "common.h"
class V { public: virtual void v0(); virtual int v1(); };
struct Y { int a, b; };
struct P { int k; void* v; };
extern "C" char* D_00873148;
extern "C" void func_0027F970(int*, char*, int*);
extern "C" void func_0027FC40(char*, int*);
extern "C" void func_0027FCB0(Y*, char*, P*);
extern "C" void func_0027F7D0(V* self) {
    int it;
    int key = self->v1();
    func_0027F970(&it, D_00873148, &key);
    if (it != (int)(D_00873148 + 4)) {
        int it2 = it;
        func_0027FC40(D_00873148, &it2);
    }
    Y out;
    P p;
    p.k = self->v1();
    p.v = self;
    func_0027FCB0(&out, D_00873148, &p);
}
