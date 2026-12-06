#include "common.h"
extern "C" char D_0084B4B0[];
extern "C" char D_0084B470[];
extern "C" char D_0084BC80[];
extern "C" char D_0084FFA0[];
extern "C" char D_0084A2C0[];
extern "C" char D_007C2DD0[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, char*);
extern "C" void* CVector_Construct19(char* p) {
  CStateMachineBase_CStateBase_Construct(p);
  *(void**)p = D_0084B4B0;
  *(void**)p = D_0084B470;
  *(void**)p = D_0084BC80;
  *(int*)(p + 0x5C) = 0;
  *(void**)p = D_0084FFA0;
  *(void**)(p + 0x6C) = D_0084A2C0;
  func_001F94C0(p + 0x60);
  *(void**)(p + 0x7C) = D_0084A2C0;
  func_001F94C0(p + 0x70);
  char* s = p + 0x80;
  *(int*)s = 0;
  *(void**)(p + 0x9C) = D_0084A2C0;
  func_001F9760(s + 0x10, D_007C2DD0);
  *(int*)(s + 0x20) = 0;
  *(int*)(p + 0xB0) = 0;
  *(int*)(p + 0xB4) = 0;
  *(int*)(p + 0xB8) = 0;
  return p;
}
/* CVector_Construct19 was func_0020B660 (address 0x0020B660); evidence: analysis/naming/names.csv */
