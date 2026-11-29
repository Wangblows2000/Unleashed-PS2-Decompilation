#include "common.h"
struct S70L { int n; char* arr; };
struct S70M { int a; char* b; };
extern "C" {
void func_0028C200(void*, int, void*, void*, char*);
void func_0028C150(void* a, S70L* l, void* c, void* d, S70M* m);
}
extern "C" void func_0028C150(void* a, S70L* l, void* c, void* d, S70M* m) {
  for (int i = 0; i < l->n; i++) {
    func_0028C200(a, *(int*)(l->arr + i * 4), c, d, m->b + i * 0x144);
  }
}
