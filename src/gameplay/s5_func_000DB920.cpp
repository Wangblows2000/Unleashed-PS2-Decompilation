#include "common.h"
extern "C" void func_000DB9B0(void* t, unsigned i);
extern "C" void func_0029E370(void* a, int b);
struct S { char pad[0xFC]; char* arr; unsigned cnt; };
static inline int ok(S* s, unsigned i) {
  if (!s->arr) return 0;
  if (s->cnt <= i) return 0;
  return 1;
}
extern "C" void func_000DB920(S* s, unsigned i, int v) {
  if (ok(s, i)) {
    func_000DB9B0(s, i);
    func_0029E370(s->arr + (i << 2), v);
  }
}
