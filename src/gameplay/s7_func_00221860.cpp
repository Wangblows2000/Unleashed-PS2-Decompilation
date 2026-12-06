#include "common.h"
extern "C" u8 D_00850380[];
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, int);
static inline void dt(void** t) { if (t) { *t = D_00850380; CSDLIB_RCPtrAbs_Construct2(t, 0); } }
extern "C" void func_00221860(int self, char* o) { if (o) dt((void**)(o + 8)); }
