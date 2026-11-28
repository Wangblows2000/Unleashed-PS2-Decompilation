#include "common.h"
extern "C" int func_000DE190(void* s, void* key);
struct E { int off; int size; char pad[0x20]; };
struct S { char* base; char pad[4]; E* tbl; };
extern "C" char* func_000DE120(S* s, void* key, int* out) {
  int i = func_000DE190(s, key);
  if (i < 0) return 0;
  E* e = &s->tbl[i];
  int off = e->off;
  int sz = e->size;
  if (out) *out = sz;
  return s->base + off;
}
