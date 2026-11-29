#include "common.h"
struct S { char pad[0x1C]; int a; int pad2; int b; };
extern "C" int func_000EF9C0(S* s, int k) {
  if (k != 1) return 1;
  k = s->a;
  if (k == 9) { s->b = 100; return 1; }
  return 0;
}
