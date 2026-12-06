#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Cp { u32 d[15]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_00463BC0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
extern "C" u8 D_00859E30[];
extern "C" u8 D_00859E60[];
extern S509 D_00877120;
extern W19B D_00897DF0;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void MoveLineSystem_Construct(void*);
extern "C" void func_00463FB0(void*);
extern "C" void func_004640D0(void*);
extern "C" void func_004642A0(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, C_0084A2C0*);
extern "C" void* GimEvilCircleEdge_Construct(char* t, char* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00897DF0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)s, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00859E30;
    *(void**)(t + 0x48) = D_00859E60;
    *(char*)(t + 0x170) = 0;
    *(Cp*)(t + 0x174) = *(Cp*)s;
    NNModel_Construct(t + 0x1B0);
    NNTexList_Construct(t + 0x1D0);
    NNMotion_Construct(t + 0x1E8);
    MoveLineSystem_Construct(t + 0x210);
    *(char*)(t + 0x260) = 0;
    *(int*)(t + 0x264) = -1;
    *(int*)(t + 0x268) = -1;
    *(int*)(t + 0x26C) = -1;
    func_00463FB0(t);
    func_004640D0(t);
    func_004642A0(t);
    {
        C_0084A2C0 v = func_001F9D00(t + 0xC0);
        func_001F80F0(t, &v);
    }
    ((UnkVirt_00463BC0*)t)->v19(2, 0x7D0);
    return t;
}
/* GimEvilCircleEdge_Construct was func_00463BC0 (address 0x00463BC0); evidence: analysis/naming/names.csv */
