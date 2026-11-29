#include "common.h"
extern "C" u8 D_008566B0[];
extern "C" u8 D_008566E0[];
extern "C" void func_001089E0(void*, int);
extern "C" void func_000D6BF0(void*);
struct T { char pad[4]; u16 f; };
struct O { char pad[0x1C]; void* vp; char pad2[0x28]; void* vp2; char pad3[0x184]; T* a[16]; };
extern "C" O* func_003BF9E0(O* p, s16 d) {
  if (p) {
    p->vp = D_008566B0;
    p->vp2 = D_008566E0;
    for (u32 i = 0; i < 16; i++) {
      T* t = p->a[i];
      if (t) { t->f |= 1; p->a[i] = 0; }
    }
    func_001089E0(p, 0);
    if (d > 0) func_000D6BF0(p);
  }
  return p;
}
