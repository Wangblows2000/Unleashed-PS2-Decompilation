#include "common.h"
struct S70H { int h0; int sz; };
struct S70G { char p0[8]; int f8; S70H* fC; S70H* f10; u8 f14; };
extern "C" {
void func_0028FC40(void*);
void* func_000D6550(int, int, int, int);
void func_0067EB10(void*, void*, int);
void func_0028FC90(void*, void*);
}
extern "C" void func_0028FB40(S70G* g, char* src, u8 flag) {
  func_0028FC40(g);
  g->fC = (S70H*)(src + 0x20);
  g->f14 = flag;
  if (flag == 1) {
    S70H* old = g->fC;
    int n = old->sz + 8;
    g->fC = (S70H*)func_000D6550(n, 0, 0, 0);
    func_0067EB10(g->fC, old, n);
  }
  func_0028FC90(g, g->fC);
  g->f8 = g->f10->sz - 1;
}
