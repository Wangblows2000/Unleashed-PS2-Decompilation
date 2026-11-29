#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
struct A { char b[0xC]; A(const A&); };
struct B { char b[4]; B(const B&); };
extern "C" void func_000F98C0(A*, const A*);
extern "C" void func_002E1E60(B*, const B*);
inline A::A(const A& o) { func_000F98C0(this, &o); }
inline B::B(const B& o) { func_002E1E60(this, &o); }
struct P { A a; B b; };
extern "C" void func_002E7E10(void* x, P* p, const P& v) {
    new (p) P(v);
}
