#include "common.h"
struct O { char pad[4]; u16 f; char pad1[0x1C-6]; void* vp; void* x; };
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_00853060[];
extern "C" u8 D_00856DC0[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" u8 D_00891250[];
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void TObject_Construct(void*, void*);
extern "C" O* CSonicEffectRipple_Construct(O* p, void* a) {
  if (!D_00872CD8) {
    if (!D_00872C48) {
      TMainTask_Construct(D_00877120);
      func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00891250);
      D_00872C48 = 1;
    }
    D_00872CD8 = D_00877120;
  }
  TObject_Construct(p, func_000E5540(D_00872CD8, 0x11));
  p->vp = D_00853060;
  p->x = a;
  p->f |= 8;
  p->vp = D_00856DC0;
  return p;
}
/* CSonicEffectRipple_Construct was func_003CE690 (address 0x003CE690); evidence: analysis/naming/names.csv */
