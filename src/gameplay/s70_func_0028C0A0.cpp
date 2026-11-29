#include "common.h"
struct S70N { char pad[0x24]; int n; char* arr; };
struct S70M { int a; char* b; };
extern "C" {
void* func_0028C810();
void func_0028CC20(void*);
void func_0028CC60(void*);
void func_0028C150(void* a, char* b, void* c, void* d, char* e);
}
extern "C" void func_0028C0A0(S70N* a, void* b, void* c, S70M* d) {
  func_0028CC20(func_0028C810());
  for (int i = 0; i < a->n; i++) {
    func_0028C150(a, a->arr + i * 16, b, c, d->b + i * 16);
  }
  func_0028CC60(func_0028C810());
}
