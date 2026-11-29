#include "common.h"
extern "C" char D_00850390[];
extern "C" void func_002843D0(void*, int, int);
extern "C" int func_00286520(void*);
extern "C" int func_002864C0(void*);
extern "C" int func_00287E00(int);
extern "C" void func_00286430(void*, int);
struct L { void* vp; int pad; };
extern "C" int func_00217A50(int* t, int key) {
  if (*t == 0) return 0;
  L l;
  func_002843D0(&l, *t, key);
  if (func_00286520(&l) == 0) { l.vp = D_00850390; func_00286430(&l, 0); return 0; }
  if (func_00287E00(func_002864C0(&l)) == 0) { l.vp = D_00850390; func_00286430(&l, 0); return 0; }
  l.vp = D_00850390;
  func_00286430(&l, 0);
  return 1;
}
