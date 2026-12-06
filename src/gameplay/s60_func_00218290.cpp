#include "common.h"
extern "C" char D_00850390[];
extern "C" void CsdmProject_GetSceneByKey(void*, int, int);
extern "C" int func_00286520(void*);
extern "C" int func_002864C0(void*);
extern "C" float func_00287860(int);
extern "C" float func_00287840(int);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, int);
struct L { void* vp; int pad; };
extern "C" float func_00218290(int* t, int key) {
  if (*t != 0) {
    L l;
    CsdmProject_GetSceneByKey(&l, *t, key);
    if (func_00286520(&l)) {
      int p = func_002864C0(&l);
      float r = func_00287860(func_002864C0(&l)) - func_00287840(p);
      l.vp = D_00850390;
      CSDLIB_RCPtrAbs_Construct2(&l, 0);
      return r;
    }
    l.vp = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&l, 0);
  }
  return -1.0f;
}
