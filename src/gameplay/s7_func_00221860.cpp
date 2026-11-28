#include "common.h"
extern "C" u8 D_00850380[];
extern "C" void func_00286430(void*, int);
static inline void dt(void** t) { if (t) { *t = D_00850380; func_00286430(t, 0); } }
extern "C" void func_00221860(int self, char* o) { if (o) dt((void**)(o + 8)); }
