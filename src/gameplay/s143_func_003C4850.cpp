#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct B60 { u32 d[15]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" u8 D_00856AB0[];
extern "C" u8 D_00856AE0[];
extern S509 D_00877120;
extern W19B D_008910F0;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void __construct_array(void*, void*, void*, int, int);
extern "C" void NNModel_Construct(); extern "C" void NNModel_Destruct(); extern "C" void NNTexList_Construct(); extern "C" void NNTexList_Destruct(); extern "C" void func_003D8560(); extern "C" void func_003D8580();
extern "C" void func_003C4CE0(void*); extern "C" void func_003C4E70(void*); extern "C" void func_003C51A0(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, void*);
class VT { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
extern "C" void* GimEvilFieldWall_Construct(char* t, B60* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008910F0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, src, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00856AB0;
    *(void**)(t + 0x48) = D_00856AE0;
    *(B60*)(t + 0x170) = *src;
    __construct_array(t + 0x1AC, (void*)NNModel_Construct, (void*)NNModel_Destruct, 0x20, 3);
    __construct_array(t + 0x210, (void*)NNTexList_Construct, (void*)NNTexList_Destruct, 0x18, 3);
    __construct_array(t + 0x25C, (void*)func_003D8560, (void*)func_003D8580, 0x10, 3);
    *(int*)(t + 0x28C) = 0;
    *(int*)(t + 0x290) = 0;
    t[0x294] = 0;
    t[0x295] = 0;
    if (*(f32*)(t + 0x1A4) == 0.0f) *(f32*)(t + 0x1A4) = 25.0f;
    func_003C4CE0(t);
    func_003C4E70(t);
    func_003C51A0(t);
    {
        C_0084A2C0 v = func_001F9D00(t + 0xC0);
        func_001F80F0(t, &v);
    }
    ((VT*)t)->v19(4, 0x7D0);
    return t;
}
/* GimEvilFieldWall_Construct was func_003C4850 (address 0x003C4850); evidence: analysis/naming/names.csv */
