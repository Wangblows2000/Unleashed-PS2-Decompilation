#include "common.h"
extern "C" void func_00284CA0(void* d, void* s);
extern "C" void func_00284C90(void* d, void* s);
extern "C" void func_002171D0(void* a, void* b);
extern "C" void* func_002864C0(void* p);
extern "C" void func_00287E30(void* p, f32 a, f32 b);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_000FEA60(void* p);
extern "C" u8 D_00850390[];
struct Loc { void* vp; int p; };
extern "C" void func_002190B0(void** self, f32 x, f32 y) {
    if (*self) {
        int end;
        int it;
        func_00284CA0(&end, *self);
        func_00284C90(&it, *self);
        goto test;
        body: {
            Loc a;
            func_002171D0(&a, &it);
            func_00287E30(func_002864C0(&a), x, y);
            a.vp = D_00850390;
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            func_000FEA60(&it);
        }
        test:
        if (it != end) goto body;
    }
}
