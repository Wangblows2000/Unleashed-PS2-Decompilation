#include "common.h"
extern "C" void CsdmProject_GetSceneByKey(void* d, void* a, void* b);
extern "C" void func_00287870(void* d, void* a, void* b);
extern "C" int func_00286520(void* p);
extern "C" void* func_002864C0(void* p);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00283050(void*, f32);
extern "C" void func_00283090(void*, f32);
extern "C" u8 D_00850390[];
extern "C" u8 D_00850380[];
struct A8 { char pad[8]; A8(void* a, void* b) { CsdmProject_GetSceneByKey(this, a, b); } };
struct B8 { char pad[8]; B8(void* a, void* b) { func_00287870(this, a, b); } };
static inline void dtA(A8* a) { *(void**)a = D_00850390; CSDLIB_RCPtrAbs_Construct2(a, 0); }
static inline void dtB(B8* b) { *(void**)b = D_00850380; CSDLIB_RCPtrAbs_Construct2(b, 0); }
extern "C" void func_00217E20(void** p, void* q, void* r, f32 f, f32 g) {
    if (*p) {
        A8 a(*p, q);
        if (!func_00286520(&a)) { dtA(&a); return; }
        B8 b(func_002864C0(&a), r);
        if (!func_00286520(&b)) { dtB(&b); dtA(&a); return; }
        if (!(f < 0.0f)) func_00283050(func_002864C0(&b), f);
        if (!(g < 0.0f)) func_00283090(func_002864C0(&b), g);
        dtB(&b);
        dtA(&a);
    }
}
