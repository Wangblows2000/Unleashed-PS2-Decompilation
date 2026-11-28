#include "common.h"
extern "C" void func_000D5680();
extern "C" int func_000D64E0(int);
extern "C" void func_000D56E0(void*);
extern "C" void func_000D57A0(void*);
extern "C" void func_000D54F0(int* p) {
  int v = p[-1];
  if (v == 0xFEFEFEFE) { func_000D5680(); return; }
  if (v == func_000D64E0(10)) func_000D56E0(p);
  else func_000D57A0(p);
}
