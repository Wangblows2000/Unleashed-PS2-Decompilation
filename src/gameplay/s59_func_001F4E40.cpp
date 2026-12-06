#include "common.h"
struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));
extern void* D_00872F70;
extern "C" int func_00119AD0(void*);
extern "C" void sq_pushobject(void*, u64);
extern "C" void sq_pushstring(void*, int, int);
extern "C" void func_00116E70(void*, int);
extern "C" void func_00119630(void*, int, int);
extern "C" int func_00119CB0(void*, int);
extern "C" void sq_settop(void*, int);
extern "C" int func_001F4E40(U* p, int a, int b, int c) {
  int r = 0;
  int s = func_00119AD0(D_00872F70);
  sq_pushobject(D_00872F70, p->b);
  sq_pushstring(D_00872F70, a, -1);
  func_00116E70(D_00872F70, b);
  if (c) func_00119630(D_00872F70, -1, c);
  if (func_00119CB0(D_00872F70, -3) >= 0) r = 1;
  sq_settop(D_00872F70, s);
  return r;
}
