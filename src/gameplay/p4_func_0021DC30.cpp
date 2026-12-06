#include "common.h"
extern "C" u8 D_00850380[];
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
extern "C" s32 func_0021DC30(u8* p0, u8* p1, u8* p2) {
    u32 l58[2];
    volatile F2 l50;
    F2 l48;
    u32 l40[2];
    CVectorSq_Construct(l58);
    func_00287870(l40, func_002864C0(p1), p2);
    func_002825F0(&l48, func_002864C0(l40));
    l50.x = l48.x;
    l50.y = l48.y;
    *(void**)l40 = D_00850380;
    CSDLIB_RCPtrAbs_Construct2(l40, 0);
    func_00317430(l58, l50.x);
    func_00317440(l58, l50.y);
    CVectorSq_Construct2(p0, l58);
    CVectorSq_Destruct(l58, -1);
    return 0;
}
