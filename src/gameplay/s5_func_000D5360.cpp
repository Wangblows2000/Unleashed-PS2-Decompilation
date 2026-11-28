#include "common.h"
struct N { char pad[0xC]; N* next; unsigned f:1; unsigned sz:31; };
struct L { char pad[4]; int a; int b; char pad2[8]; N* head; };
extern "C" int func_000D56B0(void* p);
extern "C" int func_000D5360(L* l) {
  int sum = 0;
  if (l->a <= 0 || l->b <= 0) return 0;
  N* n = l->head;
  while (n) {
    sum += n->sz;
    n = n->next;
  }
  return sum + func_000D56B0((char*)l + 0x18);
}
