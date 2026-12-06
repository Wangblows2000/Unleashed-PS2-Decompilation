#include "common.h"
extern "C" s8 D_008739F8;
extern "C" void* D_008739FC;
extern "C" s8 D_00872C40;
extern "C" s32 D_008991A0[];
extern "C" s32 D_008991A4[];
extern "C" s32 D_008991A8[];
extern "C" char D_008759C0[];
extern "C" char D_00898A80[];
extern "C" char D_00898A90[];
extern "C" char D_00898AA0[];
extern "C" void CMemoryCard_Construct(void* p);
extern "C" void CMemoryCard_Destruct(void* p, int n);
extern "C" void func_004F7360(void* p, int n);
extern "C" void func_004F9270(void* p);
extern "C" void func_00539F80(void* o, void* d, void* l);
static inline void* getPool() {
    if (D_008739FC == 0) {
        if (D_00872C40 == 0) {
            CMemoryCard_Construct(D_008759C0);
            func_00539F80(D_008759C0, (void*)CMemoryCard_Destruct, D_00898A80);
            D_00872C40 = 1;
        }
        D_008739FC = D_008759C0;
    }
    return D_008739FC;
}
extern "C" void* func_004F73E0() {
    if (D_008739F8 == 0) {
        char* o = D_00898AA0;
        D_008991A0[0] = 0;
        D_008991A4[0] = 0;
        D_008991A8[0] = 0;
        *(void**)o = getPool();
        func_004F9270(*(void**)o);
        func_00539F80(D_00898AA0, (void*)func_004F7360, D_00898A90);
        D_008739F8 = 1;
    }
    return D_00898AA0;
}
