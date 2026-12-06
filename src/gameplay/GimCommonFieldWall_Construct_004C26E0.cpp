#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct B64 { u32 d[16]; };
class UnkVirt_004C26E0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(int a, int b); };
extern "C" u8 D_0085BF00[];
extern "C" u8 D_0085BF30[];
extern S509 D_00877120;
extern W19B D_00898540;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void NNModel_Construct();
extern "C" void NNModel_Destruct();
extern "C" void NNTexList_Construct();
extern "C" void NNTexList_Destruct();
extern "C" void func_003D8560();
extern "C" void func_003D8580();
extern "C" void __construct_array(void*, void (*)(), void (*)(), int, int);
extern "C" void func_004C2FE0(void*);
extern "C" void func_004C3180(void*);
extern "C" void func_004C34A0(void*);
extern "C" void* GimCommonFieldWall_Construct(char* t, B64* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00898540);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, src, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_0085BF00;
    *(void**)(t + 0x48) = D_0085BF30;
    *(B64*)(t + 0x170) = *src;
    __construct_array(t + 0x1B0, NNModel_Construct, NNModel_Destruct, 0x20, 3);
    __construct_array(t + 0x210, NNTexList_Construct, NNTexList_Destruct, 0x18, 3);
    __construct_array(t + 0x258, func_003D8560, func_003D8580, 0x10, 3);
    *(u8*)(t + 0x288) = 0;
    *(u8*)(t + 0x289) = 0;
    func_004C2FE0(t);
    func_004C3180(t);
    func_004C34A0(t);
    ((UnkVirt_004C26E0*)(t))->v19(4, 0x7D0);
    return t;
}
/* GimCommonFieldWall_Construct was func_004C26E0 (address 0x004C26E0); evidence: analysis/naming/names.csv */
