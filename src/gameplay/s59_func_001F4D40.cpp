#include "common.h"
struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));
extern void* D_00872F70;
extern "C" int func_00119AD0(void*);
extern "C" void sq_pushobject(void*, u64);
extern "C" void func_00116CB0(void*, int);
extern "C" void func_00116E00(void*, int);
extern "C" int func_00119CB0(void*, int);
extern "C" void sq_settop(void*, int);
extern "C" int SqObject_RawSetIntUserPointer(U* p, int a, int b) {
  int r = 0;
  int s = func_00119AD0(D_00872F70);
  sq_pushobject(D_00872F70, p->b);
  func_00116CB0(D_00872F70, a);
  func_00116E00(D_00872F70, b);
  if (func_00119CB0(D_00872F70, -3) >= 0) r = 1;
  sq_settop(D_00872F70, s);
  return r;
}
/* SqObject_RawSetIntUserPointer was func_001F4D40 (address 0x001F4D40); evidence: analysis/naming/names.csv */
