#include "common.h"
extern "C" int func_00504790(void* p);
struct A { int n; char* p; };
extern "C" int func_000D1A50(void* self, A* a) {
  char* q = a->p;
  int i = 0;
  int bad = 0;
  for (; i < a->n; i++) {
    if (func_00504790(q) < 0) bad = 1;
    q += 0x50;
  }
  return bad ? -1 : 1;
}
