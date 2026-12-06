#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern "C" u8 D_00858A40[];
extern S509 D_00877120;
extern W19B D_00892290;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void TObject_Construct(void*, int);
extern "C" void DisplayerBase_Construct2(void*);
extern "C" void __construct_array(void*, void*, void*, int, int);
extern "C" void NNModel_Construct();
extern "C" void NNModel_Destruct();
extern "C" void NNTexList_Construct();
extern "C" void NNTexList_Destruct();
extern "C" void func_001FA490(void*, void*);
extern "C" u8 D_007C2DE0[];
extern "C" void func_0041C7E0(void*);
extern "C" void func_0041C920(void*);
extern "C" void func_0041CA20(void*);
extern "C" void func_0041C9F0(void*);
extern "C" void* StaticGimRing_Construct(char* t) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00892290);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    TObject_Construct(t, func_000E5540(D_00872CD8, 3));
    *(void**)(t + 0x1C) = D_00858A40;
    DisplayerBase_Construct2(t + 0x20);
    __construct_array(t + 0x4C, (void*)NNModel_Construct, (void*)NNModel_Destruct, 0x20, 7);
    __construct_array(t + 0x12C, (void*)NNTexList_Construct, (void*)NNTexList_Destruct, 0x18, 7);
    *(int*)(t + 0x1D4) = 0;
    func_001FA490(t + 0x1E0, D_007C2DE0);
    func_0041C7E0(t);
    func_0041C920(t);
    func_0041CA20(t);
    func_0041C9F0(t);
    return t;
}
/* StaticGimRing_Construct was func_0041C0B0 (address 0x0041C0B0); evidence: analysis/naming/names.csv */
