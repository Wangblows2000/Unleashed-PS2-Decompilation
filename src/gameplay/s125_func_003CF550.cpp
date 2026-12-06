#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Blk { u32 d[14]; };
extern "C" u8 D_00856EA0[];
extern "C" u8 D_00856ED0[];
extern S509 D_00877120;
extern W19B D_00891290;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void*);
extern "C" void func_001F80F0(void*, void*);
class O { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
extern "C" void func_003CF8E0(void*);
extern "C" void GimSonicST2Floor_CreateBoxShape(void*);
extern "C" void func_003CFBE0(void*);
extern "C" void* GimSonicST2Floor_Construct(char* t, Blk* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891290);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)a, func_000E5540(D_00872CD8, 5));
    *(void**)(t + 0x1C) = D_00856EA0;
    *(void**)(t + 0x48) = D_00856ED0;
    *(Blk*)(t + 0x170) = *a;
    NNModel_Construct(t + 0x1A8);
    NNTexList_Construct(t + 0x1C8);
    *(int*)(t + 0x1E0) = 0;
    *(u8*)(t + 0x1E4) = 0;
    *(int*)(t + 0x1E8) = 0;
    *(int*)(t + 0x1EC) = 0;
    *(int*)(t + 0x1F0) = -1;
    *(int*)(t + 0x1F4) = -1;
    func_003CF8E0(t);
    GimSonicST2Floor_CreateBoxShape(t);
    func_003CFBE0(t);
    {
        CVector l = func_001F9D00(t + 0xC0);
        func_001F80F0(t, &l);
    }
    ((O*)t)->v19(2, 0x7D0);
    return t;
}
/* GimSonicST2Floor_Construct was func_003CF550 (address 0x003CF550); evidence: analysis/naming/names.csv */
