#include "common.h"
extern "C" char D_00850390[];
extern "C" void CsdmProject_GetSceneByKey(void*, int, int);
extern "C" int func_00286520(void*);
extern "C" int func_002864C0(void*);
extern "C" int func_00286EE0(int);
extern "C" int func_00286FA0(int, int);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, int);
struct L { void* vp; int pad; };
static inline void fin(L* l) { l->vp = D_00850390; CSDLIB_RCPtrAbs_Construct2(l, 0); }
extern "C" int func_00217440(int* t, int key, int x) {
  if (*t != 0) {
    L l;
    CsdmProject_GetSceneByKey(&l, *t, key);
    if (func_00286520(&l)) {
      int s = func_00286EE0(func_002864C0(&l));
      if (x) {
        if (s == func_00286FA0(func_002864C0(&l), x)) { fin(&l); return 1; }
      } else if (s < 0) { fin(&l); return 1; }
    }
    fin(&l);
  }
  return 0;
}
