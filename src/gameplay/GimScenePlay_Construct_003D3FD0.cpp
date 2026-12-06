#include "common.h"
struct S48 { u32 w[14]; };
struct F { char pad[0x1A4]; s32 f; };
struct O { char pad[0x1C]; void* vp; char pad2[0x28]; void* vp2; char pad3[0x170-0x4C]; S48 s; u8 b0; u8 b1; };
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_008570E0[];
extern "C" u8 D_00857110[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" u8 D_00891380[];
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, void*, void*);
extern "C" void func_003C35A0(void*);
extern "C" O* GimScenePlay_Construct(O* p, S48* a) {
  if (!D_00872CD8) {
    if (!D_00872C48) {
      TMainTask_Construct(D_00877120);
      func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00891380);
      D_00872C48 = 1;
    }
    D_00872CD8 = D_00877120;
  }
  Gimmick_Construct2(p, a, func_000E5540(D_00872CD8, 8));
  p->vp = D_008570E0;
  p->vp2 = D_00857110;
  p->s = *a;
  p->b0 = 0;
  p->b1 = 0;
  F* q = (F*)p;
  if (!q->f) q->f = 1;
  return p;
}
/* GimScenePlay_Construct was func_003D3FD0 (address 0x003D3FD0); evidence: analysis/naming/names.csv */
