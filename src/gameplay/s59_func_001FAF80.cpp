#include "common.h"
struct Obj { char pad0[0x54]; char* sub; char pad1[0x98-0x58]; char lk[1]; };
struct X { char pad[8]; Obj* o; char pad2[0x2C-0xC]; int f2c; char pad3[0x68-0x30]; char lk[1]; };
extern "C" void func_005F38B0(void*);
extern "C" void func_005F38C0(void*);
extern "C" void func_0054A410(void*);
extern "C" void func_0054A4D0(void*);
extern "C" void func_005F4410(void*);
extern "C" void func_005F4420(void*);
extern "C" void func_005EE5C0(Obj*, X*, int);
struct G1 { Obj* p; G1(Obj* q) { p = q; if (q) func_005F38B0(q); } ~G1() { Obj* q = p; if (q) func_005F38C0(q); } };
struct G2 { Obj* o; G2(Obj* q) { o = q; if (q) { func_0054A410(q->lk); func_0054A410(q->sub + 8); } } ~G2() { Obj* q = o; if (q) { func_0054A4D0(q->sub + 8); func_0054A4D0(q->lk); } } };
struct H { X* p; H(X* q) { p = q; if (q) func_005F4410(q); } ~H() { X* q = p; if (q) func_0054A4D0(q->lk); } };
struct T { char pad[0x24]; X* x; int f28; };
extern "C" void func_001FAF80(T* t, int a) {
  {
    H h(t->x);
    X* x = t->x;
    func_005F4420(x);
    x->f2c = a;
  }
  X* x2 = t->x;
  Obj* o = x2 ? x2->o : 0;
  if (o) {
    G1 g1(o);
    G2 g2(o);
    func_005EE5C0(o, t->x, 1);
  }
  t->f28 = a;
}
