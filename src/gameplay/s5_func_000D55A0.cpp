#include "common.h"
struct S { char* a; char* b; char* c; int d; int e; int f; };
extern "C" void func_000D55A0(char* base, unsigned size, S* s) {
  int n = size >> 6;
  if (n == 0) {
    s->c = 0; s->d = 0; s->e = 0; s->a = 0; s->b = 0;
    return;
  }
  int i;
  char* p = base;
  for (i = 0; i < n; i++) {
    *(S**)(p + 0x38) = s;
    *(int*)(p + 0x3C) = 0xFEFEFEFE;
    *(char**)(p + 0x34) = p + 0x40;
    p += 0x40;
  }
  *(int*)(p - 0xC) = 0;
  s->c = base + 0x40;
  s->d = n - 1;
  s->e = 0;
  s->f = 0;
  s->a = base + 0x40;
  s->b = base + (n << 6);
}
