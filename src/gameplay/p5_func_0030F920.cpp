#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 sq_getinstanceup_Wrapper(void* L, s32 n);
extern "C" void* sq_getinstanceup_Wrapper2(void* L, s32 i);
extern "C" void* func_00317830(void* o);
extern "C" s32 func_0030A700(f32* out, void* L, s32 i);
extern "C" void func_001FA0B0(void* t, void* v);
extern "C" void func_001FA0D0(void* t, f32 x, f32 y, f32 z);
struct Z {};
inline bool get(void* p, void*& v, Z) {
    if (sq_getinstanceup_Wrapper(p, 2)) {
        v = sq_getinstanceup_Wrapper2(p, 2);
        return true;
    }
    return false;
}
inline s32 getf(f32* v, void* L, s32 i, Z) { return func_0030A700(v, L, i); }
extern "C" s32 func_0030F920(void** self, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 2) {
        void* o;
        if (get(L, o, Z())) {
            func_001FA0B0(*self, func_00317830(o));
            return 0;
        }
    } else if (n == 4) {
        f32 x, y, z;
        if (getf(&x, L, 2, Z()) && getf(&y, L, 3, Z()) && getf(&z, L, 4, Z())) {
            func_001FA0D0(*self, x, y, z);
            return 0;
        }
    }
    return -1;
}
