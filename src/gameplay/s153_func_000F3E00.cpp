#include "common.h"
struct O { void (*f)(void*, void*, int); };
struct S { int a; O* o; };
static inline bool isn(O* p) { return !p; }
extern "C" S* func_000F3E00(S* s, int a, O** src) {
  s->a = a;
  s->o = 0;
  O* o = *src;
  if (!isn(o)) {
    s->o = o;
    (*src)->f(src + 1, (char*)s + 8, 0);
  }
  return s;
}
