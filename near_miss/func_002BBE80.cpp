// near miss: 35/40, constant 2 kept in $v1 instead of $a1
#include "common.h"
extern "C" s32 func_00119AD0(void*);
extern "C" s32 sq_getinstanceup_Wrapper9(void*);
extern "C" s32 sq_getinstanceup_Wrapper10(void*, s32);
struct T { char p0[0xC]; s32 xC; };
struct Self { char p0[0x4C]; T* x4C; };
struct Z {};
static inline bool get(void* o, s32* out, Z) {
    if (sq_getinstanceup_Wrapper9(o)) { *out = sq_getinstanceup_Wrapper10(o, 2); return true; }
    return false;
}
extern "C" s32 func_002BBE80(Self* self, void* o) {
    s32 r = func_00119AD0(o);
    if (r == 1) { self->x4C->xC = 0; return 0; }
    if (r == 2) { s32 v; if (get(o, &v, Z())) { self->x4C->xC = v; return 0; } }
    return -1;
}
