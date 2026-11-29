#include "common.h"
struct O { char pad[0x1A0]; s32 idx; };
class UnkVirt_003C0820 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); };
extern "C" s16 D_007F1FA0[];
extern "C" void* func_001F7D20(int);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_00108D70(void*, int, int);
extern "C" UnkVirt_003C0820* func_001090D0(void*, int);
extern "C" void* func_001FE7A0(void*, int, int);
extern "C" void* func_001FE6E0(void*);
extern "C" void* func_001FEE70(void*, void*);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_003C0820(O* p) {
  void* a = func_001F7D20(D_007F1FA0[p->idx]);
  void* b = func_000FDA10(func_000FDA10(a, 3), 0);
  int c = *(int*)((char*)b + 0x18);
  void* d = func_000FDA10(func_000FDA10(a, 3), 0);
  func_00108D70(p, *(int*)((char*)d + 0x14), c);
  UnkVirt_003C0820* o = func_001090D0(p, 0);
  char t1[16]; char t2[16];
  void* x = func_001FE7A0(t1, 0x34, 0xB);
  void* y = func_001FE6E0(t2);
  o->v3(func_001FEE70(x, y));
  func_002152F0(func_001090D0(p, 0), (char*)p + 0xC0);
}
