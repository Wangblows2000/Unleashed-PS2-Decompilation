#include "common.h"
struct S48 { u32 w[12]; };
struct O { char pad[0x1C]; void* vp; char pad2[0x28]; void* vp2; char pad3[0x170-0x4C]; S48 s; s32 z; };
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_008568D0[];
extern "C" u8 D_00856900[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" u8 D_008910C0[];
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, void*, void*);
extern "C" void func_003C35A0(void*);
extern "C" O* GimEvilColumn_Construct(O* p, S48* a) {
  if (!D_00872CD8) {
    if (!D_00872C48) {
      TMainTask_Construct(D_00877120);
      func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008910C0);
      D_00872C48 = 1;
    }
    D_00872CD8 = D_00877120;
  }
  Gimmick_Construct2(p, a, func_000E5540(D_00872CD8, 8));
  p->vp = D_008568D0;
  p->vp2 = D_00856900;
  p->s = *a;
  p->z = 0;
  func_003C35A0(p);
  return p;
}
/* GimEvilColumn_Construct was func_003C3410 (address 0x003C3410); evidence: analysis/naming/names.csv */
