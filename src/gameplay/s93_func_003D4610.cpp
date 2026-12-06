#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" u8 D_00877120[];
extern "C" u8 D_008771D0[];
extern "C" u8 D_008913A0[];
extern "C" u8 D_00891390[];
extern "C" void func_003D4700(void*);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000E53B0(void*);
extern "C" void func_000D3100(void*);
extern "C" void func_000D9040(void*);
extern "C" void MScenario_vfunc02(void* p) {
  func_003D4700(p);
  if (!D_00872CD8) {
    if (!D_00872C48) {
      TMainTask_Construct(D_00877120);
      func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008913A0);
      D_00872C48 = 1;
    }
    D_00872CD8 = D_00877120;
  }
  func_000E53B0(D_00872CD8);
  if (!D_00872C64) {
    if (!D_00872C54) {
      func_000D2F60(D_008771D0);
      func_00539F80(D_008771D0, (void*)func_000D2F90, D_00891390);
      D_00872C54 = 1;
    }
    D_00872C64 = D_008771D0;
  }
  func_000D3100(D_00872C64);
  func_000D9040(p);
}
/* MScenario_vfunc02 was func_003D4610 (address 0x003D4610); evidence: analysis/naming/names.csv */
