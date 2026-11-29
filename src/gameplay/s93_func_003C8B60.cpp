#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" void func_00118F20(void*);
extern "C" void func_00116C00(void*, void*, int);
extern "C" int func_0011A5C0(void*, int);
extern "C" void func_00119AE0(void*, int);
extern "C" void func_00119B80(void*, int);
extern "C" int func_0011AD00(void*, int, int, int);
extern "C" void func_001199F0(void*, int, void*, void*);
extern "C" u8 D_007F28F8[];
extern "C" void func_003C8360();
extern "C" int func_003C8B60(void (*f)(), void* s1) {
  f();
  int s0 = func_00119AD0(s1);
  func_00118F20(s1);
  func_00116C00(s1, D_007F28F8, -1);
  int ok;
  if (func_0011A5C0(s1, -2) < 0) {
    func_00119AE0(s1, s0);
    ok = 0;
  } else {
    func_00119B80(s1, -2);
    func_00118F20(s1);
    if (func_0011AD00(s1, 1, 1, 1) < 0) {
      func_00119AE0(s1, s0);
      ok = 0;
    } else {
      func_00119B80(s1, -2);
      ok = 1;
    }
  }
  if (ok) {
    int z = 0;
    func_001199F0(s1, -1, &z, (void*)func_003C8360);
  }
  return 1;
}
