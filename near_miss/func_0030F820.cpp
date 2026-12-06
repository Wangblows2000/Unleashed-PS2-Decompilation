// near miss: 53/64, n!=4 test gives bnel+li -1 instead of bne+nop (all builds)
#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 sq_getinstanceup_Wrapper(void* L, s32 n);
extern "C" void* sq_getinstanceup_Wrapper2(void* L, s32 i);
extern "C" void* func_00317830(void* o);
extern "C" s32 func_0030A700(f32* out, void* L, s32 i);
extern "C" void func_001FA070(void* t, void* v);
extern "C" void func_001FA090(void* t, f32 x, f32 y, f32 z);
struct Z {};
inline bool get(void* p, void*& v, Z) {
    if (sq_getinstanceup_Wrapper(p, 2)) {
        v = sq_getinstanceup_Wrapper2(p, 2);
        return true;
    }
    return false;
}
inline s32 getf(f32* x, void* L, s32 i, Z) { return func_0030A700(x, L, i); }
extern "C" s32 func_0030F820(void** self, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 2) {
        void* o;
        if (get(L, o, Z())) {
            func_001FA070(*self, func_00317830(o));
            return 0;
        }
        return -1;
    }
    f32 x, y, z;
    if (n != 4) goto fail;
    if (getf(&x, L, 2, Z()) && getf(&y, L, 3, Z()) && getf(&z, L, 4, Z())) {
        func_001FA090(*self, x, y, z);
        return 0;
    }
fail:
    return -1;
}
