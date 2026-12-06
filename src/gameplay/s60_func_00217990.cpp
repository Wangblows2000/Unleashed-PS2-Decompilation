#include "common.h"
extern "C" char D_00850390[];
extern "C" char D_00850380[];
extern "C" void CsdmProject_GetSceneByKey(void*, int, int);
extern "C" void func_00287870(void*, int, int);
extern "C" int func_00286520(void*);
extern "C" int func_002864C0(void*);
extern "C" void func_00282750(int, int);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, int);
struct L { void* vp; int pad; };
extern "C" void func_00217990(int* t, int key, int x) {
  if (*t != 0) {
    L a;
    CsdmProject_GetSceneByKey(&a, *t, key);
    if (func_00286520(&a)) {
      L b;
      func_00287870(&b, func_002864C0(&a), x);
      if (func_00286520(&b)) func_00282750(func_002864C0(&b), 1);
      b.vp = D_00850380;
      CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    a.vp = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
  }
}
