#include "common.h"
extern "C" char D_00850390[];
extern "C" void func_002842C0(void*, int, int, int);
extern "C" int func_00286520(void*);
extern "C" void func_00218700(void*, int, int);
extern "C" void func_00286410(void*);
extern "C" void CsdmRCPtr_Assign(void*, void*);
extern "C" int func_00286560(void*, int);
extern "C" void func_00286430(void*, int);
struct L { void* vp; int pad; };
extern "C" int func_00216FD0(void** self, int* p, int a, int b) {
  if (*p != 0) {
    L l;
    func_002842C0(&l, *p, a, 0);
    if (func_00286520(&l)) {
      if (b) func_00218700(p, a, b);
    }
    func_00286410(self);
    *self = D_00850390;
    CsdmRCPtr_Assign(self, &l);
    l.vp = D_00850390;
    func_00286430(&l, 0);
    return 0;
  } else {
    func_00286410(self);
    *self = D_00850390;
    return func_00286560(self, 0);
  }
}
