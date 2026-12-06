#include "common.h"
struct S36A { char pad[0x34]; s32 n; };
struct S36E { s32 a; void* p; };
extern "C" S36E* func_00157790(S36A*, s32);
extern "C" s32 func_001165E0(void*);
extern "C" void sq_pushstring(S36A*, const char*, s32);
extern "C" s32 sq_throwerror(S36A*, const char*);
extern "C" char D_007AB2A0[];
extern "C" char D_007AB220[];
extern "C" char D_007AB210[];
extern "C" char D_007AB2B0[];
extern "C" s32 _thread_getstatus(S36A* self) {
    switch (func_001165E0(func_00157790(self, self->n)->p)) {
    case 0: sq_pushstring(self, D_007AB2A0, -1); break;
    case 1: sq_pushstring(self, D_007AB220, -1); break;
    case 2: sq_pushstring(self, D_007AB210, -1); break;
    default: return sq_throwerror(self, D_007AB2B0);
    }
    return 1;
}
/* _thread_getstatus was func_00120C80 (address 0x00120C80); evidence: analysis/naming/names.csv */
