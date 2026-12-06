#include "common.h"
struct Obj { char pad0[0x54]; char* sub; char pad1[0x98-0x58]; char lk[1]; };
struct Src { Obj* o; };
extern "C" void func_005F38B0(void*);
extern "C" void func_005F38C0(void*);
extern "C" void func_0054A410(void*);
extern "C" void func_0054A4D0(void*);
extern "C" void func_005F0A80(Obj*, int);
struct G1 { Obj* p; G1(Src* a) { Obj* q = a->o; p = q; if (q) func_005F38B0(q); } ~G1() { Obj* q = p; if (q) func_005F38C0(q); } };
struct G2 { Obj* o; G2(Src* a) { Obj* q = a->o; o = q; if (q) { func_0054A410(q->lk); func_0054A410(q->sub + 8); } } ~G2() { Obj* q = o; if (q) { func_0054A4D0(q->sub + 8); func_0054A4D0(q->lk); } } };
struct T { char pad[4]; Src* s; char pad2[0x24-8]; int v; };
extern "C" void func_00201BF0(T*, int);
extern "C" void func_005F1070(Obj*, int);
extern "C" void CAabbAndCastUnit_vfunc02(T* t, Src* a) {
  G1 g1(a);
  G2 g2(a);
  func_00201BF0(t, 0);
  func_005F1070(a->o, t->v);
  t->s = 0;
}
/* CAabbAndCastUnit_vfunc02 was func_001FADB0 (address 0x001FADB0); evidence: analysis/naming/names.csv */
