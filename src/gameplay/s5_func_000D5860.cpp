#include "common.h"
struct N {
  N* p0; N* prev; N* pn; N* next;
  unsigned f : 1;
  unsigned sz : 31;
};
struct H { char pad[0x14]; N* cur; };
extern "C" void func_000D5860(H* h, N* a, N* b) {
  if (h->cur == b) h->cur = b->next;
  if (b->pn) b->pn->next = b->next;
  if (b->next) b->next->pn = b->pn;
  if (b->prev) b->prev->p0 = a;
  a->prev = b->prev;
  a->sz += b->sz;
}
