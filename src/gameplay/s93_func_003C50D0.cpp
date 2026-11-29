#include "common.h"
class UnkVirt_003C50D0 { public: virtual void v0(int); u16 a; s16 cnt; };
struct O { char pad[0x28C]; UnkVirt_003C50D0* p1; UnkVirt_003C50D0* p2; };
extern "C" void func_00109270(void*);
extern "C" void func_00108F90(void*);
extern "C" void func_003C50D0(O* p) {
  func_00109270(p);
  func_00108F90(p);
  UnkVirt_003C50D0* t = p->p1;
  if (t) {
    if (t->a) {
      if (--t->cnt == 0) { if (t) t->v0(1); }
    }
    p->p1 = 0;
  }
  t = p->p2;
  if (t) {
    if (t->a) {
      if (--t->cnt == 0) { if (t) t->v0(1); }
    }
    p->p2 = 0;
  }
}
