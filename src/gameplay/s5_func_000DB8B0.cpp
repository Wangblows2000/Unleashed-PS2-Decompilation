#include "common.h"
extern "C" void func_000DB9B0(void* t, unsigned i);
extern "C" void func_000D6700(void* p);
struct S { char pad[0xFC]; void* arr; unsigned cnt; };
extern "C" void func_000DB8B0(S* s) {
  for (unsigned i = 0; i < s->cnt; i++) func_000DB9B0(s, i);
  if (s->arr) { func_000D6700(s->arr); s->arr = 0; }
  s->cnt = 0;
}
