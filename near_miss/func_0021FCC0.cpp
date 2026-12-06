// near miss: 39/72 words, n==3 path: x/y loads sink after func_002864C0 call
#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 sq_getinstanceup_Wrapper(void* L, s32 n);
extern "C" void* sq_getinstanceup_Wrapper2(void* L, s32 i);
extern "C" f32 func_00317400(void* o);
extern "C" f32 func_00317410(void* o);
extern "C" void* func_002864C0(void* self);
extern "C" void func_00287E30(void* t, f32 x, f32 y);
extern "C" s32 func_0030A700(f32* out, void* L, s32 i);
struct Z {};
inline bool get(void* p, void*& v, Z) {
    if (sq_getinstanceup_Wrapper(p, 2)) {
        v = sq_getinstanceup_Wrapper2(p, 2);
        return true;
    }
    return false;
}
inline s32 getf(f32* v, void* L, s32 i) { return func_0030A700(v, L, i); }
inline void set(void* self, f32 a, f32 b) { func_00287E30(func_002864C0(self), a, b); }
extern "C" s32 func_0021FCC0(void* self, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 2) {
        void* o;
        if (get(L, o, Z())) {
            set(self, func_00317400(o), func_00317410(o));
            return 0;
        }
    } else if (n == 3) {
        f32 x, y;
        if (getf(&x, L, 2) && getf(&y, L, 3)) {
            set(self, x, y);
            return 0;
        }
    }
    return -1;
}
