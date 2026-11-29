#include "common.h"
struct It { int p; };
struct L { int pad; int k; It it; };
extern "C" void func_001677E0(It* out, void* m, int* key);
extern "C" int func_00167120(char* s, int key) {
  L l;
  l.k = key;
  func_001677E0(&l.it, s + 0x10, &l.k);
  if (l.it.p != (int)(s + 0x14)) return *(int*)(l.it.p + 0x10);
  return -1;
}
