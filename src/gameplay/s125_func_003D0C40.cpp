#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Blk { u32 d[16]; };
extern "C" u8 D_00856F60[];
extern "C" u8 D_00856F90[];
extern S509 D_00877120;
extern W19B D_008912B0;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, void*);
class O { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
extern "C" void func_003D1040(void*);
extern "C" void func_003D1150(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void* GimSonicST2Wall_Construct(char* t, Blk* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008912B0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)a, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00856F60;
    *(void**)(t + 0x48) = D_00856F90;
    *(Blk*)(t + 0x170) = *a;
    NNModel_Construct(t + 0x1B0);
    NNTexList_Construct(t + 0x1D0);
    NNMotion_Construct(t + 0x1E8);
    *(int*)(t + 0x210) = 0;
    *(int*)(t + 0x214) = 1;
    *(int*)(t + 0x218) = 0;
    *(int*)(t + 0x21C) = -1;
    *(int*)(t + 0x220) = -1;
    func_003D1040(t);
    func_003D1150(t);
    ((O*)(t + 0))->v19(2, 0x7D0);
    {
        C_0084A2C0 l = func_001F9D00(t + 0xC0);
        func_001F80F0(t, &l);
    }
    return t;
}
/* GimSonicST2Wall_Construct was func_003D0C40 (address 0x003D0C40); evidence: analysis/naming/names.csv */
