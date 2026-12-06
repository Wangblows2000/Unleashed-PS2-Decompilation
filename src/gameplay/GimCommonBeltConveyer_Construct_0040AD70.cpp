#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Q { int a, b; };
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class UnkVirt_0040AD70 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
extern "C" u8 D_00857DC0[];
extern "C" u8 D_00857DF0[];
extern S509 D_00877120;
extern W19B D_00892010;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void __construct_array(void*, void*, void*, int, int);
extern "C" void NNModel_Construct(); extern "C" void NNModel_Destruct();
extern "C" void NNTexList_Construct(); extern "C" void NNTexList_Destruct();
extern "C" void func_003D8560(); extern "C" void func_003D8580();
extern "C" void func_0040B550(void*); extern "C" void GimCommonBeltConveyer_CreateCollision(void*); extern "C" void func_0040BC60(void*);
extern "C" CVector func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const CVector&);
extern "C" void* GimCommonBeltConveyer_Construct(char* t, char* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00892010);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)a, func_000E5540(D_00872CD8, 5));
    *(void**)(t + 0x1C) = D_00857DC0;
    *(void**)(t + 0x48) = D_00857DF0;
    Q* d = (Q*)(t + 0x170);
    int n = 8;
    Q* s = (Q*)a;
    do { int x = s->a; n--; int y = s->b; s++; d->a = x; d->b = y; d++; } while (n > 0);
    __construct_array(t + 0x1B0, (void*)NNModel_Construct, (void*)NNModel_Destruct, 0x20, 3);
    __construct_array(t + 0x210, (void*)NNTexList_Construct, (void*)NNTexList_Destruct, 0x18, 3);
    __construct_array(t + 0x258, (void*)func_003D8560, (void*)func_003D8580, 0x10, 3);
    t[0x28C] = 0; t[0x28D] = 0; t[0x28E] = 0; t[0x28F] = 0;
    *(int*)(t + 0x320) = 0; *(int*)(t + 0x324) = 0;
    *(int*)(t + 0x328) = -1; *(int*)(t + 0x32C) = -1;
    func_0040B550(t); GimCommonBeltConveyer_CreateCollision(t); func_0040BC60(t);
    func_001F80F0(t, func_001F9D00(t + 0xC0));
    ((UnkVirt_0040AD70*)t)->v19(2, 0x7D0);
    return t;
}
/* GimCommonBeltConveyer_Construct was func_0040AD70 (address 0x0040AD70); evidence: analysis/naming/names.csv */
