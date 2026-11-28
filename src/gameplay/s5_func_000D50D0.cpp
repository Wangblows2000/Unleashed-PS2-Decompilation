#include "common.h"
extern "C" int func_000E3FD0(int, int);
extern "C" int func_000E4140(int);
extern "C" int func_000D6550(int, int, int, int);
extern "C" void func_000E40A0(int, int, int);
extern "C" void func_000E4060(int);
extern "C" int func_000D50D0(int a, int* out) {
  int x = func_000E3FD0(a, 1);
  int z, y;
  y = func_000E4140(x);
  z = func_000D6550(y, 0, 0, 0);
  func_000E40A0(z, x, y);
  func_000E4060(x);
  if (out) *out = y;
  return z;
}
