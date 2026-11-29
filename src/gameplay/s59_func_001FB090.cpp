#include "common.h"
struct Obj { char pad0[0x54]; char* sub; char pad1[0x98-0x58]; char lk[1]; };
struct W { char pad[8]; Obj* o; };
extern "C" void func_005F38B0(void*);
extern "C" void func_005F38C0(void*);
extern "C" void func_0054A410(void*);
extern "C" void func_0054A4D0(void*);
struct G1 { Obj* p; G1(W* a) { Obj* q = a->o; p = q; if (q) func_005F38B0(q); } ~G1() { Obj* q = p; if (q) func_005F38C0(q); } };
struct G2 { Obj* o; G2(W* a) { Obj* q = a->o; o = q; if (q) { func_0054A410(q->lk); func_0054A410(q->sub + 8); } } ~G2() { Obj* q = o; if (q) { func_0054A4D0(q->sub + 8); func_0054A4D0(q->lk); } } };
struct T { char pad[0x24]; W* w; };
struct M { char b[0x10]; };
extern "C" void func_001F1180(M*, int);
extern "C" void func_005DAE10(W*, M*, f32);
extern "C" void func_001FB090(T* t, int a) {
  G1 g1(t->w);
  G2 g2(t->w);
  W* w = t->w;
  M m;
  func_001F1180(&m, a);
  func_005DAE10(w, &m, 0.0f);
}
