#include "common.h"
struct S70Q { char pad[0x4]; char* arr; char p2[0x10]; f32 f[6]; };
struct S70R { char pad[0x24]; int n; char* arr; };
extern "C" {
void func_0028E260(char*, char*, void*, void*);
void func_0028F690(f32*, f32*);
void func_0028F6B0(f32*, f32*);
void func_0028F6D0(f32*, f32*);
}
extern "C" void func_0028E190(S70Q* q, S70R* r, void* c) {
  f32 a, b, c2, d;
  for (int i = 0; i < r->n; i++) {
    func_0028E260(q->arr + i * 16, r->arr + i * 16, r, c);
  }
  func_0028F690(&a, &b);
  q->f[0] = a; q->f[1] = b;
  func_0028F6B0(&a, &b);
  q->f[2] = a; q->f[3] = b;
  func_0028F6D0(&c2, &d);
  q->f[4] = c2; q->f[5] = d;
}
