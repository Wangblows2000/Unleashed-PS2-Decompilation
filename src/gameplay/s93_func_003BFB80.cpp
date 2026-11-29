#include "common.h"
class UnkVirt_003BFB80 { public:
  char pad[0x1C]; virtual void v0(); virtual f32 v1();
  char pad2[0x1C0-0x20]; u32 cnt; char pad3[8]; s32 state; char pad4[0x250-0x1D0]; f32 t; };
extern "C" void func_003BFC30(void*, u32);
extern "C" void func_003BFE80(void*, u32);
extern "C" void func_003BFB80(UnkVirt_003BFB80* p) {
  for (u32 i = 0; i < 16; i++) {
    if (p->state == 1 && i < p->cnt) func_003BFC30(p, i);
    func_003BFE80(p, i);
  }
  if (!(p->t < 0.0f)) p->t = p->t - p->v1();
}
