#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Cp { u32 d[16]; };
extern "C" u8 D_00859C50[];
extern "C" u8 D_00859C80[];
extern S509 D_00877120;
extern W19B D_00897D30;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void NNModel_Construct();
extern "C" void NNModel_Destruct();
extern "C" void __construct_array(void* p, void (*a)(), void (*b)(), s32 c, s32 d);
extern "C" void NNTexList_Construct();
extern "C" void NNTexList_Destruct();
extern "C" void NNMotion_Construct(void*);
extern "C" void func_0045E680(void*);
extern "C" void func_0045E810(void*);
extern "C" void func_0045EA10(void*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const CVector&);
class GimEvilNeedleCommon {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32, s32);
};
extern "C" void* GimEvilNeedleCommon_Construct(char* t, char* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00897D30);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)s, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00859C50;
    *(void**)(t + 0x48) = D_00859C80;
    *(u8*)(t + 0x170) = 0;
    *(Cp*)(t + 0x174) = *(Cp*)s;
    __construct_array(t + 0x1B4, NNModel_Construct, NNModel_Destruct, 0x20, 2);
    __construct_array(t + 0x1F4, NNTexList_Construct, NNTexList_Destruct, 0x18, 2);
    NNMotion_Construct(t + 0x224);
    *(u8*)(t + 0x254) = 0;
    *(u8*)(t + 0x255) = 0;
    func_0045E680(t);
    func_0045E810(t);
    func_0045EA10(t);
    func_001F80F0(t, func_001F9D00(t + 0xC0));
    ((GimEvilNeedleCommon*)t)->v19(2, 2000);
    return t;
}
/* GimEvilNeedleCommon_Construct was func_0045E370 (address 0x0045E370); evidence: analysis/naming/names.csv */
