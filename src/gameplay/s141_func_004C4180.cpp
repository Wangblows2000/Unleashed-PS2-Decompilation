#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct B52 { u32 d[13]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_004C4180 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(int a, int b); };
extern "C" u8 D_0085BF70[];
extern "C" u8 D_0085BFA0[];
extern S509 D_00877120;
extern W19B D_00898560;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void func_002F3960(void*);
extern "C" void func_004C44E0(void*);
extern "C" void func_004C46B0(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const C_0084A2C0&);
extern "C" void* GimCommonIFPlayItem_Construct(char* t, B52* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00898560);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, src, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_0085BF70;
    *(void**)(t + 0x48) = D_0085BFA0;
    *(B52*)(t + 0x170) = *src;
    NNModel_Construct(t + 0x1A4);
    NNTexList_Construct(t + 0x1C4);
    NNMotion_Construct(t + 0x1DC);
    NNModel_Construct(t + 0x204);
    NNTexList_Construct(t + 0x224);
    NNMotion_Construct(t + 0x23C);
    *(u8*)(t + 0x264) = 0;
    *(u8*)(t + 0x265) = 0;
    *(int*)(t + 0x268) = -1;
    func_002F3960(t + 0x26C);
    func_004C44E0(t);
    func_004C46B0(t);
    {
        C_0084A2C0 v = func_001F9D00(t + 0xC0);
        func_001F80F0(t, v);
    }
    ((UnkVirt_004C4180*)(t))->v19(4, 0x20103E8);
    return t;
}
/* GimCommonIFPlayItem_Construct was func_004C4180 (address 0x004C4180); evidence: analysis/naming/names.csv */
