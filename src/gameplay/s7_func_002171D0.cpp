#include "common.h"
extern "C" u8 D_00850390[];
extern "C" void func_00286410(void*);
extern "C" void CsdmRCPtr_Assign(void*, void*);
extern "C" void func_002171D0(void** self, int** o) { char* q = (char*)*o + 0xC; func_00286410(self); *self = D_00850390; CsdmRCPtr_Assign(self, q + 4); }
