#include "common.h"
struct Obj { char pad0[0x54]; char* sub; char pad1[0x98-0x58]; char lk[1]; };
struct Src { char pad[8]; Obj* o; char pad2[0x68-0xC]; char lk[1]; };
struct V4 { f32 x, y, z, w; };
extern "C" void func_005F38B0(void*);
extern "C" void func_005F38C0(void*);
extern "C" void func_005F4410(void*);
extern "C" void func_0054A410(void*);
extern "C" void func_0054A4D0(void*);
extern "C" Src* func_001EFA50(void*);
extern "C" V4 func_001F1180(void*);
extern "C" void func_005D1600(Src*, const V4&);
struct G1 { Obj* p; G1(Src* a) { Obj* q = a->o; p = q; if (q) func_005F38B0(q); } ~G1() { Obj* q = p; if (q) func_005F38C0(q); } };
struct G2 { Obj* o; G2(Src* a) { Obj* q = a->o; o = q; if (q) { func_0054A410(q->lk); func_0054A410(q->sub + 8); } } ~G2() { Obj* q = o; if (q) { func_0054A4D0(q->sub + 8); func_0054A4D0(q->lk); } } };
struct G3 { Src* o; G3(Src* a) { o = a; if (a) func_005F4410(a); } ~G3() { Src* q = o; if (q) func_0054A4D0(q->lk); } };
extern "C" void func_00214F30(void* t, void* a) {
  G1 g1(func_001EFA50(t));
  G2 g2(func_001EFA50(t));
  G3 g3(func_001EFA50(t));
  Src* s = func_001EFA50(t);
  func_005D1600(s, func_001F1180(a));
}
