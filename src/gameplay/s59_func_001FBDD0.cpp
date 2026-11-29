#include "common.h"
struct Obj { char pad0[0x54]; char* sub; char pad1[0x98-0x58]; char lk[1]; };
extern "C" void func_005F38B0(void*);
extern "C" void func_005F38C0(void*);
extern "C" void func_0054A410(void*);
extern "C" void func_0054A4D0(void*);
struct V4 { int a; f32 b; int c; int d; };
struct Sub { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(V4*); };
struct W { char pad[8]; Obj* o; char pad2[0xD0-0xC]; Sub sub; };
struct G1 { Obj* p; G1(W* a) { Obj* q = a->o; p = q; if (q) func_005F38B0(q); } ~G1() { Obj* q = p; if (q) func_005F38C0(q); } };
struct G2 { Obj* o; G2(W* a) { Obj* q = a->o; o = q; if (q) { func_0054A410(q->lk); func_0054A410(q->sub + 8); } } ~G2() { Obj* q = o; if (q) { func_0054A4D0(q->sub + 8); func_0054A4D0(q->lk); } } };
struct T { char pad[0x20]; W* w; };
struct M { char b[0x40]; };
extern "C" void func_001F1450(M*, int);
extern "C" void func_005D1680(W*, M*);
extern "C" int func_001FC070(T*);
extern "C" void func_005CF460(W*);
extern "C" void func_001FBDD0(T* t, int a) {
  G1 g1(t->w);
  G2 g2(t->w);
  {
    W* w = t->w;
    M m;
    func_001F1450(&m, a);
    func_005D1680(w, &m);
  }
  if (func_001FC070(t) == 0) {
    V4 v;
    v.a = 0; v.b = 9.8f; v.c = 0; v.d = 0;
    W* w = t->w;
    func_005CF460(w);
    w->sub.v16(&v);
  }
}
