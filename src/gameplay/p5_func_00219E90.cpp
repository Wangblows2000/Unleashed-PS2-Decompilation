#include "common.h"
extern "C" u8 D_00850380[];
extern "C" u8 D_00850390[];
extern "C" void func_00218A10(void*, void*, void*);
extern "C" s32 func_00286520(void*);
extern "C" void CVectorSq_Construct(void*);
extern "C" void* func_002864C0(void*);
extern "C" void func_00287870(void*, void*, void*);
extern "C" void func_002825F0(void*, void*);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, s32);
extern "C" void func_00317430(void*, f32);
extern "C" void func_00317440(void*, f32);
extern "C" void CVectorSq_Construct2(void*, void*);
extern "C" void CVectorSq_Destruct(void*, s32);
struct F2 { f32 x, y; };
extern "C" s32 func_00219E90(u8* p0, u8* p1, u8* p2, u8* p3) {
    u32 r[2];
    u32 v[2];
    volatile F2 l48;
    F2 l40;
    u32 l38[2];
    func_00218A10(r, p1, p2);
    CVectorSq_Construct(v);
    if (func_00286520(r)) {
        func_00287870(l38, func_002864C0(r), p3);
        func_002825F0(&l40, func_002864C0(l38));
        l48.x = l40.x;
        l48.y = l40.y;
        *(void**)l38 = D_00850380;
        CSDLIB_RCPtrAbs_Construct2(l38, 0);
        func_00317430(v, l48.x);
        func_00317440(v, l48.y);
    }
    CVectorSq_Construct2(p0, v);
    CVectorSq_Destruct(v, -1);
    *(void**)r = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(r, 0);
    return 0;
}
