#include "common.h"
extern "C" char* D_00872CD8;
extern "C" char D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00897B50[];
extern "C" u8 D_008595F0[];
extern "C" u8 D_00859620[];
extern "C" u8 D_0084A2C0[];
extern "C" char D_007C2DD0[];
extern "C" void TMainTask_Construct(char*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" char* func_000E5540(char*, int);
extern "C" void Gimmick_Construct2(char*, char*, char*);
extern "C" void NNModel_Construct(char*);
extern "C" void NNTexList_Construct(char*);
extern "C" void func_001F9760(char*, char*);
extern "C" void func_00448D20();
extern "C" void func_00448510(char*);
extern "C" void func_004485D0(char*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* s);
extern "C" void func_001F80F0(char*, const C_0084A2C0&);
class UnkVirt_00448260 { public: char pad[0x1C];
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
struct S48 { int w[12]; };
extern "C" char* GimSonicBreakable_Construct(char* self, char* src) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00897B50);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(self, src, func_000E5540(D_00872CD8, 8));
    *(void**)(self + 0x1C) = D_008595F0;
    *(void**)(self + 0x48) = D_00859620;
    *(S48*)(self + 0x170) = *(S48*)src;
    NNModel_Construct(self + 0x1A0);
    NNTexList_Construct(self + 0x1C0);
    *(void**)(self + 0x1EC) = D_0084A2C0;
    func_001F9760(self + 0x1E0, D_007C2DD0);
    func_00448D20();
    func_00448510(self);
    func_004485D0(self);
    func_001F80F0(self, func_001F9D00(self + 0xC0));
    ((UnkVirt_00448260*)self)->v19(2, 0x7D0);
    return self;
}
/* GimSonicBreakable_Construct was func_00448260 (address 0x00448260); evidence: analysis/naming/names.csv */
