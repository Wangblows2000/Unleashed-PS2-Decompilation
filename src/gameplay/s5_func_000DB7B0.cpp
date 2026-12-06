#include "common.h"
extern "C" void func_000D6700(void* p);
extern "C" void func_000DBEB0(void* p);
struct S { char pad[0xF0]; void* a; void* b; void* c; };
extern "C" void NNMotionObject_vfunc03(S* s) {
  if (s->c) { func_000D6700(s->c); s->c = 0; }
  if (s->b) { func_000D6700(s->b); s->b = 0; }
  if (s->a) { func_000D6700(s->a); s->a = 0; }
  func_000DBEB0(s);
}
/* NNMotionObject_vfunc03 was func_000DB7B0 (address 0x000DB7B0); evidence: analysis/naming/names.csv */
