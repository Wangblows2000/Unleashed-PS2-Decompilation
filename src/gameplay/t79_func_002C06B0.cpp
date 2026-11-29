#include "common.h"
class D { public: char pad[0x1C]; virtual ~D(); };
class Q { public: char pad[8]; virtual void v0(); virtual void v1(); virtual void v2(); };
struct S { char pad[0x1A0]; Q* q1A0; Q* q1A4; Q* q1A8; D* d1AC; D* d1B0[2]; D* d1B8; };
template <class T> static inline void safeDel(T** q) {
    T** p = q;
    T* o = *p;
    if (o) {
        delete o;
        *p = 0;
    }
}
extern "C" void func_002C06B0(S* s) {
    safeDel(&s->d1B8);
    s->q1A8->v2();
    for (s32 i = 0; i < 2; i++) safeDel(&s->d1B0[i]);
    s->q1A4->v2();
    safeDel(&s->d1AC);
    s->q1A0->v2();
}
