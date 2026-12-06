#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_008739FC;
extern "C" s8 D_00872C40;
extern "C" u8 D_008759C0[], D_008991F8[];
extern "C" void CMemoryCard_Construct(void*);
extern "C" void CMemoryCard_Destruct(void*, s32);
extern "C" s32* func_004FA370(void*);
extern "C" void func_004F9340(void*, s32, s32);
extern "C" s32 func_004F9430(void*, s32, s32, s32, s32);
extern "C" void func_004FA2B0(void*, s32, s32);
extern "C" void func_004FAA80(s32 a) {
    if (!D_008739FC) {
        if (!D_00872C40) {
            CMemoryCard_Construct(D_008759C0);
            __register_global_object(D_008759C0, (void*)CMemoryCard_Destruct, D_008991F8);
            D_00872C40 = 1;
        }
        D_008739FC = D_008759C0;
    }
    void* p = D_008739FC;
    s32 old = *func_004FA370(p);
    func_004F9340(p, a, 0);
    func_004F9430(p, 0, 0, 0, 1);
    func_004F9340(p, old, 0);
    func_004FA2B0(p, a, 0);
}
