#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Cp { u32 d[0x17]; };
extern "C" u8 D_00859290[];
extern "C" u8 D_008592C0[];
extern S509 D_00877120;
extern W19B D_00897960;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void func_003D8560(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8 D_0084A2C0[];
extern "C" void func_00432BF0(void*);
extern "C" void func_00432D00(void*);
extern "C" void func_00432F30(void*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const CVector&);
class GimSonicTrickStand {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32, s32);
};
extern "C" void* GimSonicTrickStand_Construct(char* t, char* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00897960);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)s, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00859290;
    *(void**)(t + 0x48) = D_008592C0;
    *(Cp*)(t + 0x170) = *(Cp*)s;
    NNModel_Construct(t + 0x1CC);
    NNTexList_Construct(t + 0x1EC);
    func_003D8560(t + 0x204);
    *(void**)(t + 0x22C) = D_0084A2C0; func_001F94C0(t + 0x220);
    *(void**)(t + 0x23C) = D_0084A2C0; func_001F94C0(t + 0x230);
    *(void**)(t + 0x25C) = D_0084A2C0; func_001F94C0(t + 0x250);
    func_00432BF0(t);
    func_00432D00(t);
    func_00432F30(t);
    func_001F80F0(t, func_001F9D00(t + 0xC0));
    ((GimSonicTrickStand*)t)->v19(2, 2000);
    return t;
}
/* GimSonicTrickStand_Construct was func_004328F0 (address 0x004328F0); evidence: analysis/naming/names.csv */
