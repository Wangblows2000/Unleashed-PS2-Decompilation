#include "common.h"
extern "C" void func_000DB8B0(void* t);
extern "C" void* func_000D6550(int a, int b, int c, int d);
struct S { char pad[0xFC]; unsigned* arr; unsigned cnt; };
extern "C" void func_000DB830(S* s, unsigned n) {
  func_000DB8B0(s);
  s->cnt = n;
  s->arr = (unsigned*)func_000D6550(n << 2, 0, 0, 0);
  for (unsigned i = 0; i < s->cnt; i++) s->arr[i] = 0;
}
