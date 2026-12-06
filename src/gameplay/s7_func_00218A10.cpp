#include "common.h"
extern "C" u8 D_00850390[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_00286560(void*, int);
extern "C" void CsdmProject_GetSceneByKey(void*, int);
extern "C" void func_00218A10(void** self, int* o) { int v = *o; if (v) { CsdmProject_GetSceneByKey(self, v); } else { CSDLIB_RCPtrAbs_Construct(self); *self = D_00850390; func_00286560(self, 0); } }
