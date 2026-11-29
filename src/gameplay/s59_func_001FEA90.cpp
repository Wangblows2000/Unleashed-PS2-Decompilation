#include "common.h"
struct G { char pad[0xC]; void* m; };
extern G* D_0077F760[];
extern char D_007B1F90[];
extern "C" void* func_00193BA0(void*);
extern "C" void* func_00192810(void*, u32, int);
extern "C" void* func_0067D008(void*, void*);
extern "C" void* func_0067B560();
static inline void chk(u32 v) { if (!(v < 0x80)) { func_0067D008(D_0077F760[0]->m, D_007B1F90); func_0067B560(); } }
extern "C" void* func_001FEA90(void* t, u32 a, u32 b, u32 c) {
  func_00193BA0(t);
  chk(a); func_00192810(t, a, 1);
  chk(b); func_00192810(t, b, 1);
  chk(c); func_00192810(t, c, 1);
  return t;
}
