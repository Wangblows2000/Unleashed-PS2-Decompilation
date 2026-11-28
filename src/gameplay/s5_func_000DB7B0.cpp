#include "common.h"
extern "C" void func_000D6700(void* p);
extern "C" void func_000DBEB0(void* p);
struct S { char pad[0xF0]; void* a; void* b; void* c; };
extern "C" void func_000DB7B0(S* s) {
  if (s->c) { func_000D6700(s->c); s->c = 0; }
  if (s->b) { func_000D6700(s->b); s->b = 0; }
  if (s->a) { func_000D6700(s->a); s->a = 0; }
  func_000DBEB0(s);
}
