#include "common.h"
extern "C" char D_0084B4B0[];
extern "C" char D_0084BD20[];
extern "C" char D_0084FD00[];
extern "C" char D_0084D790[];
extern "C" char D_0084A2C0[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" void CStateMachineBase_Construct(void*);
class Sub { public: virtual void v0(); virtual void v1(); virtual void v2(void* o); };
struct P { char pad[0xC4]; Sub sub; };
extern "C" void* CVector_Construct18(char* p) {
  CStateMachineBase_CStateBase_Construct(p);
  *(void**)p = D_0084B4B0;
  *(void**)p = D_0084BD20;
  *(long long*)(p + 0x60) = 0;
  *(void**)p = D_0084FD00;
  *(int*)(p + 0x68) = 0;
  *(int*)(p + 0x6C) = 0;
  *(int*)(p + 0x70) = 0;
  *(void**)(p + 0x8C) = D_0084A2C0;
  func_001F94C0(p + 0x80);
  *(void**)(p + 0x9C) = D_0084A2C0;
  func_001F94C0(p + 0x90);
  *(void**)(p + 0xAC) = D_0084A2C0;
  func_001F94C0(p + 0xA0);
  *(void**)(p + 0xBC) = D_0084A2C0;
  func_001F94C0(p + 0xB0);
  char* s = p + 0xC4;
  CStateMachineBase_Construct(s);
  *(void**)s = D_0084D790;
  ((P*)p)->sub.v2(p);
  return p;
}
/* CVector_Construct18 was func_00207790 (address 0x00207790); evidence: analysis/naming/names.csv */
