#include "common.h"
struct B { u8 f : 1; u8 n : 7; };
extern "C" int func_000DCD50(void* p, int z, u32 n, int a);
extern "C" int BasicString_AssignCStr(u8* p, int a) {
  u32 n;
  if (*(u32*)p & 1) n = *(u32*)(p + 4);
  else n = ((B*)p)->n;
  return func_000DCD50(p, 0, n, a);
}
/* BasicString_AssignCStr was func_000DCD20 (address 0x000DCD20); evidence: analysis/naming/names.csv */
