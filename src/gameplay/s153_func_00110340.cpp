#include "common.h"
struct O { char pad[8]; void* vt; };
extern O* D_00872D98;
extern "C" void func_002A34F0(void* p, int a);
extern "C" void func_000D6BF0(void* p);
extern "C" u8 D_00853C90[];
static inline void mid(O* t) { t->vt = D_00853C90; func_002A34F0(t, 0); }
static inline void dd(O* t) { if (t) { mid(t); func_000D6BF0(t); } }
extern "C" void func_00110340() {
  O* t = D_00872D98;
  if (t) { dd(t); D_00872D98 = 0; }
}
