#include "common.h"
extern "C" char D_00850390[];
extern "C" void CsdmProject_GetSceneByKey(void*, int, int);
extern "C" int func_00286520(void*);
extern "C" int func_002864C0(void*);
extern "C" void func_00286E50(int, int);
extern "C" void func_00286E90(int);
extern "C" float func_00287840(int);
extern "C" void func_00287810(int, float);
extern "C" void func_00287FD0(int);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, int);
struct L { void* vp; int pad; };
extern "C" void func_00218350(int* t, int key, int x) {
  if (*t != 0) {
    L l;
    CsdmProject_GetSceneByKey(&l, *t, key);
    if (func_00286520(&l)) {
      if (x) {
        func_00286E50(func_002864C0(&l), x);
        int a = func_002864C0(&l);
        int b = func_002864C0(&l);
        func_00287810(b, func_00287840(a));
        func_00287FD0(func_002864C0(&l));
      } else {
        func_00286E90(func_002864C0(&l));
      }
    }
    l.vp = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&l, 0);
  }
}
