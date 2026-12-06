#include "common.h"
extern "C" void CsdmProject_GetSceneByKey(void* d, void* a, void* b);
extern "C" int func_00286520(void* p);
extern "C" void* func_002864C0(void* p);
extern "C" f32 func_00287860(void* p);
extern "C" f32 func_00287840(void* p);
extern "C" f32 func_00287820(void* p);
extern "C" void func_00287810(void* p, f32 f);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" u8 D_00850390[];
struct A8 { char pad[8]; A8(void* a, void* b) { CsdmProject_GetSceneByKey(this, a, b); } };
static inline void dtA(A8* a) { *(void**)a = D_00850390; CSDLIB_RCPtrAbs_Construct2(a, 0); }
extern "C" void func_00217600(void** p, void* q, f32 f) {
    if (*p) {
        A8 a(*p, q);
        if (func_00286520(&a)) {
            void* s0 = func_002864C0(&a);
            f32 e = func_00287860(func_002864C0(&a));
            f32 d = e - func_00287840(s0);
            if (f < 0.0f) f = -f;
            if (!(f <= d)) f = d;
            f32 lo = func_00287820(func_002864C0(&a));
            f = func_00287860(func_002864C0(&a)) - f;
            if (f > lo) func_00287810(func_002864C0(&a), f);
        }
        dtA(&a);
    }
}
