#include "common.h"
extern "C" {
int func_00217530(void*, const void*, const void*);
void func_002194A0(void*, void*, const void*, const void*, int);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_004235B0(void*);
int func_004235C0(void*);
void func_00423140(void*);
void func_00681230(void*, const char*);
extern u8 D_00850390[];
extern char D_007F8700[16], D_007F8708[16], D_007F8710[16], D_007F8720[16], D_007F8730[16], D_007F8740[16], D_007F8748[16], D_007F8750[16];
}
struct Bs { Bs(void* a, const void* b, const void* c) { func_002194A0(this, a, b, c, 1); } };
struct L : Bs { L(void* a, const void* b, const void* c) : Bs(a, b, c) {} char pad[8]; };
extern "C" void func_00423290(char* t) {
  const char* a1[3] = {D_007F8720, D_007F8730, 0};
  int i;
  for (i = 0; a1[i]; i++) {
    if (func_00217530(*(void**)(*(char**)(t + 0x18) + 0x68), a1[i], D_007F8740)) func_004235B0(t);
  }
  if (func_004235C0(t)) return;
  const char* a2[3] = {D_007F8700, D_007F8708, 0};
  for (i = 0; a2[i]; i++) {
    if (func_00217530(*(void**)(*(char**)(t + 0x18) + 0x68), D_007F8710, a2[i])) {
      L tmp(*(void**)(*(char**)(t + 0x18) + 0x68), D_007F8710, a2[0]);
      *(void**)&tmp = D_00850390;
      CSDLIB_RCPtrAbs_Construct2(&tmp, 0);
    }
  }
  func_00423140(t);
  const char* a3[3] = {D_007F8750, D_007F8748, 0};
  char buf[0x20];
  if (*(int*)(t + 8) == 0) func_00681230(buf, D_007F8720);
  else func_00681230(buf, D_007F8730);
  for (i = 0; a3[i]; i++) {
    if (func_00217530(*(void**)(*(char**)(t + 0x18) + 0x68), buf, a3[i])) {
      L tmp(*(void**)(*(char**)(t + 0x18) + 0x68), buf, a3[0]);
      *(void**)&tmp = D_00850390;
      CSDLIB_RCPtrAbs_Construct2(&tmp, 0);
    }
  }
}
