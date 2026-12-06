#include "common.h"
struct W19M { u32 d[8]; };
struct W19B { u32 d[4]; };
extern W19M D_00877120;
extern W19B D_00886920;
extern W19M* D_00872CD8;
extern s8 D_00872C48;
extern "C" u8 D_00854450[];
extern "C" u8 D_00854480[];
extern "C" u8 D_007C2DE0[];
extern "C" void TMainTask_Construct(W19M* m);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(W19M* m, int a);
extern "C" void Gimmick_Construct2(void* t, void* s, int a);
extern "C" void NNModel_Construct(void* t);
extern "C" void NNTexList_Construct(void* t);
extern "C" void NNMotion_Construct(void* t);
extern "C" void func_001FA490(void* d, void* s);
extern "C" void func_0032BE60(void* t);
extern "C" void func_0032C010(void* t);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* s);
extern "C" void func_001F80F0(void* t, C_0084A2C0* v);
class B { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int a, int b); };
struct Q { int d[11]; };
extern "C" void* GimSonicJumpPole_Construct(char* t, Q* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00886920);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, s, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00854450;
    *(void**)(t + 0x48) = D_00854480;
    t[0x170] = 0;
    *(Q*)(t + 0x174) = *s;
    NNModel_Construct(t + 0x1A0);
    NNTexList_Construct(t + 0x1C0);
    NNMotion_Construct(t + 0x1D8);
    t[0x200] = 0;
    t[0x201] = 0;
    t[0x202] = 0;
    *(int*)(t + 0x204) = 0;
    *(int*)(t + 0x208) = 0;
    func_001FA490(t + 0x210, D_007C2DE0);
    func_0032BE60(t);
    func_0032C010(t);
    ((B*)t)->v19(2, 0x7D0);
    func_001F80F0(t, &func_001F9D00(t + 0xC0));
    return t;
}
/* GimSonicJumpPole_Construct was func_0032BB80 (address 0x0032BB80); evidence: analysis/naming/names.csv */
