#include "common.h"
extern "C" int func_00280200(void* p);
extern "C" void func_00509170(void* p);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" int func_00509280(void* p, int a, int b);
extern "C" void func_005091C0();
extern char D_00877240[];
extern char D_00877228[];
extern char* D_00873C08;
extern char D_00872C60;
struct S { char pad[0x10]; int a; int b; };
extern "C" int func_000D2090(S* s) {
  int r = func_00280200(s);
  if (!D_00873C08) {
    if (!D_00872C60) {
      func_00509170(D_00877240);
      func_00539F80(D_00877240, (void*)func_005091C0, D_00877228);
      D_00872C60 = 1;
    }
    D_00873C08 = D_00877240;
  }
  s->b = func_00509280(D_00873C08, s->a, 1);
  return r;
}
