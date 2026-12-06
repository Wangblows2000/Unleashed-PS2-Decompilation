#include "common.h"
extern "C" u8 D_00850390[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void CsdmRCPtr_Assign(void*, void*);
extern "C" void func_002171D0(void** self, int** o) { char* q = (char*)*o + 0xC; CSDLIB_RCPtrAbs_Construct(self); *self = D_00850390; CsdmRCPtr_Assign(self, q + 4); }
