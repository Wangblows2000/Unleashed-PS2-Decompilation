#include "common.h"
extern "C" void func_0028BCA0(f32*, int, int, int**);
extern "C" void func_0028B620(int* out, int a1, int a2, int** a3, int** t0, f32 f) {
  f32 a, b;
  func_0028BCA0(&a, a1, a2, a3);
  func_0028BCA0(&b, a1, a2, t0);
  int lo = **a3;
  int d = **t0 - lo;
  f32 t;
  if (d <= 0) {
    t = 0.0f;
  } else {
    t = (f - (f32)lo) / (f32)d;
  }
  f32 r = a * (1.0f - t) + b * t;
  *out = *(int*)&r;
}
