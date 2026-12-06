#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Vec16 { char pad[0xC]; void* vp; };
struct Pair { int a; char pad[0xC]; Vec16 v1; Vec16 v2; int b; };
struct Q2 { Vec16 v0; Vec16 v1; };
struct B64 { u32 d[16]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_004C7000 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(int a, int b); };
extern "C" u8 D_0085C0C0[];
extern "C" u8 D_0085C0F0[];
extern S509 D_00877120;
extern W19B D_008985F0;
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
extern "C" void func_003D8560(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_004C72B0(void*);
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DE0[];
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const C_0084A2C0&);
extern "C" void* GimEntrLight2_Construct(char* t, B64* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008985F0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, src, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_0085C0C0;
    *(void**)(t + 0x48) = D_0085C0F0;
    *(B64*)(t + 0x170) = *src;
    Pair* p = (Pair*)(t + 0x1C0);
    p->a = 0;
    p->v1.vp = D_0084A2C0;
    func_001F9760(&p->v1, D_007C2DD0);
    p->v2.vp = D_0084A2C0;
    func_001F9760(&p->v2, D_007C2DD0);
    p->b = 0;
    Q2* q = (Q2*)(t + 0x200);
    q->v0.vp = D_0084A2C0;
    func_001F9760(q, D_007C2DD0);
    func_001FA490(&q->v1, D_007C2DE0);
    *(int*)(t + 0x250) = 0;
    *(int*)(t + 0x254) = 0;
    func_004C72B0(t);
    {
        C_0084A2C0 v = func_001F9D00(t + 0xC0);
        func_001F80F0(t, v);
    }
    return t;
}
/* GimEntrLight2_Construct was func_004C7000 (address 0x004C7000); evidence: analysis/naming/names.csv */
