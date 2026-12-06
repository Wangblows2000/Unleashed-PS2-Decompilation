#include "common.h"
struct Obj { char pad0[0x54]; char* sub; char pad1[0x98-0x58]; char lk[1]; };
struct Src { Obj* o; };
extern "C" void func_005F38B0(void*);
extern "C" void func_005F38C0(void*);
extern "C" void func_0054A410(void*);
extern "C" void func_0054A4D0(void*);
struct G1 { Obj* p; G1(Src* a) { Obj* q = a->o; p = q; if (q) func_005F38B0(q); } ~G1() { Obj* q = p; if (q) func_005F38C0(q); } };
struct G2 { Obj* o; G2(Src* a) { Obj* q = a->o; o = q; if (q) { func_0054A410(q->lk); func_0054A410(q->sub + 8); } } ~G2() { Obj* q = o; if (q) { func_0054A4D0(q->sub + 8); func_0054A4D0(q->lk); } } };
struct T { char pad[4]; int f4; char pad2[0x20-8]; int v; };
struct R { int v; };
extern "C" void CPhantomUnit_vfunc02(T* t, Src* a);
extern "C" void func_00201BF0(T*, int);
extern "C" void func_005EFAA0(R*, Obj*, int);
extern "C" void CPhantomUnit_vfunc02(T* t, Src* a) {
  G1 g1(a);
  G2 g2(a);
  func_00201BF0(t, 0);
  R r;
  func_005EFAA0(&r, a->o, t->v);
  t->f4 = 0;
}
/* CPhantomUnit_vfunc02 was func_001FBD10 (address 0x001FBD10); evidence: analysis/naming/names.csv */
