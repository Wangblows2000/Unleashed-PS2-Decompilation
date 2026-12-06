#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct V70 { int a; int cnt; void** data; V70() : a(0), cnt(0), data(0) {} };
extern "C" {
extern V70* D_00873164;
extern char D_007CB880[];
extern char D_008813A0[];
extern void* D_008813B8[];
extern void* D_008813BC[];
void Vector_Reserve(V70*, int);
void* func_0028DEF0(int, char*, int);
void func_0028D5F0(void*);
void func_000D71D0(V70*, void**, int, void**);
}
extern "C" void func_0028D430() {
  D_00873164 = new V70;
  Vector_Reserve(D_00873164, 0x20);
  D_008813B8[0] = func_0028DEF0(0x18, D_007CB880, 0x34);
  D_008813BC[0] = func_0028DEF0(0x18, D_007CB880, 0x35);
  func_0028D5F0(D_008813A0);
  void* tmp = D_008813A0;
  func_000D71D0(D_00873164, D_00873164->data + D_00873164->cnt, 1, &tmp);
}
