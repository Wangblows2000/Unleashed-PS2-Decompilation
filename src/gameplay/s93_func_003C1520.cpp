#include "common.h"
struct O { char pad[0x1E8]; char sub[0x211-0x1E8]; u8 cnt; };
extern "C" int func_001099E0(void*, int);
extern "C" void func_003D82B0(void*, int);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D82F0(void*, int);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_003C18C0(void*, int);
extern "C" void func_001099B0(void*, int, int);
extern "C" void func_003C1520(O* p) {
  if (func_001099E0(p, 1)) {
    func_003D82B0(p->sub, 2); func_003D83D0(p->sub, 0.0f); func_003D82F0(p->sub, 0);
  } else {
    func_003D82B0(p->sub, 0); func_003D83D0(p->sub, 0.0f); func_003D82F0(p->sub, 1);
  }
  func_003D84C0(p->sub, 1.0f);
  func_003C18C0(p, 0);
  func_003C18C0(p, 2);
  func_001099B0(p, 1, 0);
  p->cnt++;
}
