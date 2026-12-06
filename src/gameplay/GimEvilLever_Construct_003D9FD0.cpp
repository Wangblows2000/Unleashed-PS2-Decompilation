#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Blk { u32 d[15]; };
extern "C" u8 D_008572F0[];
extern "C" u8 D_00857320[];

extern S509 D_00877120;
extern W19B D_00891440;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void NNTexList_Destruct(void*);
extern "C" void NNModel_Destruct(void*);
class UnkVirt_003D9FD0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
extern "C" void __construct_array(void*, void (*)(void*), void (*)(void*), int, int);
extern "C" void NNMotion_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" void func_003DA430(void*);
extern "C" void func_003DA5A0(void*);
extern "C" void func_003DA6A0(void*);
extern "C" u8 D_0084A2C0[];
extern "C" void* GimEvilLever_Construct(char* t, Blk* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891440);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)a, func_000E5540(D_00872CD8, 5));
    *(void**)(t + 0x1C) = D_008572F0;
    *(void**)(t + 0x48) = D_00857320;
    *(char*)(t + 0x170) = 0;
    *(Blk*)(t + 0x174) = *a;
    __construct_array(t + 0x1B0, NNModel_Construct, NNModel_Destruct, 0x20, 2);
    __construct_array(t + 0x1F0, NNTexList_Construct, NNTexList_Destruct, 0x18, 2);
    NNMotion_Construct(t + 0x220);
    *(char*)(t + 0x248) = 0;
    *(char*)(t + 0x249) = 0;
    *(void**)(t + 0x25C) = D_0084A2C0;
    func_001F94C0(t + 0x250);
    *(int*)(t + 0x270) = 0;
    *(int*)(t + 0x278) = -1;
    *(int*)(t + 0x27C) = -1;
    func_003DA430(t);
    func_003DA5A0(t);
    func_003DA6A0(t);
    ((UnkVirt_003D9FD0*)t)->v19(2, 0x7D0);
    return t;
}
/* GimEvilLever_Construct was func_003D9FD0 (address 0x003D9FD0); evidence: analysis/naming/names.csv */
