#include "common.h"
extern "C" int func_000DE210(void* p);
extern "C" int func_00681890(int a, void* b);
struct S { char pad[8]; char* tbl; char pad2[4]; int n; };
extern "C" int func_000DE190(S* s, void* key) {
  char* e = s->tbl;
  int h = func_000DE210(key);
  for (int i = 0; i < s->n; i++, e += 0x28) {
    if (!func_00681890(h, e + 8)) return i;
  }
  return -1;
}
