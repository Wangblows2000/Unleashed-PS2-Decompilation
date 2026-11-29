#include "common.h"
extern "C" {
extern s16 D_007F1FA0[];
void* func_001F7D20(int);
void* func_000FDA10(void*, int);
void func_003D7B70(void*, int, int);
void func_000DA540(void*, void*, void*);
void func_003D7F10(void*, void*, int);
void func_003D8080(void*, int, int);
}
struct T { char pad[0x14]; int f14; };
struct O { char pad[0x1A0]; int idx; };
extern "C" void func_003C06A0(O* o) {
  char* b = (char*)o;
  void* s = func_001F7D20(D_007F1FA0[o->idx]);
  func_003D7B70(b + 0x1B0, ((T*)func_000FDA10(func_000FDA10(s, 0), 0))->f14, 1);
  func_000DA540(b + 0x1D0, b + 0x1B0, func_000FDA10(s, 1));
  func_003D7F10(b + 0x1E8, b + 0x1B0, 4);
  func_003D8080(b + 0x1E8, 0, ((T*)func_000FDA10(func_000FDA10(s, 2), 0))->f14);
  func_003D8080(b + 0x1E8, 1, ((T*)func_000FDA10(func_000FDA10(s, 2), 1))->f14);
  func_003D8080(b + 0x1E8, 2, ((T*)func_000FDA10(func_000FDA10(s, 2), 2))->f14);
  func_003D8080(b + 0x1E8, 3, ((T*)func_000FDA10(func_000FDA10(s, 2), 3))->f14);
}
