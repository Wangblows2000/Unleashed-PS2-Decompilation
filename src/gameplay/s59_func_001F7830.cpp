#include "common.h"
struct E { char pad[0x14]; int f; };
struct A { char pad[0x1C]; int n; };
struct T { char pad[0x5A0]; int cnt; };
extern int D_0087F7D4[];
extern int D_0087F7BC[];
extern "C" E* func_000FDA10(A*, int);
extern "C" void* func_001F7960(T*, int);
extern "C" void func_001F6D00(void*, int);
extern "C" void func_001F7830(T* t, A* a) {
  int n = a->n;
  int fl = D_0087F7D4[0] ? 1 : 0;
  if (fl) {
    int k = D_0087F7BC[0];
    E* e = func_000FDA10(a, k);
    func_001F6D00(func_001F7960(t, k), e->f);
    t->cnt = n;
  } else {
    for (int i = 0; i < n; i++) {
      E* e = func_000FDA10(a, i);
      func_001F6D00(func_001F7960(t, i), e->f);
    }
    t->cnt = n;
  }
}
