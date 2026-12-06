#include "common.h"
struct O { char pad[0x1C]; void* vp; char pad2[0x28]; void* vp2; char pad3[0xC0-0x4C]; char sub[0x170-0xC0]; void* f170; int f174, f178, f17C, f180, f184; };
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_00856E30[];
extern "C" u8 D_00856E60[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" u8 D_00891270[];
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void Gimmick_Construct(void*, void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_003CEC80(void*);
extern "C" void func_003CEDA0(void*);
extern "C" O* GimExplosion_Construct(O* p, void* a, void* b) {
  if (!D_00872CD8) {
    if (!D_00872C48) {
      TMainTask_Construct(D_00877120);
      func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00891270);
      D_00872C48 = 1;
    }
    D_00872CD8 = D_00877120;
  }
  Gimmick_Construct(p, func_000E5540(D_00872CD8, 8));
  p->vp = D_00856E30;
  p->vp2 = D_00856E60;
  p->f170 = a;
  p->f174 = 0; p->f178 = 0; p->f17C = 0; p->f180 = 0; p->f184 = 0;
  func_001F9D70(p->sub, b);
  func_003CEC80(p);
  func_003CEDA0(p);
  return p;
}
/* GimExplosion_Construct was func_003CEAC0 (address 0x003CEAC0); evidence: analysis/naming/names.csv */
