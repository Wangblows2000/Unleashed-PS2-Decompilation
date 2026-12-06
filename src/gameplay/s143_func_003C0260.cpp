#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct B60 { u32 d[15]; };
extern "C" void func_001F9760(void*, char*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" u8 D_00856720[];
extern "C" u8 D_00856750[];
extern "C" u8 D_0084A2C0[];
extern S509 D_00877120;
extern W19B D_00891070;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" f32 D_007C2DC0[4];
extern "C" char D_007C2DD0[];
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void func_003C06A0(void*);
extern "C" void func_003C0820(void*);
extern "C" void func_003C0930(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, void*);
class VT { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
extern "C" void* GimEvilShutter_Construct(char* t, B60* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891070);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, src, func_000E5540(D_00872CD8, 5));
    *(void**)(t + 0x1C) = D_00856720;
    *(void**)(t + 0x48) = D_00856750;
    t[0x170] = 0;
    *(B60*)(t + 0x174) = *src;
    NNModel_Construct(t + 0x1B0);
    NNTexList_Construct(t + 0x1D0);
    NNMotion_Construct(t + 0x1E8);
    t[0x210] = 0;
    t[0x211] = 0;
    t[0x212] = 0;
    *(int*)(t + 0x214) = 0;
    *(void**)(t + 0x22C) = D_0084A2C0;
    func_001F9760(t + 0x220, D_007C2DD0);
    *(f32*)(t + 0x230) = D_007C2DC0[0];
    *(f32*)(t + 0x234) = D_007C2DC0[1];
    *(f32*)(t + 0x238) = D_007C2DC0[2];
    *(f32*)(t + 0x23C) = D_007C2DC0[3];
    *(int*)(t + 0x240) = -1;
    *(int*)(t + 0x244) = -1;
    func_003C06A0(t);
    func_003C0820(t);
    func_003C0930(t);
    {
        C_0084A2C0 v = func_001F9D00(t + 0xC0);
        func_001F80F0(t, &v);
    }
    ((VT*)t)->v19(2, 0x7D0);
    return t;
}
/* GimEvilShutter_Construct was func_003C0260 (address 0x003C0260); evidence: analysis/naming/names.csv */
