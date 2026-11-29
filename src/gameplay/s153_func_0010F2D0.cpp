#include "common.h"
struct S { char pad[0x734]; int n; char* arr; };
extern "C" char* func_0010F2D0(S* s, int key) {
  int n = s->n;
  for (int i = 0; i < n; i++) { int j = i << 3; int a = (int)s->arr; char* e = (char*)(a + j); if (key == *(int*)e) return e; }
  return 0;
}
