#include "common.h"
struct E { unsigned flags; char pad[0x8C]; };
struct O { char pad[0x28]; unsigned n; char pad2[4]; E* arr; };
struct S { char pad[4]; O* o; };
extern "C" void func_000DBF10(S* s, unsigned i, int set) {
  O* o = s->o;
  if (i < o->n) {
    if (set) o->arr[i].flags |= 0x10;
    else o->arr[i].flags &= ~0x10;
  }
}
