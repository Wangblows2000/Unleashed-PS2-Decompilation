#include "common.h"
struct R { char pad[0x14]; int f; };
extern "C" void* func_003D19F0(void*);
extern "C" void* func_001F7D20(void*);
extern "C" R* func_000FDA10(void*, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_003D7F10(void*, void*, int);
extern "C" void func_003D8080(void*, int, int);
extern "C" void func_003D82B0(void*, int);
extern "C" void func_003D8320(void*, f32);
extern "C" void func_003D1040(char* p) {
  void* s = func_001F7D20(func_003D19F0(p));
  func_003D7B70(p + 0x1B0, func_000FDA10(func_000FDA10(s, 0), 0)->f, 1);
  func_000DA540(p + 0x1D0, p + 0x1B0, func_000FDA10(s, 1));
  func_003D7F10(p + 0x1E8, p + 0x1B0, 1);
  func_003D8080(p + 0x1E8, 0, func_000FDA10(func_000FDA10(s, 2), 0)->f);
  func_003D82B0(p + 0x1E8, 0);
  func_003D8320(p + 0x1E8, 0.0f);
}
